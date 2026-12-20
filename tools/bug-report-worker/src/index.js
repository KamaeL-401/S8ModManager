// 런처의 「버그 신고」를 받아 깃허브 이슈로 올리는 중계 서버(Cloudflare Worker).
// 최초 신고는 로그인 없이 받고, 답글은 스팀 계정을 확인한 뒤 게시한다.
import { prepareReply, confirmReply } from "./reply.js";

const MAX_TEXT = 4000; // 플레이어가 쓴 설명
const MAX_LOG = 24000; // 로그 한 개(이슈 본문은 65536자까지라 둘이면 넉넉하다)
const MAX_FIELD = 64;
const MAX_REPORT_BYTES = 80000;
const MAX_DUMP_BYTES = 96 * 1024 * 1024;

// Only the JSON and MDMP signature are buffered. R2 receives the original file as a stream.
async function readAttachment(request, length) {
  const jsonSize = Number(request.headers.get("x-report-bytes"));
  const size = length - jsonSize;
  if (!Number.isSafeInteger(jsonSize) || jsonSize < 2 || jsonSize > MAX_REPORT_BYTES ||
      !Number.isSafeInteger(size) || size < 32 || size > MAX_DUMP_BYTES || !request.body)
    throw new Error("첨부 크기를 확인할 수 없습니다.");
  const reader = request.body.getReader();
  const prefix = new Uint8Array(jsonSize + 4);
  let offset = 0, rest;
  while (offset < prefix.length) {
    const { done, value } = await reader.read();
    if (done) throw new Error("첨부가 중간에 끊겼습니다.");
    const n = Math.min(prefix.length - offset, value.length);
    prefix.set(value.subarray(0, n), offset);
    offset += n;
    rest = value.subarray(n);
  }
  const signature = prefix.subarray(jsonSize);
  // MDMP: 덤프 원본. S8RZ: 덤프와 저장 파일·등록 무장을 묶어 압축한 것(read_report.py 로 푼다).
  const kind = new TextDecoder().decode(signature);
  if (kind !== "MDMP" && kind !== "S8RZ")
    throw new Error("미니덤프 파일을 확인할 수 없습니다.");
  const report = JSON.parse(new TextDecoder("utf-8", { fatal: true }).decode(prefix.subarray(0, jsonSize)));
  async function save(bucket, key) {
    const stream = new FixedLengthStream(size);
    const file = new ReadableStream({
      start(controller) {
        controller.enqueue(signature);
        if (rest.length) controller.enqueue(rest);
      },
      async pull(controller) {
        const { done, value } = await reader.read();
        if (done) controller.close();
        else controller.enqueue(value);
      },
      cancel(reason) {
        return reader.cancel(reason);
      }
    });
    const abort = new AbortController();
    try {
      await Promise.all([file.pipeTo(stream.writable, { signal: abort.signal }), bucket.put(key, stream.readable)]);
    } catch (error) {
      abort.abort();
      throw error;
    }
  }
  return { report, save, extension: kind === "MDMP" ? "dmp" : "s8rz" };
}

export function reply(status, body) {
  return new Response(JSON.stringify(body), {
    status,
    headers: { "content-type": "application/json; charset=utf-8" },
  });
}

function clip(value, limit) {
  return typeof value === "string" ? value.slice(0, limit) : "";
}

// 로그 안에 ``` 가 있어도 코드 칸이 깨지지 않게 한다.
function fence(text) {
  return "````text\n" + text.replaceAll("````", "'''") + "\n````";
}

// 클라이언트가 가렸어도 한 번 더 가린다.
function mask(text) {
  return text.replace(/([A-Za-z]:\\Users\\)[^\\\r\n]+/gi, "$1<사용자>");
}

// 신고는 이미 접수됐다. 주소 기록만 재시도하고 그 사이 편집된 본문은 덮어쓰지 않는다.
async function recordAddress(url, headers, issue, body) {
  for (let attempt = 0; attempt < 3; attempt++) {
    if (attempt) {
      await new Promise(resolve => setTimeout(resolve, attempt * 1000));
      const current = await fetch(url, { headers }).catch(() => null);
      if (!current?.ok) continue;
      const latest = (await current.json()).body;
      if (latest === body) return;
      if (latest !== issue.body) break;
    }
    const result = await fetch(url, {
      method: "PATCH", headers, body: JSON.stringify({ body }),
    }).catch(() => null);
    if (result?.ok) return;
    if (result && result.status < 500 && result.status !== 429) break;
  }
  console.error("신고 주소 기록 실패", issue.number);
}

