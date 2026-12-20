import test from "node:test";
import assert from "node:assert/strict";
import { createHash } from "node:crypto";
import worker from "./src/index.js";

const steam = "https://steamcommunity.com/openid/login";
const account = "76561197960265729";
const tag = createHash("sha256").update("s8modmanager-bug-report:" + account).digest("hex").slice(0, 16);
const base = "https://example.org/reply";

for (const mode of ["기존 신고", "다른 계정", "확인 거절", "기한 만료", "동시 게시", "신고 불일치", "빈 답글", "서명 누락"]) {
  test(mode, async t => {
    const posts = [];
    const records = new Map();
    const env = {
      GITHUB_REPO: "example/project", REPORT_LIMIT: { limit: async () => ({ success: true }) },
      CRASH_DUMPS: {
        async put(key, data, options) {
          if (options && records.get(key)?.etag !== options.onlyIf.etagMatches) return null;
          const item = { etag: crypto.randomUUID(), json: async () => JSON.parse(data) };
          records.set(key, item);
          return item;
        },
        async get(key) { return records.get(key); },
        async delete(key) { records.delete(key); },
      },
    };
    t.mock.method(globalThis, "fetch", async (path, options) => {
      if (path === steam) {
        assert.equal(new URLSearchParams(options.body).get("openid.mode"), "check_authentication");
        return new Response("is_valid:" + (mode !== "확인 거절") + "\n");
      }
      if (options.method === "POST") {
        assert.equal(path, "https://api.github.com/repos/example/project/issues/57/comments");
        posts.push(JSON.parse(options.body).body);
        return Response.json({}, { status: 201 });
      }
      return Response.json({ title: "[버그 신고] 기재 효과", author_association: "OWNER",
        body: "기재 효과\n\n---\n- 모드매니저: 1.2.45\n- 신고자 구분 값: " + tag + "\n- 설치된 모드: 편집기" });
    });
    const start = await worker.fetch(new Request(base, {
      method: "POST", headers: { "x-s8-client": "S8ModManager" },
      body: JSON.stringify({ number: 57, reporter: mode === "신고 불일치" ? "0".repeat(16) : tag,
        text: mode === "빈 답글" ? " " : "기재 <예시>\r\n두 번째 줄" }),
    }), env);
    if (mode === "신고 불일치" || mode === "빈 답글") {
      assert.equal(start.status, mode === "빈 답글" ? 400 : 403);
      assert.equal(records.size, 0);
      return;
    }
    const callback = base + "/" + (await start.json()).id;
    const preview = await worker.fetch(new Request(callback), env);
    assert.match(await preview.text(), /기재 &lt;예시&gt;/);
    const cookie = preview.headers.get("set-cookie").split(";")[0];
    const state = cookie.split("=")[1];
    const identity = "https://steamcommunity.com/openid/id/" + (mode === "다른 계정" ? "76561197960265730" : account);
    const params = new URLSearchParams({
      "openid.ns": "http://specs.openid.net/auth/2.0", "openid.mode": "id_res", "openid.op_endpoint": steam,
      state, "openid.claimed_id": identity, "openid.identity": identity, "openid.return_to": callback + "?state=" + state,
      "openid.assoc_handle": "test", "openid.response_nonce": "nonce",
      "openid.signed": mode === "서명 누락" ? "identity" : "op_endpoint,claimed_id,identity,return_to,response_nonce,assoc_handle",
    });
    if (mode === "기한 만료") {
      const now = Date.now();
      t.mock.method(Date, "now", () => now + 601000);
    }
    const submit = () => worker.fetch(new Request(callback + "?" + params, { headers: { cookie } }), env);
    if (mode === "동시 게시") await Promise.all([submit(), submit()]);
    else await submit();
    if (mode === "기존 신고" || mode === "동시 게시") {
      await submit();
      assert.deepEqual(posts, ["<!-- s8-reporter-reply -->\n【신고자 답글】\n\n    기재 <예시>\n    두 번째 줄"]);
    } else assert.equal(posts.length, 0);
  });
}
