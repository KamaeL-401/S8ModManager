// 런처의 「버그 신고」를 받아 깃허브 이슈로 올리는 중계 서버(Cloudflare Worker).
// 플레이어는 로그인하지 않는다. 깃허브 열쇠(GITHUB_TOKEN)는 이 서버만 쥐고, 이슈 쓰기 권한만 준다.

const MAX_TEXT = 4000; // 플레이어가 쓴 설명
const MAX_LOG = 24000; // 로그 한 개(이슈 본문은 65536자까지라 둘이면 넉넉하다)
const MAX_FIELD = 64;

function reply(status, body) {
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

export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    if (request.method !== "POST" || url.pathname !== "/report")
      return reply(404, { error: "없는 주소입니다." });
    if (request.headers.get("x-s8-client") !== "S8ModManager")
      return reply(403, { error: "허용하지 않은 요청입니다." });

    const ip = request.headers.get("cf-connecting-ip") || "unknown";
    const { success } = await env.REPORT_LIMIT.limit({ key: ip });
    if (!success)
      return reply(429, { error: "잠시 뒤에 다시 보내 주십시오." });

    const length = Number(request.headers.get("content-length") || 0);
    if (length > 80000)
      return reply(413, { error: "보낼 내용이 너무 큽니다." });

    let report;
    try {
      report = await request.json();
    } catch {
      return reply(400, { error: "내용을 읽지 못했습니다." });
    }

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
    for (const log of logs) {
      const name = clip(log?.name, MAX_FIELD) || "로그";
      body += `\n<details><summary>${name}</summary>\n\n${fence(mask(clip(log?.text, MAX_LOG)))}\n\n</details>\n`;
    }

    const response = await fetch(`https://api.github.com/repos/${env.GITHUB_REPO}/issues`, {
      method: "POST",
      headers: {
        authorization: `Bearer ${env.GITHUB_TOKEN}`,
        accept: "application/vnd.github+json",
        "user-agent": "s8-bug-report-worker",
        "x-github-api-version": "2022-11-28",
      },
      body: JSON.stringify({ title: `[버그 신고] ${firstLine}`, body }),
    });
    if (!response.ok) {
      console.log("github", response.status, await response.text());
      return reply(502, { error: "이슈를 올리지 못했습니다. 잠시 뒤에 다시 보내 주십시오." });
    }
    const issue = await response.json();
    return reply(200, { number: issue.number, url: issue.html_url });
  },
};
