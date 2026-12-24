# 시험용 사본만 생성한다. 게임 폴더와 저장 파일은 변경하지 않는다.
# 자객 시험의 마지막 회차는 게임 안에서 실제 주인공 사망과 후계자 선택을 일으킨다.
param([Parameter(Mandatory)][ValidateSet('Faction','Raid','Duel','Politics','History')][string]$Stage)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot/../..").Path
$src="$root/src/mods/S8.Pungun.Soul"
$dest=(New-Item -ItemType Directory -Path "$root/out/soul-live-$Stage-$(Get-Date -Format yyyyMMddHHmmss)/src").FullName
Copy-Item "$src/*.cs","$src/memory-names.json","$PSScriptRoot/${Stage}Stage.cs" $dest
$project=(Get-Content "$src/S8.Soul.World.csproj" -Raw -Encoding utf8).Replace('Include="../','Include="'+$src+'/../')
$project | Set-Content "$dest/S8.Soul.World.csproj" -Encoding utf8

function Set-StageSource([string]$Name,[hashtable]$Changes) {
    $code=(Get-Content "$src/$Name.cs" -Raw -Encoding utf8).Replace("`r`n","`n")
    foreach ($item in $Changes.GetEnumerator()) {
        if (!$code.Contains($item.Key)) { throw "$Name 시험 각본을 연결할 위치가 없습니다. $($item.Key)" }
        $code=$code.Replace($item.Key,$item.Value)
    }
    $code | Set-Content "$dest/$Name.cs" -Encoding utf8
}

if ($Stage -eq 'Duel') {
    Set-StageSource SoulMod @{
        'World.CityRestConfirmed += AmbushAtRest;'='World.CityRestConfirmed += StageDuel;'
        'World.CityRestConfirmed -= AmbushAtRest;'='World.CityRestConfirmed -= StageDuel;'
    }
    Write-Output "$dest/S8.Soul.World.csproj"
    return
}
$handler='StageFactions'
if ($Stage -eq 'Politics') {
    $handler='StagePolitics'
    Set-StageSource SoulMarch @{ 'storage!.Set(PoliticsKey, next.Pack());'='' }
}
$intro='introPending = session.NeedsDream; World.RequestScreenReady();'
if ($Stage -eq 'Politics') { $intro='introPending = false; World.RequestPlayerReady();' }
if ($Stage -eq 'History') {
    $handler='StageHistory'
    Set-StageSource HeirRivalry @{
        'PoliticalBond(candidate,marchHero),Random.Shared.Next(100)'='PoliticalBond(candidate,marchHero),HistoryRoll'
    }
}
if ($Stage -eq 'Raid') {
    $handler='StageRaid'
    $intro='introPending = false; World.RequestPlayerReady();'
    Set-StageSource CouncilSilence @{
        ('File.AppendAllText(log,"자객 이름 또는 사건용 인물 준비 실패\n");' + "`n" + '            return;') =
            'File.AppendAllText(log,$"자객 준비 실패 {rival} / 시험 대역 사용\n"); rival=s.Sponsor;'
        'long duel=Practice.SceneDuel(rival);'='long duel=raidRound==0 || raidRound==4 ? 2 : 1;'
        'if (duel is 1 or 2 or 3 or 12) Practice.SceneDuel(0);'=''
        'int deathRoll=duel==2 ? Random.Shared.Next(100) : -1;'='int deathRoll=raidRound==4 ? 0 : 99;'
        'int clue=Random.Shared.Next(100);'='int clue=raidRound==2 ? 99 : 0;'
    }
    Set-StageSource SoulMarch @{ 'storage!.Set(PoliticsKey, next.Pack());'='' }
}
Set-StageSource SoulMod @{
    'World.PlayerReady += DiscussCouncil;'="World.PlayerReady += DiscussCouncil; World.PlayerReady += $handler;"
    'World.PlayerReady -= DiscussCouncil;'="World.PlayerReady -= DiscussCouncil; World.PlayerReady -= $handler;"
    'introPending = session.NeedsDream;'=$intro
}
Write-Output "$dest/S8.Soul.World.csproj"