export default {
  async scheduled(_event, env) {
    const store = env.CRASH_DUMPS;
    let cursor;
    do {
      const batch = await store.list({ prefix: "reply-drafts/", cursor });
      const stale = batch.objects.filter(item => item.uploaded.getTime() < Date.now() - 600000);
      if (stale.length) await store.delete(stale.map(item => item.key));
      cursor = batch.truncated ? batch.cursor : undefined;
    } while (cursor);
  },

  async fetch(request, env, ctx) {
    const url = new URL(request.url);
    const issues = `https://api.github.com/repos/${env.GITHUB_REPO}/issues`;
    const headers = {
      authorization: `Bearer ${env.GITHUB_TOKEN}`,
      accept: "application/vnd.github+json",
      "content-type": "application/json",
      "user-agent": "s8-bug-report-worker",
      "x-github-api-version": "2022-11-28",
    };
    if (request.method === "GET" && /^\/reply\/[a-f0-9-]{36}$/.test(url.pathname))
      return confirmReply(request, url, env, issues, headers);
    if (request.method !== "POST" || !["/report", "/reply"].includes(url.pathname))
      return reply(404, { error: "없는 주소입니다." });
    if (request.headers.get("x-s8-client") !== "S8ModManager")
      return reply(403, { error: "허용하지 않은 요청입니다." });

    const ip = request.headers.get("cf-connecting-ip") || "unknown";
    const { success } = await env.REPORT_LIMIT.limit({ key: ip });
    if (!success)
      return reply(429, { error: "잠시 뒤에 다시 보내 주십시오." });

    const length = Number(request.headers.get("content-length") || 0);
    const binary = request.headers.get("content-type") === "application/octet-stream";
    if (url.pathname === "/reply" && (binary || length > 16000))
      return reply(413, { error: "답글이 너무 깁니다." });
    if (binary && !env.CRASH_DUMPS)
      return reply(503, { error: "비공개 덤프 저장소가 준비되지 않았습니다. 첨부를 해제하면 로그를 보낼 수 있습니다." });
    if (length > MAX_REPORT_BYTES + (binary ? MAX_DUMP_BYTES : 0))
      return reply(413, { error: "보낼 내용이 너무 큽니다." });

    let report, attachment;
    try {
      if (binary) {
        attachment = await readAttachment(request, length);
        report = attachment.report;
      } else {
        report = await request.json();
      }
      if (!report || typeof report !== "object") throw new Error();
    } catch {
      return reply(400, { error: "내용을 읽지 못했습니다." });
    }

    if (url.pathname === "/reply")
      return prepareReply(report, mask, env, issues, headers, reply);
    const text = mask(clip(report.text, MAX_TEXT)).trim();
    if (text.length < 5)
      return reply(400, { error: "무슨 일이 있었는지 조금 더 적어 주십시오." });
    const manager = clip(report.manager, MAX_FIELD);
    const mods = Array.isArray(report.mods)
      ? report.mods.slice(0, 32).map((mod) => clip(mod, MAX_FIELD)).join(", ")
      : "";
    const logs = Array.isArray(report.logs) ? report.logs.slice(0, 2) : [];

    const firstLine = text.split("\n")[0].slice(0, 60);
    const reporter = /^[0-9a-f]{16}$/.test(report.reporter ?? "") ? report.reporter : "";
    let body = `${text}\n\n---\n- 모드매니저: ${manager || "모름"}\n- 신고자 구분 값: ${reporter || "없음"}\n- 설치된 모드: ${mods || "모름"}\n`;
    let addressOffset;
    for (const log of logs) {
      const name = clip(log?.name, MAX_FIELD) || "로그";
      body += `\n<details><summary>${name}</summary>\n\n`;
      body += fence(mask(clip(log?.text, MAX_LOG)));
      if (name === "update.log") addressOffset = body.length - "\n````".length;
      body += "\n\n</details>\n";
    }

    const key = attachment ? `reports/${crypto.randomUUID()}.${attachment.extension}` : null;
    if (key) {
      try {
        await attachment.save(env.CRASH_DUMPS, key);
      } catch {
        return reply(502, { error: "비공개 덤프 저장에 실패했습니다. 다시 시도하거나 첨부를 해제해 주십시오." });
      }
      body += `\n비공개 덤프 접수 번호: ${key.slice(8, key.lastIndexOf("."))}${key.endsWith(".s8rz") ? " (저장 자료 묶음 .s8rz)" : ""}\n`;
    }
    const response = await fetch(issues, {
      method: "POST", headers,
      body: JSON.stringify({ title: `[버그 신고] ${firstLine}`, body }),
    }).catch(() => null);
    if (!response?.ok) {
      if (key) await env.CRASH_DUMPS.delete(key);
      console.log("github", response?.status);
      return reply(502, { error: "이슈를 올리지 못했습니다. 잠시 뒤에 다시 보내 주십시오." });
    }
    const issue = await response.json();
    const link = `\n[신고 서버] 이슈 번호: #${issue.number}\n${issue.html_url}`;
    const offset = addressOffset ?? body.length;
    const linked = body.slice(0, offset) + link + body.slice(offset);
    ctx.waitUntil(recordAddress(`${issues}/${issue.number}`, headers, issue, linked));
    return reply(200, { number: issue.number, url: issue.html_url });
  },
};
