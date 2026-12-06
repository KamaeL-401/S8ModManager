# 바람이 가는 길 시험게임 실행 지침

시험게임은 Steam이 실행되어 있고 로그인된 상태에서 아래 PowerShell 명령으로 시작한다. `SAN8RPK.exe` 직접 실행은 사용하지 않는다.

```powershell
& C:\Users\lance\source\S8ModManager-pungun-next\tools\battle-test\Start-S8WithoutLauncher.ps1 -GameDirectory C:\Users\lance\source\S8ModManager-pungun-next\out\scheme-battle-test\game
```

- 삼국지 8이나 실행 창이 이미 열려 있어 도구가 거절하면 그대로 두고 사용자에게 종료해도 되는지 묻는다.
- 시험용 `game\steam_appid.txt`는 값 `2288150`을 유지하며 삭제하거나 옮기지 않는다.
- 명령이 반환한 PID를 기록한다. 20초 뒤 같은 PID가 살아 있고 실행 파일의 전체 경로가 위 `game` 폴더의 `SAN8RPK.exe`인지 확인한다.
- 시험게임을 종료할 때는 기록한 PID와 실행 경로를 다시 확인한 뒤 해당 프로세스만 종료한다.
- 종료 코드 53이 나오면 재시도를 중단하고 당시 Steam 실행·로그인 상태와 실제로 실행한 명령 전문을 사용자에게 보고한다. 로그인 여부를 확인할 수 없으면 미확인으로 기록한다.
