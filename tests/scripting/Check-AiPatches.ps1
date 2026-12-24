[CmdletBinding()]
param([Parameter(Mandatory)][string]$Compiler,
      # 압축을 푼 순정 SAN8RPK.exe. 다른 모드나 치트가 고친 적 없는 파일이어야 한다.
      [Parameter(Mandatory)][string]$GameImage)
$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
function Get-Part([string]$File, [string]$From, [string]$To) {
  $source = [IO.File]::ReadAllText((Join-Path $root "src/scripting/$File")).Replace("`r`n", "`n")
  $start = $source.IndexOf($From)
  $end = if ($start -ge 0) { $source.IndexOf($To, $start) } else { -1 }
  if ($end -lt 0) { throw "소스에서 찾지 못함: $From" }
  $source.Substring($start, $end - $start)
}
$body = (Get-Part 'ai_march_services.inl' 'game::NativePatchGroup ai_measured_patches' '// 출진 부대를 뽑는') +
        (Get-Part 'ai_march_services.inl' 'bool set_ai_private_selection(' "`n}") + "`n}`n" +
        (Get-Part 'ai_free_services.inl' 'game::NativePatchGroup ai_free_move_patches' "`n}") + "`n}`n" +
        (Get-Part 'ai_formation_services.inl' 'bool ai_formation_equipment_guarded(' 'bool set_ai_formation_equipment(') +
        (Get-Part 'ai_formation_services.inl' 'bool set_ai_formation_equipment(' "`n}") + "`n}`n" +
        (Get-Part 'ai_staff_services.inl' 'game::NativePatchGroup ai_posting_patches' 'bool set_ai_staff_guard(') +
        (Get-Part 'ai_services.inl' 'game::NativePatchGroup ai_event_attack_patches' "`n}") + "`n}`n"
$output = Join-Path $root 'out/ai-patch-check'
[IO.Directory]::CreateDirectory($output) | Out-Null
$cpp = Join-Path $output 'check.cpp'
$exe = Join-Path $output 'check.exe'
$check = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'AiPatchChecks.cpp'))
[IO.File]::WriteAllText($cpp, $check.Replace('// @BODY@', $body))
$game = Join-Path $root 'src'
& $Compiler /nologo /std:c++latest /EHsc /utf-8 /Od "/I$game" "/Fo$output\" "/Fe$exe" $cpp "$game/game/native_patch.cpp" "$game/platform/windows/code_memory.cpp" "$game/platform/windows/code_patch.cpp" "$game/platform/windows/process_memory.cpp"
if ($LASTEXITCODE -ne 0) { throw '삽입 지점 검사 컴파일 실패' }
& $exe $GameImage
if ($LASTEXITCODE -ne 0) { throw '삽입 지점 검사 실패' }
