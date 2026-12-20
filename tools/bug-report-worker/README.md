# 버그 신고 중계 서버

런처의 「모드 매니저 → 버그 신고」가 보낸 글과 로그를 받아 `KamaeL-401/S8ModManager` 이슈로 올린다.
새 신고는 로그인 없이 받는다. 깃허브 열쇠는 이 서버의 비밀 값에만 있다.

## 신고 내역 답글

실행 창에서 답글 확인을 누르면 `/reply`가 신고 번호와 본문의 신고자 구분 값을 대조한다.
기존 신고도 같은 구분 값이 있으면 사용할 수 있다. 구분 값이 없는 신고는 계정을 연결할 수 없다.
브라우저에서 공개할 글을 확인하고 스팀 계정으로 승인하면 서버가 스팀 응답을 검증하고
신고 당시 계정과 일치할 때만 댓글을 게시한다. 스팀 계정 번호는 댓글에 넣지 않는다.

비공개 저장소의 `reply-drafts/` 아래에 신고 번호, 구분 값, 답글, 만료 시각을 임시 저장한다.
확인 주소는 10분간만 유효하다. 게시 시 조건부 쓰기로 중복 처리를 막고 처리 후 삭제한다.
미완료 글은 10분마다 정리한다. 서버와 예약 작업을 먼저 배포한 뒤 실행 창을 배포한다.
시험 명령은 `node --test report.test.mjs reply.test.mjs`이다.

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
