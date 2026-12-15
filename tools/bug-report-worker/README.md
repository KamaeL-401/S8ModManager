# 버그 신고 중계 서버

런처의 「모드 매니저 → 버그 신고」가 보낸 글과 로그를 받아 `KamaeL-401/S8ModManager` 이슈로 올린다.
플레이어는 로그인하지 않는다. 깃허브 열쇠는 이 서버의 비밀 값에만 있다.

## 올리기

```
cd tools/bug-report-worker
npx wrangler@4 login
npx wrangler@4 r2 bucket create s8-private-crash-dumps
npx wrangler@4 deploy
npx wrangler@4 secret put GITHUB_TOKEN
```

버킷은 최초 한 번 생성한다. 공개 도메인과 r2.dev 접근을 끈 상태로 운영한다. 이용자가 첨부를 선택한 경우에만
최대 96 MiB의 덤프를 저장한다. 담당자는 이슈의 접수 번호로 비공개 버킷에서
`reports/<접수 번호>.dmp`(덤프 원본) 또는 `reports/<접수 번호>.s8rz`(덤프와 저장 파일·등록 무장 묶음)를 찾는다.
묶음과 로그의 「치트 설정」 한 줄은 `read_report.py` 로 푼다. 이슈 삭제 요청을 처리할 때 해당 객체도 함께 삭제한다.

- `GITHUB_TOKEN`: 깃허브 세분화 열쇠. 저장소는 `S8ModManager` 하나, 권한은 `Issues: Read and write` 만 준다.
- 올린 뒤 나오는 `https://s8-bug-report.<이름>.workers.dev` 주소에 `/report` 를 붙여
  `src/updater/report.cpp` 의 `report_url` 에 넣고 다시 빌드한다.

## 막는 것

- 요청 머리 `X-S8-Client: S8ModManager` 가 없으면 거절한다(아무나 두드리는 것만 거른다).
- 한 주소(IP)에서 1분에 3번까지만 받는다.
- 설명 4000자, 로그 둘 각 24000자까지만 싣는다. 사용자 이름 경로는 한 번 더 가린다.
