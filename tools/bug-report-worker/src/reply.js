const steam = "https://steamcommunity.com/openid/login";
const ns = "http://specs.openid.net/auth/2.0";
const lifetime = 10 * 60 * 1000;

export async function prepareReply(report, mask, env, issues, headers, reply) {
  const { number, reporter, text } = report;
  if (!Number.isSafeInteger(number) || number < 1 || typeof reporter !== "string" ||
      !/^[a-f0-9]{16}$/.test(reporter) || typeof text !== "string" || !text.trim() || text.length > 2000)
    return reply(400, { error: "신고 번호와 답글 내용을 확인해 주세요." });

  const result = await fetch(issues + "/" + number, { headers }).catch(() => null);
  if (!result?.ok) return reply(502, { error: "원래 신고를 불러오지 못했습니다." });

  const issue = await result.json();
  const tags = [...(issue.body ?? "").replaceAll("\r", "")
      .matchAll(/\n---\n- 모드매니저: [^\n]*\n- 신고자 구분 값: ([a-f0-9]{16})\n- 설치된 모드: /g)];
  if (issue.pull_request || !issue.title.startsWith("[버그 신고]") || tags.length !== 1 || tags[0][1] !== reporter ||
      !["OWNER", "MEMBER", "COLLABORATOR"].includes(issue.author_association))
    return reply(403, { error: "이 계정으로 접수된 신고를 확인할 수 없습니다." });

  const id = crypto.randomUUID();
  const draft = { number, reporter, text: mask(text.trim()).replace(/\r\n?/g, "\n"), expires: Date.now() + lifetime };
  await env.CRASH_DUMPS.put("reply-drafts/" + id, JSON.stringify(draft));

  return reply(200, { id });
}

function escapeHtml(value) {
  return value.replaceAll("&", "&amp;").replaceAll("<", "&lt;").replaceAll(">", "&gt;").replaceAll('"', "&quot;");
}

function page(message, extra = "", cookie = "") {
  const headers = {
    "content-type": "text/html; charset=utf-8", "cache-control": "no-store",
    "referrer-policy": "no-referrer",
    "content-security-policy": "default-src 'none'; style-src 'unsafe-inline'; frame-ancestors 'none'; base-uri 'none'",
  };

  if (cookie) headers["set-cookie"] = cookie;
  return new Response(
      '<!doctype html><html lang="ko"><meta name="viewport" content="width=device-width,initial-scale=1">' +
    '<title>모드매니저 신고 내역</title><style>body{max-width:40rem;margin:10vh auto;padding:1rem;font:17px/1.7 system-ui;color:#233047}' +
    'pre{white-space:pre-wrap;overflow-wrap:anywhere;background:#eff4f9;padding:1rem;font:inherit}a{color:#1453ab}</style>' +
    '<h1>모드매니저 신고 내역</h1><p>' + message + '</p>' + extra + '</html>', { headers });
}

async function verifiedTag(params, callback) {
  const fields = new URLSearchParams();
  for (const [name, value] of params) {
    if (!name.startsWith("openid.") || fields.has(name)) return;
    fields.set(name, value);
  }

  const get = name => fields.get("openid." + name);
  const identity = get("claimed_id");
  const match = /^https:\/\/steamcommunity\.com\/openid\/id\/(\d{17})$/.exec(identity);
  const signed = (get("signed") ?? "").split(",");
  if (!match || get("identity") !== identity || get("ns") !== ns || get("mode") !== "id_res" ||
      get("op_endpoint") !== steam || get("return_to") !== callback ||
      !["op_endpoint", "claimed_id", "identity", "return_to", "response_nonce", "assoc_handle"]
      .every(k => signed.includes(k) && get(k)))
    return;

  fields.set("openid.mode", "check_authentication");
  const check = await fetch(steam, {
    method: "POST", body: fields.toString(), redirect: "manual",
    headers: { "content-type": "application/x-www-form-urlencoded", "user-agent": "S8ModManager-Report/1.2.46" },
  }).catch(() => null);
  if (!check?.ok) return { error: "스팀 인증 서버에 연결하지 못했습니다. 응답 번호 " + (check?.status ?? 0) };
  if (!/^is_valid:true\r?$/m.test(await check.text())) return {
    error: "스팀에서 인증 응답을 승인하지 않았습니다. 신고 내역에서 다시 시도해 주세요."
  };

  const input = new TextEncoder().encode("s8modmanager-bug-report:" + match[1]);
  const digest = new Uint8Array(await crypto.subtle.digest("SHA-256", input));
  return Array.from(digest.slice(0, 8), n => n.toString(16).padStart(2, "0")).join("");
}

