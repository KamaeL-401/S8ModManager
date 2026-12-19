import test from "node:test";
import assert from "node:assert/strict";
import worker from "./src/index.js";

const url = "https://github.com/example/project/issues/56";
const logs = [{ name: "mod_manager.log", text: "게임 기록" }, { name: "update.log", text: "실행기 기록" }];

for (const mode of ["일반", "로그 없음", "재시도", "편집됨", "권한 없음"]) {
  test(mode, async t => {
    const calls = [];
    let original, updated, pending;
    t.mock.method(globalThis, "fetch", async (path, options) => {
      const method = options.method ?? "GET";
      calls.push(method);
      if (method === "POST") {
        original = JSON.parse(options.body).body;
        return Response.json({ number: 56, html_url: url, body: original }, { status: 201 });
      }
      assert.equal(path, "https://api.github.com/repos/example/project/issues/56");
      if (method === "GET") return Response.json({ body: mode === "편집됨" ? "변경" : original });
      if (mode === "권한 없음") return new Response(null, { status: 403 });
      if (calls.length === 2 && ["재시도", "편집됨"].includes(mode))
        return new Response(null, { status: 503 });
      updated = JSON.parse(options.body).body;
      return Response.json({});
    });
    const request = new Request("https://example.org/report", {
      method: "POST", headers: { "x-s8-client": "S8ModManager" },
      body: JSON.stringify({ text: "신고 내용입니다", logs: mode === "로그 없음" ? [] : logs }),
    });
    const response = await worker.fetch(request, {
      GITHUB_REPO: "example/project", REPORT_LIMIT: { limit: async () => ({ success: true }) },
    }, { waitUntil(task) { pending = task; } });
    assert.deepEqual(await response.json(), { number: 56, url });
    await pending;
    assert.equal(calls.filter(m => m === "POST").length, 1);
    if (["편집됨", "권한 없음"].includes(mode)) {
      assert.equal(updated, undefined);
      assert.equal(calls.length, mode === "편집됨" ? 3 : 2);
      return;
    }
    const line = "\n[신고 서버] 이슈 번호: #56\n" + url;
    assert.equal(updated, mode === "로그 없음" ? original + line : original.replace("실행기 기록", "실행기 기록" + line));
  });
}
