# 자동 업데이트용 릴리스 목록 만들기·서명·확인 (docs/design/Auto_Update.md 5·6장).
#
#   pwsh tools/release/release_manifest.ps1 new-key
#       서명 키 쌍을 만든다. 비밀 키는 $KeyDir 에, 사본은 $BackupDir 에 둔다. 공개 키를 C++ 배열로 찍는다.
#   pwsh tools/release/release_manifest.ps1 build -Release out/release -Assets a.zip,b.zip [-Notice url] [-Summaries json] [-Removes json] [-Requires json]
#       압축들에서 mod.json 을 읽어 manifest.json 을 만들고 서명(manifest.json.sig)한다.
#   pwsh tools/release/release_manifest.ps1 verify -Release out/release
#       manifest.json 의 서명과 압축 해시를 확인한다.
#
# 서명: ECDSA P-256 + SHA-256, 서명값은 r||s 64바이트(IEEE P1363). 업데이트 디엘엘은 이것을 BCryptVerifySignature 로 본다.
param(
    [Parameter(Mandatory, Position = 0)][ValidateSet('new-key', 'build', 'verify', 'public-key')][string]$Command,
    [string]$Release = 'out/release',
    [string[]]$Assets = @(),
    [string]$Notice = '',
    [string]$Summaries = '',
    [string]$Removes = '',
    [string]$Requires = '',
    [ValidateRange(0, 2147483647)][int]$Issue = 0,
    [string]$KeyDir = (Join-Path $HOME '.s8-release'),
    [string]$BackupDir = 'D:\S8ModManager-release-key'
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$keyName = 'release-signing.pem'

function Read-PrivateKey {
    $path = Join-Path $KeyDir $keyName
    if (-not (Test-Path $path)) { throw "서명 키가 없습니다: $path (new-key 로 만들거나 백업에서 되살리십시오)" }
    $key = [System.Security.Cryptography.ECDsa]::Create()
    $key.ImportFromPem((Get-Content $path -Raw))
    return $key
}

function Show-PublicKey([System.Security.Cryptography.ECDsa]$key) {
    $p = $key.ExportParameters($false)
    $bytes = $p.Q.X + $p.Q.Y
    $hex = ($bytes | ForEach-Object { '0x{0:X2}' -f $_ }) -join ', '
    Write-Output "공개 키(X||Y, 64바이트) — src/updater/release_key.h 에 넣는다:"
    Write-Output $hex
}

function Get-ModJson([string]$zipPath) {
    $zip = [System.IO.Compression.ZipFile]::OpenRead($zipPath)
    try {
        $entries = $zip.Entries | Where-Object { $_.FullName -match '^scripts/mods/[^/]+/mod\.json$' }
        if (@($entries).Count -ne 1) { throw "$zipPath 에 mod.json 이 하나가 아닙니다." }
        $reader = [System.IO.StreamReader]::new(@($entries)[0].Open())
        try { return $reader.ReadToEnd() | ConvertFrom-Json } finally { $reader.Dispose() }
    } finally { $zip.Dispose() }
}

switch ($Command) {
    'new-key' {
        $path = Join-Path $KeyDir $keyName
        if (Test-Path $path) { throw "이미 키가 있습니다: $path. 덮어쓰면 배포된 매니저가 새 릴리스를 거부합니다." }
        New-Item -ItemType Directory -Force $KeyDir, $BackupDir | Out-Null
        $key = [System.Security.Cryptography.ECDsa]::Create([System.Security.Cryptography.ECCurve+NamedCurves]::nistP256)
        $pem = $key.ExportPkcs8PrivateKeyPem()
        Set-Content -Path $path -Value $pem -NoNewline -Encoding ascii
        Set-Content -Path (Join-Path $BackupDir $keyName) -Value $pem -NoNewline -Encoding ascii
        Write-Output "비밀 키: $path"
        Write-Output "백업: $(Join-Path $BackupDir $keyName)"
        Show-PublicKey $key
    }
    'public-key' { Show-PublicKey (Read-PrivateKey) }
    'build' {
        # pwsh -File 은 쉼표 목록을 한 문자열로 넘긴다.
        $Assets = @($Assets | ForEach-Object { $_ -split ',' } | Where-Object { $_ })
        if (-not $Assets) { throw '-Assets 로 압축 파일 이름을 주십시오.' }
        # -Removes: { 모드 id: [게임 폴더 기준 경로...] } — 새 판에서 빠진 지난 판 파일을 받는 쪽에서 지운다.
        $removal = if ($Removes) { Get-Content $Removes -Raw | ConvertFrom-Json -AsHashtable } else { @{} }
        $summary = if ($Summaries) { Get-Content $Summaries -Raw | ConvertFrom-Json -AsHashtable } else { @{} }
        # -Requires: { 모드 id: [모드 id...] } — 업데이트 때만 함께 받을 모드(예: 따로 낸 자료 묶음).
        # mod.json 의 dependencies 와 달리 게임을 띄울 때는 검사하지 않아, 아직 못 받은 이용자의 모드가 꺼지지 않는다.
        $required = if ($Requires) { Get-Content $Requires -Raw | ConvertFrom-Json -AsHashtable } else { @{} }
        $mods = foreach ($asset in $Assets) {
            $file = Join-Path $Release $asset
            $mod = Get-ModJson $file
            $entry = [ordered]@{
                id         = $mod.id
                name       = $mod.name
                version    = $mod.version
                apiVersion = $mod.apiVersion
                asset      = $asset
                size       = (Get-Item $file).Length
                sha256     = (Get-FileHash $file -Algorithm SHA256).Hash.ToLowerInvariant()
                summary    = [string]$summary[$mod.id]
                remove     = @($removal[$mod.id] | Where-Object { $_ })
                requires   = @(@(@($mod.dependencies) | Where-Object { $_ } | ForEach-Object { if ($_ -is [string]) { $_ } else { $_.id } }) +
                               @($required[$mod.id] | Where-Object { $_ }) | Select-Object -Unique)
            }
            $entry
        }
        foreach ($entry in $mods) {
            $version = [string]$entry.version
            if ($Issue) {
                if ($version -cnotmatch ('^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)-fix\.' + $Issue + '\.(0|[1-9][0-9]*)$')) {
                    throw "$($entry.id) $version : 이슈 $Issue 진단판 버전이 필요합니다."
                }
            } elseif ($version -notmatch '^\d+\.\d+\.\d+$') {
                throw "$($entry.id) $version : 진단판은 -Issue 옵션으로 별도 배포하십시오."
            }
        }
        if ($Issue -and 's8.manager' -notin @($mods.id)) {
            throw '진단판에는 채널을 선택하는 s8.manager 패키지가 필요합니다.'
        }
        $manifest = [ordered]@{
            format    = 1
            published = (Get-Date).ToString('yyyy-MM-ddTHH:mm:sszzz')
            notice    = $Notice
            mods      = @($mods)
        }
        $json = $manifest | ConvertTo-Json -Depth 5
        $bytes = [System.Text.UTF8Encoding]::new($false).GetBytes($json)
        [System.IO.File]::WriteAllBytes((Join-Path $Release 'manifest.json'), $bytes)
        $signature = (Read-PrivateKey).SignData($bytes, [System.Security.Cryptography.HashAlgorithmName]::SHA256)
        [System.IO.File]::WriteAllBytes((Join-Path $Release 'manifest.json.sig'), $signature)
        Write-Output "manifest.json: 모드 $(@($mods).Count)개, 서명 $($signature.Length)바이트"
    }
    'verify' {
        $bytes = [System.IO.File]::ReadAllBytes((Join-Path $Release 'manifest.json'))
        $signature = [System.IO.File]::ReadAllBytes((Join-Path $Release 'manifest.json.sig'))
        if (-not (Read-PrivateKey).VerifyData($bytes, $signature, [System.Security.Cryptography.HashAlgorithmName]::SHA256)) {
            throw '서명이 맞지 않습니다.'
        }
        $manifest = [System.Text.Encoding]::UTF8.GetString($bytes) | ConvertFrom-Json
        foreach ($mod in $manifest.mods) {
            $hash = (Get-FileHash (Join-Path $Release $mod.asset) -Algorithm SHA256).Hash.ToLowerInvariant()
            if ($hash -ne $mod.sha256) { throw "$($mod.asset) 해시가 다릅니다." }
            Write-Output "확인: $($mod.id) $($mod.version) $($mod.asset)"
        }
        Write-Output '서명과 해시가 모두 맞습니다.'
    }
}