export async function confirmReply(request, url, env, issues, headers) {
  const id = url.pathname.slice(7);
  const key = "reply-drafts/" + id;
  const store = env.CRASH_DUMPS;
  const entry = await store.get(key);
  const expired = "이미 처리되었거나 기한이 지난 답글입니다. 신고 내역을 새로 고쳐 주세요.";
  if (!entry) return page(expired);

  const draft = await entry.json();
  if (draft.expires <= Date.now()) {
    await store.delete(key);
    return page(expired);
  }

  const cookie = "__Host-s8-" + id;
  if (!url.search) {
    const state = crypto.randomUUID();
    const callback = url.origin + url.pathname + "?state=" + state;
    const login = new URL(steam);
    login.search = new URLSearchParams({
      "openid.ns": ns, "openid.mode": "checkid_setup", "openid.realm": url.origin + "/",
      "openid.return_to": callback, "openid.identity": ns + "/identifier_select",
      "openid.claimed_id": ns + "/identifier_select",
    });

    return page("신고 #" + draft.number + "에 아래 답글을 공개합니다.",
      "<pre>" + escapeHtml(draft.text)
      + "</pre><p>신고 당시 스팀 계정으로 확인하면 바로 게시됩니다. 확인 기한은 작성 후 10분입니다.</p>" +
      '<a href="' + escapeHtml(login.href) + '">스팀 계정 확인 후 공개 게시</a>',
      cookie + "=" + state + "; Secure; HttpOnly; SameSite=Lax; Path=/; Max-Age=600");
  }

  const state = url.searchParams.get("state");
  if (!/^[a-f0-9-]{36}$/.test(state) ||
      !(request.headers.get("cookie") ?? "").split(/;\s*/).includes(cookie + "=" + state))
    return page("답글을 작성한 브라우저에서 다시 확인해 주세요.");

  url.searchParams.delete("state");
  const callback = url.origin + url.pathname + "?state=" + state;
  const verified = await verifiedTag(url.searchParams, callback);
  if (!verified) return page("스팀 인증이 취소되었거나 인증 응답 형식이 올바르지 않습니다.");
  if (verified.error) return page(verified.error);
  if (verified !== draft.reporter)
    return page("스팀 인증은 완료됐지만 신고 당시 계정과 다릅니다. 신고 당시 계정으로 다시 시도해 주세요.");

  // 같은 확인 주소를 동시에 열어도 첫 요청만 게시한다.
  const claimed = await store.put(key, '{"expires":0}', { onlyIf: { etagMatches: entry.etag } });
  if (!claimed) return page(expired);

  const body = "<!-- s8-reporter-reply -->\n【신고자 답글】\n\n" + draft.text.split("\n").map(line => "    " + line)
      .join("\n");
  const result = await fetch(issues + "/" + draft.number + "/comments", {
    method: "POST", headers, body: JSON.stringify({ body }),
  }).catch(() => null);
  await store.delete(key);

  return page(result?.ok
      ? "신고 #" + draft.number + "에 답글을 게시했습니다. 이 창을 닫고 신고 내역을 새로 고쳐 주세요."
    : "게시 결과를 확인하지 못했습니다. 신고 내역을 새로 고쳐 확인한 뒤 다시 시도해 주세요.");
}
