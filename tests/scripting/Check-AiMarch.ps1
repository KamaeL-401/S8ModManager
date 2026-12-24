[CmdletBinding()]
param([Parameter(Mandatory)][string]$Compiler, [string]$SourceRoot)
$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
if (-not $SourceRoot) { $SourceRoot = Join-Path $root 'src/scripting' }
function Get-Part([string]$File, [string]$From, [string]$To) {
  $source = [IO.File]::ReadAllText((Join-Path $SourceRoot $File)).Replace("`r`n", "`n")
  $start = $source.IndexOf($From)
  $end = if ($start -lt 0) { -1 } elseif ($To) { $source.IndexOf($To, $start) } else { $source.Length }
  if ($end -lt 0) { throw "소스에서 찾지 못함: $From" }
  $source.Substring($start, $end - $start)
}
# 게임 함수와 배열만 대신하고 판단은 현재 소스를 그대로 쓴다.
$early = (Get-Part 'ai_services.inl' 'enum class AiStallScope' 'constexpr int ai_stalled_roll') +
         (Get-Part 'ai_services.inl' 'struct AiDefeat {' 'ui_detail::Hook ai_score_hook{};') +
         (Get-Part 'ai_services.inl' 'struct AiRoster {' 'AiRoster ai_roster(') +
         (Get-Part 'ai_transport_services.inl' 'struct AiTransportStaff {' 'std::atomic<bool> ai_transport_enabled') +
         (Get-Part 'ai_transport_services.inl' 'struct AiUrgentSupply {' 'struct AiFrontPlan {') +
         (Get-Part 'ai_services.inl' 'struct AiFrontSupply {' 'struct AiSupportConditions {')
$body = (Get-Part 'ai_transport_services.inl' 'void *ai_urgent_destination(' 'void *ai_transport_destination(') -replace '(?m)^//.*$', ''
$body += (Get-Part 'ai_march_services.inl' 'struct AiMarchTry {' 'game::NativePatchGroup ai_measured_patches') +
        (Get-Part 'ai_march_services.inl' 'thread_local void *ai_selection_army' 'bool set_ai_private_selection(') +
        (Get-Part 'ai_staff_services.inl' 'bool ai_staff_guard' 'bool ai_admin_free(') +
        (Get-Part 'ai_staff_services.inl' '// 원군으로 뽑힌 무장의 도시를 적는다' '') +
        (Get-Part 'ai_share_services.inl' 'enum AiShareNote {' '') +
        (Get-Part 'ai_services.inl' 'bool ai_is_player_force(' 'bool set_ai_income(') +
        (Get-Part 'ai_services.inl' 'struct AiPendingBattle {' 'ui_detail::Hook ai_auto_result_hook') +
        (Get-Part 'ai_services.inl' 'void ai_note_battle(' '// 자동 전투는') +
        (Get-Part 'ai_free_services.inl' 'struct AiFreeFailure {' 'struct AiFreeAttempt {') +
        (Get-Part 'ai_free_services.inl' 'using AiFreeMove =' 'std::uintptr_t ai_free_depart(')
$output = Join-Path $root 'out/ai-march-check'
[IO.Directory]::CreateDirectory($output) | Out-Null
$cpp = Join-Path $output 'check.cpp'
$exe = Join-Path $output 'check.exe'
$check = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'AiMarchChecks.cpp'))
[IO.File]::WriteAllText($cpp, $check.Replace('// @EARLY@', $early).Replace('// @BODY@', $body))
& $Compiler /nologo /std:c++latest /EHsc /utf-8 /Od "/Fo$output\check.obj" "/Fe$exe" $cpp
if ($LASTEXITCODE -ne 0) { throw '출진 보강 검사 컴파일 실패' }
& $exe (Join-Path $PSScriptRoot 'ai-original-cases.txt')
if ($LASTEXITCODE -ne 0) { throw '출진 보강 검사 실패' }
