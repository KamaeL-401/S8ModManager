# 버그 신고 중계 서버

런처의 「모드 매니저 → 버그 신고」가 보낸 글과 로그를 받아 `KamaeL-401/S8ModManager` 이슈로 올린다.
플레이어는 로그인하지 않는다. 깃허브 열쇠는 이 서버의 비밀 값에만 있다.

## 올리기

```
cd tools/bug-report-worker
npx wrangler@4 login
npx wrangler@4 deploy
npx wrangler@4 secret put GITHUB_TOKEN
```

- `GITHUB_TOKEN`: 깃허브 세분화 열쇠. 저장소는 `S8ModManager` 하나, 권한은 `Issues: Read and write` 만 준다.
- 올린 뒤 나오는 `https://s8-bug-report.<이름>.workers.dev` 주소에 `/report` 를 붙여
  `src/updater/report.cpp` 의 `report_url` 에 넣고 다시 빌드한다.

## 막는 것

- 요청 머리 `X-S8-Client: S8ModManager` 가 없으면 거절한다(아무나 두드리는 것만 거른다).
- 한 주소(IP)에서 1분에 3번까지만 받는다.
- 설명 4000자, 로그 둘 각 24000자까지만 싣는다. 사용자 이름 경로는 한 번 더 가린다.
