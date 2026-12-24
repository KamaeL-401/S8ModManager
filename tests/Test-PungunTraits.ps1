# 저장소 루트에서 풍운 에디터를 Release로 빌드한 뒤 실행한다.
param(
    [string]$GameDirectory="$PWD/out/scheme-battle-test/game",
    [string]$ExtendedDirectory="$HOME/Downloads/S8R_PK_CT_1.17EX"
)
$ErrorActionPreference='Stop'
$g=$GameDirectory
$x=$ExtendedDirectory
$ed="$g/scripts/mods/s8.editors"
$lua="$g/scripts/mods/s8.lua-effect/main.lua"
$w="$PWD/out/wind-$([guid]::NewGuid().ToString('N'))";$mods="$w/scripts/mods";$dest="$mods/s8.editors";$ld="$mods/s8.lua-effect";New-Item -ItemType Directory "$dest/assets",$ld|Out-Null
Copy-Item "$ed/mod.json" $dest; Copy-Item "$ed/assets/effect_definitions.json" "$dest/assets";Copy-Item "$g/scripts/mods/s8.lua-effect/mod.json",$lua $ld
$asm=[Reflection.Assembly]::LoadFrom("$PWD/src/PungunEditor/bin/Release/net10.0-windows/win-x64/풍운 에디터.dll")
$step=$asm.GetType("Wind.GraphStep");$gt=$asm.GetType("Wind.EffectGraph")
$ls=[Activator]::CreateInstance([System.Collections.Generic.List`1].MakeGenericType($step))
$ls.Add([Activator]::CreateInstance($step,@(0,70,302,78)))
$k='s8.lua-effect.wind-'+[guid]::NewGuid().ToString("N")
$graph=[Activator]::CreateInstance($gt,@($k,"풍운시험",0,0,$ls))
$code=$graph.Code()
$src=Get-Content "$ld/main.lua" -Raw
$next=$graph.Merge($src);if($graph.Merge($next) -cne $next){throw 'merge'}
[IO.File]::WriteAllText("$ld/main.lua",$next)
[void][Reflection.Assembly]::LoadFrom("$g/scripts/mods/s8.lua-effect/MoonSharp.Interpreter.dll")
$vm=[MoonSharp.Interpreter.Script]::new()
$ans=$vm.DoString("function effect(name) return function(t) test=t end end`n"+$code+"`nreturn test.battle_stat({},43,{kind='attack',morale=70}),test.battle_stat({},43,{kind='attack',morale=69}) or 0,test.battle_stat({},43,{kind='defense',morale=90}) or 0")
$values=$ans.Tuple.Number -join ',';if($values -ne '43,0,0'){throw $values};$values
$bt=$asm.GetType('Wind.TraitBook');$st=$asm.GetType('Wind.TraitSlot');
foreach($n in 138,1300){
if($n -eq 1300){Copy-Item "$x/hid.dll","$x/S8RPK_traits_default.json","$x/S8RPK_traits_extra.json" $w}
$book=[Activator]::CreateInstance($bt,@($w,$null));$slots=$book.Slots($n);$effect=$book.Choices|Where-Object Script -eq $k
$slots[0]=$st.GetConstructors()[0].Invoke(@($effect.psobject.BaseObject,43,$null));$book.Save($n,'풍운시험','전의 조건',2,$slots)
$copy=[Activator]::CreateInstance($bt,@($w,$null));$one=$copy.Slots($n)[0]
if($n -eq 1300){
    $first=Get-Content "$x/S8RPK_traits_extra.json" -Raw|ConvertFrom-Json
    $last=Get-Content "$w/S8RPK_traits_extra.json" -Raw|ConvertFrom-Json
    foreach($i in 0..298){
        $index=[string](1000+$i)
        if((ConvertTo-Json @($first.traits[$i],$first.customNames.$index) -Depth 6) -cne
           (ConvertTo-Json @($last.traits[$i],$last.customNames.$index) -Depth 6)){throw "기재 변경 $index"}
    }
    if((Get-FileHash "$w/S8RPK_traits_default.json").Hash -ne (Get-FileHash "$x/S8RPK_traits_default.json").Hash){throw "공통 파일 변경"}
}
if($one.Effect.Script -ne $k -or $one.Value -ne 43){throw 'readback'};"검사 $n $($one.Effect.Label) $($one.Value) $($copy.Ids.Count)"
}
$ErrorActionPreference='Stop'
$asm=[Reflection.Assembly]::LoadFrom("$PWD/src/PungunEditor/bin/Release/net10.0-windows/win-x64/풍운 에디터.dll")
$ft=$asm.GetType("Wind.FlowGraph")
$flow=$ft::From($graph)
$sample=$flow.Copy()
$unitType=$asm.GetType('Wind.UnitKind')
$wire=$asm.GetType('Wind.Wire')
$branch=[int]($flow.Units|Where-Object Kind -eq Branch).Id
$no=$flow.Add($unitType::Return,800,300,0,-5)
$flow.Connect($wire.GetConstructors()[0].Invoke(@($branch,1,$no,0)))
$rejected=0
try{$flow.Connect($wire.GetConstructors()[0].Invoke(@($branch,1,$branch,0)))}catch{$rejected++}
try{$flow.Connect($wire.GetConstructors()[0].Invoke(@($branch,0,$no,1)))}catch{$rejected++}
if($rejected -ne 2){throw '연결 오류'}
$gt=$asm.GetType('Wind.EffectGraph')
$graph=$gt::Read((Get-Content "$ld/main.lua" -Raw)) | Select-Object -First 1
$graph.Flow=$flow
$data=$graph.Merge('');$read=$gt::Read($data)|Select-Object -First 1
$code=$read.Code();$code
[void][Reflection.Assembly]::LoadFrom("$g/scripts/mods/s8.lua-effect/MoonSharp.Interpreter.dll")
$vm=[MoonSharp.Interpreter.Script]::new()
$ans=$vm.DoString("function effect(name) return function(t) test=t end end`n"+$code+"`nreturn test.battle_stat({},43,{kind='attack',morale=70}),test.battle_stat({},43,{kind='attack',morale=69}) or 0,test.battle_stat({},43,{kind='defense',morale=90}) or 0")
$values=$ans.Tuple.Number -join ',';if($values -ne '43,-5,0'){throw $values};$values

$handlers=@{}
foreach($i in 0..($ft::Events.Length-1)){
    $state=$ft::From($null)
    $state.Units[0].A=$i
    $vm.DoString($state.Compile($k,'시점','설명'))|Out-Null
    $handler=$vm.DoString("for k,v in pairs(test) do if type(v)=='function' then return k end end").String
    $handlers[$handler]=1
}
if($handlers.Count -ne 12){throw '발동 시점 누락'}
foreach($case in @(
    @(8,220,"test.city_income({},1,{kind='gold',city={gold=145}})",145),
    @(13,121,"test.scheme({strength=93},1,{kind='sabotage'})",93),
    @(15,106,"test.inspection_cost({},1,{action=6})",6),
    @(19,301,"test.tactic_receive({},1,{caster={morale=70}})==false and 1 or 0",1),
    @(22,0,"test.tactic_area({},1,{})=='around_target' and 1 or 0",1),
    @(23,0,"test.battle_stat({},1,{kind='tactic_hit'})=='ignite' and 1 or 0",1)
)){
    $state=$ft::From($null)
    $state.Units[0].A=$case[0]
    $state.Units[1].B=2
    if($case[1]){
        $field=$state.Add([Enum]::ToObject($unitType,$case[1]),0,0,0,0)
        $state.Connect($wire.GetConstructors()[0].Invoke(@($field,0,2,1)))
    }
    $vm.DoString($state.Compile($k,'시점','설명'))|Out-Null
    if($vm.DoString("return "+$case[2]).Number -ne $case[3]){throw $case[2]}
}
foreach($case in @(
    @(7,220,260,"local c={gold=12}; local line=test.month_changed({},1,{city=c}); return c.gold,line"),
    @(17,313,317,"local u={destroyed=12,add_morale=function(self,n) self.m=n end}; local line=test.unit_action_end(u,1,{}); return u.m,line")
)){
    $state=$ft::From($null)
    $state.Units[0].A=$case[0]
    $state.Units[1].Line='발동 "확인"'
    $field=$state.Add([Enum]::ToObject($unitType,$case[1]),0,0,0,0)
    $change=$state.Add([Enum]::ToObject($unitType,$case[2]),0,0,0,0)
    $state.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$change,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($field,0,$change,1)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($change,0,2,0)))
    $graph.Flow=$state
    $saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
    $vm.DoString($saved.Code())|Out-Null
    $result=$vm.DoString($case[3]).Tuple
    if($result[0].Number -ne 12 -or $result[1].String -cne '발동 "확인"'){throw '발동 대사'}
}
"발동 시점 $($ft::Events.Length)개, 처리 함수 $($handlers.Count)개 확인"
$state=$ft::From($null)
$player=$state.Add($unitType::PlayerInfo,0,150,0,0)
$sum=$state.Add($unitType::Add,220,150,0,0)
$state.Get($player).Mask=12
$state.Connect($wire.GetConstructors()[0].Invoke(@($player,2,$sum,0)))
$state.Connect($wire.GetConstructors()[0].Invoke(@($player,3,$sum,1)))
$state.Connect($wire.GetConstructors()[0].Invoke(@($sum,0,2,1)))
$graph.Flow=$state
$saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
$round=$ft::From($saved)
if($round.Get($player).Mask -ne 12){throw '체크 저장'}
$vm.DoString('game={player={strength=71,intelligence=92}}')|Out-Null
$vm.DoString($saved.Code())|Out-Null
if($vm.DoString("return test.battle_stat({},0,{kind='attack'})").Number -ne 163){throw '다중 출력'}
$state=$ft::From($null)
$old=$state.Add([Enum]::ToObject($unitType,141),0,0,0,0)
$state.Connect($wire.GetConstructors()[0].Invoke(@($old,0,2,1)))
$graph.Flow=$state
$upgraded=$ft::From($graph)
if($upgraded.Get($old).Kind -ne $unitType::PlayerInfo -or $upgraded.Wires[1].Output -ne 2){throw '기존 단자 보존'}
$vm.DoString($upgraded.Compile($k,'기존','시험'))|Out-Null
if($vm.DoString("return test.battle_stat({},0,{kind='attack'})").Number -ne 71){throw '기존 값 보존'}
'조회 노드 다중 출력과 이전 연결 복원 확인'
$changes=$ft::From($null)
$changes.Units[0].A=7
$changes.Units[1].X=760
$person=$changes.Add($unitType::ChangeOfficer,250,0,0,0)
$city=$changes.Add($unitType::ChangeCity,505,0,0,0)
$from=$changes.Add($unitType::OfficerInfo,0,155,0,0)
$changes.Get($from).Mask=12
$changes.Get($person).Mask=6
$changes.Get($city).Mask=257
$changes.Units[3]=$changes.Get($city).WithValue(1,1500).WithValue(9,87)
$changes.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$person,0)))
$changes.Connect($wire.GetConstructors()[0].Invoke(@($person,0,$city,0)))
$changes.Connect($wire.GetConstructors()[0].Invoke(@($city,0,2,0)))
$changes.Connect($wire.GetConstructors()[0].Invoke(@($from,2,$person,3)))
$changes.Connect($wire.GetConstructors()[0].Invoke(@($from,3,$person,2)))
$graph.Flow=$changes
$saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
$vm.DoString($saved.Code())|Out-Null
$result=$vm.DoString('local o={strength=59,intelligence=87,charm=31}; local c={gold=44,grain=7,public_order=93}; test.month_changed(o,1,{city=c}); return o.strength,o.intelligence,o.charm,c.gold,c.grain,c.public_order')
if(($result.Tuple.Number -join ',') -ne '87,59,31,1500,7,87'){throw '선택한 항목만 변경'}
$legacy=$ft::From($null)
$legacy.Units[0].A=7
$action=$legacy.Add([Enum]::ToObject($unitType,268),0,0,0,45)
$num=$legacy.Add($unitType::Number,0,0,79,0)
$legacy.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$action,0)))
$legacy.Connect($wire.GetConstructors()[0].Invoke(@($action,0,2,0)))
$legacy.Connect($wire.GetConstructors()[0].Invoke(@($num,0,$action,1)))
$graph.Flow=$legacy
$fixed=$ft::From($graph)
$fixed.Validate()
if($fixed.Get($action).Kind -ne $unitType::ChangeCity -or $fixed.Get($action).ValueAt(9) -ne 45){throw '기존 변경 노드 복원'}
$vm.DoString($fixed.Compile($k,'도시','변경'))|Out-Null
if($vm.DoString('local c={}; test.month_changed({},1,{city=c}); return c.public_order').Number -ne 79){throw '기존 변경 입력선'}
'무장·도시 변경과 기존 입력선 복원 확인'
$dialogue=$ft::From($null)
$dialogue.Units[0].A=16
$dialogue.Units[1].X=540
$show=$dialogue.Add($unitType::ShowLine,270,0,0,0)
$literal=$dialogue.Add($unitType::TextLiteral,0,160,0,0)
$dialogue.Get($literal).Line='가자, "전군" 전진!\승리'
$dialogue.Get($show).Line='기존 대사'
$dialogue.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$show,0)))
$dialogue.Connect($wire.GetConstructors()[0].Invoke(@($show,0,2,0)))
$dialogue.Connect($wire.GetConstructors()[0].Invoke(@($literal,0,$show,1)))
$graph.Flow=$dialogue
$saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
$vm.DoString($saved.Code())|Out-Null
$call='local msg; test.turn_start({},1,{show=function(self,line) msg=line end}); return msg'
if($vm.DoString($call).String -cne $dialogue.Get($literal).Line){throw '문자열 저장 및 발동'}
$restored=$dialogue.Copy()
$restored.Wires.RemoveAt(2)
$restored.Units.RemoveAt(3)
$vm.DoString($restored.Compile($k,'대사','시험'))|Out-Null
if($vm.DoString($call).String -cne '기존 대사'){throw '대사 복원'}
foreach($eventIndex in 0,7,18){
    $state=$ft::From($null)
    $state.Units[0].A=$eventIndex
    $idText=$state.Add($unitType::TextLiteral,0,100,0,0)
    $state.Get($idText).Line='전진하라!'
    $wrong=$false
    try{$state.Connect($wire.GetConstructors()[0].Invoke(@($idText,0,2,1)))}catch{$wrong=$true}
    if(!$wrong){throw '문자열 단자 구분'}
    $state.Connect($wire.GetConstructors()[0].Invoke(@($idText,0,2,2)))
    $vm.DoString($state.Compile($k,'대사','시험'))|Out-Null
    $call=switch($eventIndex){0{"local n,line=test.battle_stat({},1,{kind='attack'}); return line"} 7{'return test.month_changed({},1,{})'} 18{'return test.turn_end({},1,{})'}}
    if($vm.DoString($call).String -cne '전진하라!'){throw '대사 반환'}
}
'문자열 연결 및 대사 반환 확인'
foreach($pick in @(@('CityValue',45),@('FacilityValue',5),@('SiteValue',32),@('PositionValue',2),@('TroopValue',6),@('TerrainValue',4),@('WeatherValue',3))){
    $state=$ft::From($null)
    $value=$state.Add($unitType::($pick[0]),0,150,$pick[1],0)
    $state.Connect($wire.GetConstructors()[0].Invoke(@($value,0,2,1)))
    $graph.Flow=$state
    $saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
    $vm.DoString($saved.Code())|Out-Null
    if($vm.DoString("return test.battle_stat({},0,{kind='attack'})").Number -ne $pick[1]){throw "이름 선택 $($pick[0])"}
}
$state=$ft::From($null)
$enemy=$state.Add($unitType::OtherInfo,0,0,0,0)
$state.Get($enemy).Mask=32
$cavalry=$state.Add($unitType::TroopValue,0,150,6,0)
$same=$state.Add($unitType::Equal,200,0,0,0)
$fork=$state.Add($unitType::Branch,300,0,0,0)
$state.Wires.Clear()
foreach($link in @(1,0,$fork,0),@($enemy,5,$same,0),@($cavalry,0,$same,1),@($same,0,$fork,1),@($fork,0,2,0)){
    $state.Connect($wire.GetConstructors()[0].Invoke($link))
}
$state.Units[1].B=9
$vm.DoString($state.Compile($k,'상대 병종','시험'))|Out-Null
$result=$vm.DoString("return test.battle_stat({},0,{kind='attack',opponent={troop=6}}),test.battle_stat({},0,{kind='attack',opponent={troop=5}}) or 0")
if(($result.Tuple.Number -join ',') -ne '9,0'){throw '상대 병종 비교'}
$culture=[Globalization.CultureInfo]::CurrentCulture
try{
    [Globalization.CultureInfo]::CurrentCulture='de-DE'
    foreach($ratio in 1.5,-0.25){
        $state=$ft::From($null)
        $real=$state.Add($unitType::Decimal,0,150,0,0)
        $state.Get($real).Real=[decimal]$ratio
        $times=$state.Add($unitType::Multiply,200,150,0,0)
        $basis=$state.Add($unitType::TraitInfo,0,300,0,0)
        $state.Get($basis).Mask=8
        $state.Connect($wire.GetConstructors()[0].Invoke(@($basis,3,$times,0)))
        $state.Connect($wire.GetConstructors()[0].Invoke(@($real,0,$times,1)))
        $state.Connect($wire.GetConstructors()[0].Invoke(@($times,0,2,1)))
        $graph.Flow=$state
        $saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
        $vm.DoString($saved.Code())|Out-Null
        if($vm.DoString("return test.battle_stat({},0,{kind='attack',amount=30})").Number -ne 30*$ratio){throw "소수 $ratio"}
    }
}finally{[Globalization.CultureInfo]::CurrentCulture=$culture}
foreach($wrong in 1.2345,1000001){
    $state.Get($real).Real=[decimal]$wrong
    $denied=$false
    try{$state.Validate()}catch{$denied=$true}
    if(!$denied){throw "소수 범위 $wrong"}
}
# 정수만 받는 자리에는 내림한 값을 전달한다.
foreach($case in @(
    @(7,'ChangeOfficer',2,1,'local o={}; test.month_changed(o,1,{}); return o.leadership'),
    @(17,[Enum]::ToObject($unitType,317),0,1,'local u={}; function u:add_morale(n) self.m=n end; test.unit_action_end(u,1,{}); return u.m')
)){
    $state=$ft::From($null)
    $state.Units[0].A=$case[0]
    $real=$state.Add($unitType::Decimal,0,150,0,0)
    $state.Get($real).Real=[decimal]12.75
    $act=$state.Add([Enum]::Parse($unitType,"$($case[1])"),250,0,0,0)
    if($case[0] -eq 7){$state.Get($act).Mask=1}
    $state.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$act,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($act,0,2,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($real,0,$act,1)))
    $vm.DoString($state.Compile($k,'내림','시험'))|Out-Null
    if($vm.DoString($case[4]).Number -ne 12){throw "정수 자리 $($case[1])"}
}
$state=$ft::From($null)
$state.Units[0].A=15
$real=$state.Add($unitType::Decimal,0,150,0,0)
$state.Get($real).Real=[decimal]-2.5
$state.Connect($wire.GetConstructors()[0].Invoke(@($real,0,2,1)))
$vm.DoString($state.Compile($k,'견문','시험'))|Out-Null
if($vm.DoString('return test.inspection_cost({},1,{action=2})').Number -ne -3){throw '견문 내림'}
foreach($on in 1,0){
    $state=$ft::From($null)
    $state.Units[0].A=5
    $state.Units.RemoveAt(1);$state.Wires.Clear()
    $end=$state.Add($unitType::ReturnBool,300,0,0,0)
    $flag=$state.Add($unitType::Toggle,0,150,$on,0)
    $state.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$end,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($flag,0,$end,1)))
    $vm.DoString($state.Compile($k,'전환','시험'))|Out-Null
    if($vm.DoString("return test.battle_stat({},0,{kind='burn_damage'})").Boolean -ne [bool]$on){throw "참·거짓 $on"}
}
if($ft::MenuEntries.Key -contains $unitType::True -or $ft::MenuEntries.Key -notcontains $unitType::Toggle){throw '논리 목록'}
$plain=$ft::From($null);$graph.Flow=$plain
if($graph.Merge('') -match '"Real"'){throw '기존 저장 형식'}
'이름 선택, 소수, 참·거짓 전환 확인'
foreach($case in @(
    @('Floor',2.5,2),@('Floor',-2.5,-3),@('Ceiling',2.1,3),@('Ceiling',-2.5,-2),
    @('Round',2.5,3),@('Round',2.4,2),@('Round',-2.6,-3),@('Round',-2.5,-2)
)){
    # 최종 내림과 섞이지 않도록 10을 곱해 반환한다.
    $state=$ft::From($null)
    $real=$state.Add($unitType::Decimal,0,150,0,0)
    $state.Get($real).Real=[decimal]$case[1]
    $convert=$state.Add($unitType::($case[0]),200,150,0,0)
    $times=$state.Add($unitType::Multiply,400,150,0,10)
    $state.Connect($wire.GetConstructors()[0].Invoke(@($real,0,$convert,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($convert,0,$times,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($times,0,2,1)))
    $vm.DoString($state.Compile($k,'정수 변환','시험'))|Out-Null
    if($vm.DoString("return test.battle_stat({},0,{kind='attack'})").Number -ne 10*$case[2]){throw "$($case[0]) $($case[1])"}
}
$state=$ft::From($null)
$basis=$state.Add($unitType::UnitInfo,0,150,0,0)
$state.Get($basis).Mask=8
$number=$state.Add($unitType::BoolToNumber,200,150,0,0)
$times=$state.Add($unitType::Multiply,400,150,0,15)
$state.Connect($wire.GetConstructors()[0].Invoke(@($basis,3,$number,0)))
$state.Connect($wire.GetConstructors()[0].Invoke(@($number,0,$times,0)))
$state.Connect($wire.GetConstructors()[0].Invoke(@($times,0,2,1)))
$vm.DoString($state.Compile($k,'논리 변환','시험'))|Out-Null
$result=$vm.DoString("return test.battle_stat({},0,{kind='attack',defending=true}),test.battle_stat({},0,{kind='attack',defending=false})")
if(($result.Tuple.Number -join ',') -ne '15,0'){throw '논리를 숫자로'}
foreach($n in 0,-7){
    $state=$ft::From($null)
    $state.Units[0].A=5
    $state.Units.RemoveAt(1);$state.Wires.Clear()
    $end=$state.Add($unitType::ReturnBool,300,0,0,0)
    $truth=$state.Add($unitType::NumberToBool,0,150,$n,0)
    $state.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$end,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($truth,0,$end,1)))
    $vm.DoString($state.Compile($k,'숫자 변환','시험'))|Out-Null
    if($vm.DoString("return test.battle_stat({},0,{kind='burn_damage'})").Boolean -ne ($n -ne 0)){throw "숫자를 논리로 $n"}
}
$culture=[Globalization.CultureInfo]::CurrentCulture
try{
    [Globalization.CultureInfo]::CurrentCulture='de-DE'
    foreach($case in @(20,'20'),@(-1.25,'-1.25'),@(0.3,'0.3'),@(150000,'150000')){
        foreach($eventIndex in 0,16){
            $state=$ft::From($null)
            $state.Units[0].A=$eventIndex
            $real=$state.Add($unitType::Decimal,0,150,0,0)
            $state.Get($real).Real=[decimal]$case[0]
            $words=$state.Add($unitType::NumberToText,200,150,0,0)
            $state.Connect($wire.GetConstructors()[0].Invoke(@($real,0,$words,0)))
            $state.Connect($wire.GetConstructors()[0].Invoke(@($words,0,2,2)))
            $graph.Flow=$state
            $saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
            $vm.DoString($saved.Code())|Out-Null
            $call=if($eventIndex){'return test.turn_start({},1,{})'}else{"local n,line=test.battle_stat({},1,{kind='attack'}); return line"}
            $actual=$vm.DoString($call).String
            if($actual -cne $case[1]){throw "숫자를 글로 $actual"}
        }
    }
}finally{[Globalization.CultureInfo]::CurrentCulture=$culture}
$state.Units[0].A=8
if($state.Available($unitType::NumberToText)){throw '대사 없는 시점의 글 변환'}
'논리, 정수, 글 변환 확인'
$state=$ft::From($null)
$who=$state.Add($unitType::OfficerValue,0,150,885,0)
$state.Connect($wire.GetConstructors()[0].Invoke(@($who,0,2,1)))
$graph.Flow=$state
$saved=$gt::Read($graph.Merge(''))|Select-Object -First 1
$vm.DoString($saved.Code())|Out-Null
if($vm.DoString("return test.battle_stat({},0,{kind='attack'})").Number -ne 885){throw '무장 번호 출력'}
$hidden=[Reflection.BindingFlags]'Instance,NonPublic,Public,Static'
$host1=[Windows.Forms.Form]::new()
$host1.StartPosition='Manual';$host1.Location=[Drawing.Point]::new(-3000,0);$host1.ClientSize=[Drawing.Size]::new(900,600)
$board=[Activator]::CreateInstance($asm.GetType('Wind.GraphCanvas'))
$host1.Controls.Add($board)
$board.LoadTroops($g)
$host1.Show()
try{
    if($board.Officers.Names[884] -ne '뇌서' -or $board.Officers.Names[885] -ne '뇌서'){throw '무장 이름'}
    $dots=foreach($id in 884,885){
        $face=$board.Officers.Portrait($id)
        if(!$face -or $face.Width -ne 96 -or $face.Height -ne 96){throw "초상화 $id"}
        (0..95|ForEach-Object{$face.GetPixel($_,48).ToArgb()}) -join ','
    }
    if($dots[0] -ceq $dots[1]){throw '동명이인 초상화 구분'}
    if($board.Officers.Portrait(60000)){throw '없는 무장 초상화'}
    foreach($kindName in 'OfficerValue','LookupOfficer','InspectionCost'){
        $state=$ft::From($null)
        $node=$state.Add($unitType::$kindName,0,150,0,2)
        $board.LoadGraph($state)
        $board.PickOfficer($node,[Drawing.Point]::new(10,10))
        $picker=$board.OfficerMenu
        $picker.Search('뇌서')
        if(($picker.Found -join ',') -ne '884,885'){throw "이름 검색 $($picker.Found -join ',')"}
        $picker.Move(1);$picker.Accept()
        if($board.Graph.Get($node).A -ne 885 -or $board.Graph.Get($node).B -ne 2){throw "무장 선택 $kindName"}
        $board.PickOfficer($node,[Drawing.Point]::new(10,10))
        if($picker.Current -ne 885){throw '현재 무장 표시'}
        # 신무장처럼 원작 목록에 없는 번호도 직접 지정한다.
        $picker.Search('5201')
        if(($picker.Found -join ',') -ne '5201'){throw '번호 직접 입력'}
        $picker.Accept()
        if($board.Graph.Get($node).A -ne 5201){throw '번호 직접 선택'}
        $board.History($false)
        if($board.Graph.Get($node).A -ne 885){throw '무장 선택 취소'}
    }
}finally{$host1.Close();$host1.Dispose()}
'무장 이름과 초상화 선택 확인'
if($copy.NameOf(201) -ne '괴물' -or $copy.NameOf(202) -ne '잔병첩보'){throw '통합치트 이름'}
foreach($kind in 'For','While','Repeat','Break','Limit'){
    $state=$ft::From($null)
    $loopKind=switch($kind){'Break'{'For'} 'Limit'{'While'} default{$kind}}
    $loop=$state.Add([Enum]::Parse($unitType,$loopKind),0,0,0,4)
    $state.Connect($wire.GetConstructors()[0].Invoke(@(1,0,$loop,0)))
    $state.Connect($wire.GetConstructors()[0].Invoke(@($loop,1,2,0)))
    $readVar=$state.Add($unitType::Read,0,0,0,0)
    $state.Connect($wire.GetConstructors()[0].Invoke(@($readVar,0,2,1)))
    $sum=$state.Add($unitType::Accumulate,0,0,0,1)
    $state.Connect($wire.GetConstructors()[0].Invoke(@($loop,0,$sum,0)))
    if($kind -eq 'For'){
        $idx=$state.Add($unitType::Index,0,0,0,0)
        $state.Connect($wire.GetConstructors()[0].Invoke(@($idx,0,$sum,1)))
    }elseif($kind -eq 'Break'){
        $stop=$state.Add($unitType::Break,0,0,0,0)
        $state.Connect($wire.GetConstructors()[0].Invoke(@($sum,0,$stop,0)))
    }else{
        if($kind -eq 'Limit'){$condition=$state.Add($unitType::True,0,0,0,0)}
        else{
            $op=if($kind -eq 'While'){$unitType::Less}else{$unitType::AtLeast}
            $condition=$state.Add($op,0,0,0,4)
            $state.Connect($wire.GetConstructors()[0].Invoke(@($readVar,0,$condition,0)))
        }
        $state.Connect($wire.GetConstructors()[0].Invoke(@($condition,0,$loop,1)))
    }
    $graph.Flow=$state
    $vm.DoString($graph.Code())|Out-Null
    $actual=$vm.DoString("return test.battle_stat({},43,{kind='attack'})").Number
    $expected=switch($kind){'For'{10} 'Break'{1} 'Limit'{256} default{4}}
    if($actual -ne $expected){throw "$kind $actual"}
    "$kind $actual"
}
$defaultHash=(Get-FileHash "$w/S8RPK_traits_default.json").Hash
$extraHash=(Get-FileHash "$w/S8RPK_traits_extra.json").Hash
$copy.SaveVoice(71,13)
$copy.SaveVoice(1300,0)
$copy=[Activator]::CreateInstance($bt,@($w,$null))
if($copy.VoiceOf(71) -ne 13 -or $copy.VoiceOf(1300) -ne 0 -or $copy.VoiceOf(72) -ne -1){throw '음성 다시 읽기'}
$copy.SaveVoice(71,-1)
if($copy.VoiceOf(71) -ne -1 -or $copy.VoiceOf(1300) -ne 0){throw '음성 해제'}
if((Get-FileHash "$w/S8RPK_traits_default.json").Hash -ne $defaultHash -or (Get-FileHash "$w/S8RPK_traits_extra.json").Hash -ne $extraHash){throw '음성 외 변경'}
$described=0
foreach($id in $copy.Ids){
    foreach($slot in $copy.Slots($id)){
        if($slot.Effect.Type -eq 0){continue}
        if(!$slot.Effect.Template){throw "설명 누락 $id $($slot.Effect.Label)"}
        $described++
    }
}
"설명 $described"
$use=$copy.Choices|Where-Object Type -eq 250
if($use.Describe(29,'5') -notmatch '치료.*5회'){throw '전법 설명'}
$flow=$sample
$flow.Units.RemoveAt(3)
$flow.Units.RemoveAt(2)
$flow.Wires.RemoveAt(2)
$flow.Wires.RemoveAt(1)
foreach($case in @(@('IsTroop',17,'troop'),@('IsTroop',27,'troop'),@('IsTerrain',11,'terrain'),@('IsWeather',2,'weather'))){
    $state=$flow.Copy()
    $node=$state.Add([Enum]::Parse($unitType,$case[0]),0,200,$case[1],0)
    $state.Connect($wire.GetConstructors()[0].Invoke(@($node,0,$branch,1)))
    $graph.Flow=$state
    $restored=$gt::Read($graph.Merge(''))|Select-Object -First 1
    $vm.DoString($restored.Code())|Out-Null
    $result=$vm.DoString("return test.battle_stat({},43,{kind='attack',$($case[2])=$($case[1])}),test.battle_stat({},43,{kind='attack',$($case[2])=0}) or 0")
    if(($result.Tuple.Number -join ',') -ne '43,0'){throw $case[0]}
    "$($case[0]) $($case[1]) 확인"
}
$mapDir="$mods/s8.pungun/map"
New-Item -ItemType Directory -Force $mapDir|Out-Null
'{"cities":{"67":{"name":"이릉"}}}'|Set-Content "$mapDir/cities-map.json"
foreach($pair in $ft::MenuEntries){
    $probe=$ft::From($null)
    $probeId=$probe.Add($pair.Key,0,0,0,0)
    $unit=$probe.Get($probeId)
    for($pin=0;$pin -lt $unit.Spec.Inputs.Length;$pin++){
        $label=$unit.InputLabel($pin)
        if(!$label -or $label -eq $unit.Spec.Name -or $label -in '첫째','둘째'){throw "입력 이름 $($pair.Key) $pin"}
    }
}
$soldiers="$mods/s8.pungun/assets/data"
New-Item -ItemType Directory -Force $soldiers|Out-Null
'{"soldierTypes":[{"id":27,"name":"추가병종"}]}'|Set-Content "$soldiers/technique-balance.json"
$ErrorActionPreference="Stop"
Add-Type -AssemblyName System.Windows.Forms
$asm=[Reflection.Assembly]::LoadFrom("$PWD/src/PungunEditor/bin/Release/net10.0-windows/win-x64/풍운 에디터.dll")
$editor=[Activator]::CreateInstance($asm.GetType("Wind.Editor"),@($w))
$flags=[Reflection.BindingFlags]'Instance,NonPublic'

$layoutPath="$w/graph-layout.txt"
$editor.GetType().GetField("graphLayoutPath",$flags).SetValue($editor,$layoutPath)
$ui="$w/check";[void][IO.Directory]::CreateDirectory($ui)
$editor.GetType().GetField("traitGame",$flags).SetValue($editor,$w)
function Assert-WindMaximized($window) {
    if($window.WindowState -ne 'Maximized'){throw "최대화 오류 $($window.Bounds)"}
}
function Test-Resize($window,$control){
    $fit=$asm.GetType('Wind.WindWindow').GetMethod('FitLayout',$flags)
    $fit.Invoke($window,@())
    $original=@($control.Width,$control.Font.Height)
    $window.WindowState='Normal'
    $window.Size=[Drawing.Size]::new(1120,760)
    $fit.Invoke($window,@())
    $small=@($control.Width,$control.Font.Height)
    $window.WindowState='Maximized'
    $fit.Invoke($window,@())
    [Windows.Forms.Application]::DoEvents()
    if($control.Width -ne $original[0] -or $control.Font.Height -ne $original[1]){throw "크기 복원 $original $($control.Width) $($control.Font.Height)"}
    if($window.Width -gt 1600 -and ($small[0] -ge $original[0] -or $small[1] -ge $original[1])){throw "크기 조정 $small $original"}
    Write-Host "$($window.Text) $small -> $original"
}
$editor.Show()
[Windows.Forms.Application]::DoEvents()
Assert-WindMaximized $editor
Test-Resize $editor ($editor.GetType().GetField("nav",$flags).GetValue($editor))

$test=@{done=0;err=""}
$timer=[System.Windows.Forms.Timer]::new();$timer.Interval=600
$timer.Add_Tick({
    $timer.Stop()
    $form=[System.Windows.Forms.Application]::OpenForms|Where-Object {$_.Text -like '풍운 에디터*'}|Select-Object -Last 1
    try{
        if(!$form){throw "창 없음"}
        Assert-WindMaximized $form
        if($test.done -eq 2){
            $canvas=$form.Controls[0].Controls[0]
            $effect=$form.Controls[2].Controls[0].SelectedItem
            if($effect.Id -ne $test.effect){throw '마지막 효과 복원'}
            foreach($key in 'scale','ox','oy'){
                $actual=$canvas.GetType().GetField($key,$flags).GetValue($canvas)
                if([Math]::Abs($actual-$test[$key]) -gt 0.01){throw "화면 복원 $key $actual / $($test[$key])"}
            }
            if($canvas.Selected -ne 2){throw '노드 선택 복원'}
            $picker=$form.Controls[2].Controls[0]
            $last=$picker.SelectedIndex
            $picker.SelectedIndex=1
            foreach($key in 'scale','ox','oy'){
                $actual=$canvas.GetType().GetField($key,$flags).GetValue($canvas)
                if([Math]::Abs($actual-$test.other[$key]) -gt 0.01){throw "다른 효과 재실행 복원 실패 $key"}
            }
            $picker.SelectedIndex=$last
            $test.independent=$true
            if($canvas.Graph.Units[-1].Kind -ne 'Add'){throw '재실행 후 미완성 노드 복원'}
            $picker.SelectedIndex=0
            if($canvas.Graph.Units[-1].Kind -ne 'Subtract'){throw '새 효과 임시본 복원'}
            $picker.SelectedIndex=1
            if($canvas.Graph.Units[-1].Kind -ne 'Multiply'){throw '다른 효과 임시본 복원'}
            $picker.SelectedIndex=$last
            $test.drafts=$true
            if((Get-FileHash "$ld/main.lua").Hash -ne $test.sourceHash){throw '화면 복원 중 효과 파일 변경'}
            $right=$form.Controls.Find("nodeSide",$true)[0]
            $props=$form.Controls.Find("nodeInspector",$true)[0]
            if($right.Width -ne $test.width -or $props.Height -ne $test.height){throw "재실행 크기 복원 실패 $($right.Width) $($props.Height)"}
            foreach($name in 'sideWidth','inspectorHeight'){
                $divider=$form.Controls.Find($name,$true)[0]
                $argsMouse=[Windows.Forms.MouseEventArgs]::new('Left',2,3,3,0)
                $divider.GetType().GetMethod('OnMouseDoubleClick',$flags).Invoke($divider,@($argsMouse))
            }
            if($right.Width -ne $test.defaults[0] -or $props.Height -ne $test.defaults[1] -or ((Get-Content $layoutPath) -join ',') -ne '300,296'){throw '구분선 기본 크기 저장'}
            $test.restored=$true
            return
        }
        if(!$graph){
            $base=$asm.GetType("Wind.WindWindow")
            foreach($repeat in 1..3){
                $base.GetMethod('ShowCommands',$flags).Invoke($form,@(0))
                $view=$base.GetField('commandMenu',$flags).GetValue($form)
                if(!$view.Visible){throw '보기 열기'}
                $view.Items[$view.Items.Count-1].PerformClick()
                $view.Close()
                [Windows.Forms.Application]::DoEvents()
                if($view.IsDisposed){throw '보기 해제'}
            }
            $combo=$form.Controls.Find("effect0",$true)[0]
            if($combo.AutoCompleteSource -ne "ListItems" -or $combo.Items.Count -lt 3){throw "효과 칸 오류"}
            $list=$form.Controls[1].Controls|Where-Object {$_ -is [System.Windows.Forms.ListBox]}
            Test-Resize $form $combo
            $list.SelectedIndex=70
            if($form.Controls.Find("effectDescription0",$true)[0].Text -notmatch '방어력 100'){throw '효과 설명 표시'}
            $list.SelectedIndex=$list.FindString("1001")
            if($form.Controls.Find("effectDescription0",$true)[0].Text -notmatch '보병.*50'){throw '확장 기재 설명'}
            $list.SelectedIndex=$list.FindString("1300")
            $test.count=$list.Items.Count
            if($form.Controls.Find("traitName",$true)[0].Text -ne "풍운시험"){throw "1300번 읽기"}
            $voice=$form.Controls.Find("traitVoice",$true)[0]
            if($voice.SelectedIndex -ne 1){throw '확장 음성 읽기'}
            $list.SelectedIndex=122
            $voice.SelectedIndex=5
            $table=$voice.Parent
            $table.GetControlFromPosition(2,16).PerformClick()
            if($copy.VoiceOf(123) -ne 13 -or (Get-FileHash "$w/S8RPK_traits_default.json").Hash -ne $defaultHash){throw '음성만 저장'}
        }
        if($graph){
            $canvas=$form.Controls[0].Controls[0]
            $canvasType=$canvas.GetType()
            $troopNames=$canvas.Options[$unitType::IsTroop]
            if($troopNames[17] -ne "근위병" -or $troopNames[27] -ne "추가병종"){throw "병종 목록"}
            $bar=$form.Controls[2]
            Test-Resize $form $bar.Controls[1]
            $bar.Controls[0].SelectedIndex=1
            $bar.Controls[1].PerformClick()
            if($canvas.Graph.Units.Count -ne 2 -or $canvas.Graph.Wires.Count -ne 1){throw '새로 작성'}
            $evt=$canvas.Graph.Units[0]
            $fork=$canvas.Graph.Units[1]
            $zoom=$canvasType.GetField("scale",$flags).GetValue($canvas)
            $ox=$canvasType.GetField("ox",$flags).GetValue($canvas)
            $oy=$canvasType.GetField("oy",$flags).GetValue($canvas)
            $down=$canvasType.GetMethod("OnMouseDown",$flags)
            $up=$canvasType.GetMethod("OnMouseUp",$flags)
            $detach=[Windows.Forms.MouseEventArgs]::new('Right',1,($ox+172*$zoom),($oy+66*$zoom),0)
            $down.Invoke($canvas,@($detach))
            if($canvas.Graph.Wires.Count -ne 0){throw '연결 해제'}
            $press=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+172*$zoom),($oy+66*$zoom),0)
            $release=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+($fork.X-10)*$zoom),($oy+66*$zoom),0)
            $down.Invoke($canvas,@($press))
            $up.Invoke($canvas,@($release))
            if($canvas.Graph.Wires.Count -ne 1){throw '연결 복원'}
            $canvas.History($false)
            if($canvas.Graph.Wires.Count -ne 0){throw '실행 취소'}
            $canvas.History($true)
            if($canvas.Graph.Wires.Count -ne 1){throw '다시 실행'}
            $open=[Windows.Forms.MouseEventArgs]::new('Right',1,90,50,0)
            $down.Invoke($canvas,@($open))
            $menu=$canvas.NodePicker
            if(!$menu.Visible){throw '배경 우클릭'}
            $panel=$menu.Items[0].Control
            $groups=$panel.Controls.Find('groups',$true)[0]
            $query=$panel.Controls.Find('query',$true)[0]
            $results=$panel.Controls.Find('results',$true)[0]
            if(!$groups.Items.Contains('조회') -or $groups.Items.Contains('플레이어')){throw '분류 수'}
            $query.Text='플레이어 무력'
            if($results.Items.Count -ne 1 -or $results.Items[0] -ne $unitType::PlayerInfo){throw '플레이어 검색'}
            $query.Text='도시 조회 치안'
            if($results.Items.Count -ne 1 -or $results.Items[0] -ne $unitType::LookupCity){throw '도시 조회 검색'}
            $groups.SelectedItem='계산'
            if($results.Items.Count -ne 0){throw '분류 필터'}
            $query.Clear()
            $panel.PerformLayout()
            $panel.Refresh()
            $shot=[Drawing.Bitmap]::new($panel.Width,$panel.Height)
            $panel.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/menu.png");$shot.Dispose()
            $query.Text='더하기'
            if($results.Items.Count -ne 1){throw '분류 안 검색'}
            $menu.AcceptSelection()
            $inserted=$canvas.Graph.Units[-1]
            if($inserted.Kind -ne 'Add' -or $inserted.X -ne [Math]::Round((90-$ox)/$zoom) -or
                $inserted.Y -ne [Math]::Round((50-$oy)/$zoom)){throw '노드 위치'}
            $canvas.History($false)
            $canvas.Insert($unitType::PlayerInfo,[Drawing.Point]::new(-230,0),$true)
            $canvas.Fit()
            $zoom=$canvasType.GetField("scale",$flags).GetValue($canvas)
            $ox=$canvasType.GetField("ox",$flags).GetValue($canvas)
            $oy=$canvasType.GetField("oy",$flags).GetValue($canvas)
            foreach($row in 2,3,0,0){
                $click=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox-212*$zoom),($oy+(94+28*$row)*$zoom),0)
                $down.Invoke($canvas,@($click));$up.Invoke($canvas,@($click))
            }
            if($canvas.Graph.Units[-1].Mask -ne 12){throw '화면 체크'}
            $shot=[Drawing.Bitmap]::new($canvas.Width,$canvas.Height)
            $canvas.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/queries.png");$shot.Dispose()
            foreach($stepBack in 1..5){$canvas.History($false)}
            $original=$canvas.Graph
            $canvas.LoadGraph($changes.Copy())
            $canvas.Fit()
            $zoom=$canvasType.GetField("scale",$flags).GetValue($canvas)
            $ox=$canvasType.GetField("ox",$flags).GetValue($canvas)
            $oy=$canvasType.GetField("oy",$flags).GetValue($canvas)
            $click=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+550*$zoom),($oy+94*$zoom),0)
            $down.Invoke($canvas,@($click));$up.Invoke($canvas,@($click))
            $shot=[Drawing.Bitmap]::new($canvas.Width,$canvas.Height)
            $canvas.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/changes.png");$shot.Dispose()
            $canvas.LoadGraph($ft::From($null))
            $canvas.Insert($unitType::DistrictSentiment,[Drawing.Point]::new(0,180),$true)
            $props=$form.Controls.Find("nodeInspector",$true)[0]
            $rows=@($props.Controls|Where-Object {$_ -is [Windows.Forms.FlowLayoutPanel]})
            $cityBox=$rows[0].Controls[1]
            $facilityBox=$rows[1].Controls[1]
            if($cityBox.AccessibleName -ne '도시' -or $facilityBox.AccessibleName -ne '시설' -or $cityBox.FindString('이릉') -lt 0){throw '시설 민심 선택 목록'}
            $cityBox.SelectedIndex=$cityBox.FindString('허창')
            $facilityBox.SelectedIndex=$facilityBox.FindString('시장')
            $district=$canvas.Graph.Units[-1]
            if($district.A -ne 15 -or $district.B -ne 4){throw '시설 민심 번호'}
            $canvas.Fit()
            $zoom=$canvasType.GetField("scale",$flags).GetValue($canvas)
            $ox=$canvasType.GetField("ox",$flags).GetValue($canvas)
            $oy=$canvasType.GetField("oy",$flags).GetValue($canvas)
            foreach($pair in @(@(246,'허창'),@(274,'시장'))){
                $click=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+85*$zoom),($oy+$pair[0]*$zoom),0)
                $down.Invoke($canvas,@($click));$up.Invoke($canvas,@($click))
                $choices=$canvasType.GetField('optionsMenu',$flags).GetValue($canvas)
                $entry=$choices.Items|Where-Object {$_.Text.StartsWith($pair[1])}|Select-Object -First 1
                if(!$entry){throw '노드 안 선택 목록'}
                $entry.PerformClick()
                $choices.Close()
            }
            $press=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+222*$zoom),($oy+246*$zoom),0)
            $release=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+350*$zoom),($oy+94*$zoom),0)
            $down.Invoke($canvas,@($press));$up.Invoke($canvas,@($release))
            if($canvas.Graph.Wires.Count -ne 2){throw '시설 민심 연결'}
            $canvas.Fit()
            $vm.DoString("game.district_sentiment=function(city,district) return city*100+district end")|Out-Null
            $vm.DoString($canvas.Graph.Compile($k,'시설','조회'))|Out-Null
            if($vm.DoString("return test.battle_stat({},0,{kind='attack'})").Number -ne 1504){throw '도시 시설 인수 순서'}
            $shot=[Drawing.Bitmap]::new($form.Width,$form.Height)
            $form.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/district.png");$shot.Dispose()
            $canvas.LoadGraph($ft::From($null))
            $canvas.Insert($unitType::InspectionCost,[Drawing.Point]::new(0,180),$true)
            $rows=@($props.Controls|Where-Object {$_ -is [Windows.Forms.FlowLayoutPanel]})
            $officerInput=$rows[0].Controls[1]
            $siteInput=$rows[1].Controls[1]
            if($officerInput -isnot [Windows.Forms.NumericUpDown] -or $siteInput.AccessibleName -ne '견문 장소' -or $siteInput.Items.Count -ne 5){throw '견문 입력 형식'}
            $officerInput.Value=100
            $vm.DoString("game.inspection_cost=function(officer,action) return officer*100+action end")|Out-Null
            $canvas.Graph.Connect($wire.GetConstructors()[0].Invoke(@($canvas.Graph.Units[-1].Id,0,2,1)))
            foreach($pair in @(@('농촌',2),@('성문',22),@('둔영',32),@('공방',42),@('시장',12))){
                $siteInput.SelectedIndex=$siteInput.FindString($pair[0])
                $vm.DoString($canvas.Graph.Compile($k,'견문','조회'))|Out-Null
                if($vm.DoString("return test.battle_stat({},0,{kind='attack'})").Number -ne (10000+$pair[1])){throw "견문 장소 $($pair[0])"}
            }
            $canvas.Fit()
            $shot=[Drawing.Bitmap]::new($form.Width,$form.Height)
            $form.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/inspection.png");$shot.Dispose()
            $canvas.LoadGraph($ft::From($null))
            $canvas.Insert($unitType::OtherOfficer,[Drawing.Point]::new(0,180),$true)
            $opponent=$canvas.Graph.Units[-1]
            if($opponent.A -ne 1){throw '상대 무장 기본 대장'}
            $opponent.Mask=4
            $canvas.Graph.Connect($wire.GetConstructors()[0].Invoke(@($opponent.Id,2,2,1)))
            $position=($props.Controls|Where-Object {$_ -is [Windows.Forms.FlowLayoutPanel]}|Select-Object -First 1).Controls[1]
            if($position.Items.Count -ne 3){throw '상대 무장 순번 목록'}
            $readStrength="return test.battle_stat({},0,{kind='attack',opponent={officers={{strength=88},{strength=62},{strength=71}}}})"
            foreach($case in @(@('부장1',62),@('대장',88),@('부장2',71))){
                $position.SelectedIndex=$position.FindString($case[0])
                $vm.DoString($canvas.Graph.Compile($k,'상대 무장','조회'))|Out-Null
                if($vm.DoString($readStrength).Number -ne $case[1]){throw "상대 무장 $($case[0])"}
            }
            if($vm.DoString("return test.battle_stat({},0,{kind='attack',opponent={officers={}}})").Number -ne 0){throw '빈 부장 자리'}
            $canvas.Fit()
            $zoom=$canvasType.GetField("scale",$flags).GetValue($canvas)
            $ox=$canvasType.GetField("ox",$flags).GetValue($canvas)
            $oy=$canvasType.GetField("oy",$flags).GetValue($canvas)
            $click=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+105*$zoom),($oy+246*$zoom),0)
            $down.Invoke($canvas,@($click));$up.Invoke($canvas,@($click))
            $choices=$canvasType.GetField('optionsMenu',$flags).GetValue($canvas)
            $choices.Items[1].PerformClick();$choices.Close()
            if($canvas.Graph.Get($opponent.Id).A -ne 2){throw '노드에서 부장1 선택'}
            $shot=[Drawing.Bitmap]::new($form.Width,$form.Height)
            $form.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/opponent.png");$shot.Dispose()
            $positionSource=$canvas.Graph.Add($unitType::Number,0,0,3,0)
            $canvas.Graph.Connect($wire.GetConstructors()[0].Invoke(@($positionSource,0,$opponent.Id,0)))
            $vm.DoString($canvas.Graph.Compile($k,'순번','연결'))|Out-Null
            if($vm.DoString($readStrength).Number -ne 71){throw '상대 무장 순번 연결 우선'}
            $canvas.LoadGraph($dialogue.Copy())
            $zoom=$canvasType.GetField("scale",$flags).GetValue($canvas)
            $ox=$canvasType.GetField("ox",$flags).GetValue($canvas)
            $oy=$canvasType.GetField("oy",$flags).GetValue($canvas)
            $click=[Windows.Forms.MouseEventArgs]::new('Left',1,($ox+60*$zoom),($oy+226*$zoom),0)
            $down.Invoke($canvas,@($click));$up.Invoke($canvas,@($click))
            $canvas.Controls[0].Text='전군, 전진하라!'
            $canvas.Focus()
            if($canvas.Graph.Get($literal).Line -cne '전군, 전진하라!'){throw '문자열 입력'}
            $shot=[Drawing.Bitmap]::new($canvas.Width,$canvas.Height)
            $canvas.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/dialogue.png");$shot.Dispose()
            $right=$form.Controls.Find("nodeSide",$true)[0]
            $props=$form.Controls.Find("nodeInspector",$true)[0]
            $widthBar=$form.Controls.Find("sideWidth",$true)[0]
            $heightBar=$form.Controls.Find("inspectorHeight",$true)[0]
            $field=$props.Controls|Where-Object {$_ -is [Windows.Forms.TextBox]}|Select-Object -First 1
            $beforeWidth=$right.Width
            $beforeHeight=$props.Height
            $beforeField=$field.Width
            foreach($divider in $widthBar,$heightBar){
                $dx=if($divider -eq $widthBar){-100}else{0}
                $dy=if($divider -eq $heightBar){65}else{0}
                foreach($eventName in 'OnMouseDown','OnMouseMove','OnMouseUp'){
                    $argsMouse=if($eventName -eq 'OnMouseDown'){[Windows.Forms.MouseEventArgs]::new('Left',1,3,3,0)}else{[Windows.Forms.MouseEventArgs]::new('Left',1,(3+$dx),(3+$dy),0)}
                    $divider.GetType().GetMethod($eventName,$flags).Invoke($divider,@($argsMouse))
                }
            }
            if($right.Width -le $beforeWidth -or $props.Height -le $beforeHeight -or $field.Width -le $beforeField -or $props.HorizontalScroll.Visible){throw "오른쪽 크기 조절 $($right.Width) $($props.Height) $($field.Width)"}
            $shot=[Drawing.Bitmap]::new($right.Width,$right.Height)
            $right.DrawToBitmap($shot,[Drawing.Rectangle]::new(0,0,$shot.Width,$shot.Height))
            $shot.Save("$ui/sidebar.png");$shot.Dispose()
            $bar.Controls[6].PerformClick();$bar.Controls[6].PerformClick()
            if(!$right.Visible -or $right.Width -le $beforeWidth){throw '너비 복원'}
            $test.width=$right.Width
            $test.height=$props.Height
            $test.defaults=@($beforeWidth,$beforeHeight)
            if(!(Test-Path $layoutPath)){throw '구분선 저장 파일 없음'}
            $canvas.LoadGraph($original)
        }
        $bmp=[System.Drawing.Bitmap]::new($form.Width,$form.Height)
        $form.DrawToBitmap($bmp,[Drawing.Rectangle]::new(0,0,$bmp.Width,$bmp.Height))
        $bmp.Save("$ui/$graph.png");$bmp.Dispose()
        if($graph){
            $bar=$form.Controls[2]
            $saveTimer=[Windows.Forms.Timer]::new()
            $saveTimer.Interval=280
            $saveTimer.Add_Tick({
                $saveTimer.Stop()
                $dlg=[Windows.Forms.Application]::OpenForms|Where-Object Text -eq '효과 저장'|Select-Object -Last 1
                try{
                    $title=$dlg.Controls.Find('effectName',$true)[0]
                    $details=$dlg.Controls.Find('effectDescription',$true)[0]
                    $title.Text='  '
                    $details.Text=" `r`n "
                    $red=$title.Parent.BackColor
                    if($dlg.AcceptButton.Enabled -or $red.R -le $red.G -or $details.Parent.BackColor -ne $red){throw '필수 항목 경고'}
                    $title.Text='메뉴 검사'
                    if($dlg.AcceptButton.Enabled -or $title.Parent.BackColor -eq $red -or $details.Parent.BackColor -ne $red){throw '설명 누락'}
                    $details.Text='설명 "확인" {value}'
                    if(!$dlg.AcceptButton.Enabled -or $details.Parent.BackColor -eq $red){throw '설명 경고 해제'}
                    $title.Clear()
                    if($dlg.AcceptButton.Enabled -or $title.Parent.BackColor -ne $red){throw '이름 삭제'}
                    $title.Text='메뉴 검사'
                    $dlg.AcceptButton.PerformClick()
                }catch{$test.err=$_.Exception.ToString()}finally{if($dlg.Visible){$dlg.Close()}}
            })
            $saveTimer.Start()
            $bar.Controls[2].PerformClick()
            $saveTimer.Dispose()
            $saved=$gt::Read([IO.File]::ReadAllText("$ld/main.lua"))|Select-Object -Last 1
            $vm.DoString($saved.Code())|Out-Null
            if($vm.DoString('return test.description').String -cne '설명 "확인" {value}'){throw '설명 저장'}
            if(!(Select-String -Path "$ld/main.lua" -SimpleMatch '메뉴 검사')){throw "시험 그래프 저장"}
            $test.effect=$saved.Id
            $test.sourceHash=(Get-FileHash "$ld/main.lua").Hash
            $canvas.Zoom(0.73,[Drawing.Point]::new(125,161))
            $pan=[Windows.Forms.MouseEventArgs]::new('Middle',1,100,100,0)
            $down.Invoke($canvas,@($pan))
            $pan=[Windows.Forms.MouseEventArgs]::new('Middle',1,169,71,0)
            $canvasType.GetMethod("OnMouseMove",$flags).Invoke($canvas,@($pan))
            $up.Invoke($canvas,@($pan))
            $canvas.Selected=2
            foreach($key in 'scale','ox','oy'){$test[$key]=$canvasType.GetField($key,$flags).GetValue($canvas)}
            $picker=$bar.Controls[0]
            $last=$picker.SelectedIndex
            if($last -le 1){throw '시험 효과 수 부족'}
            $picker.SelectedIndex=1
            $canvas.Zoom(0.42,[Drawing.Point]::new(230,85))
            $test.other=@{}
            foreach($key in 'scale','ox','oy'){$test.other[$key]=$canvasType.GetField($key,$flags).GetValue($canvas)}
            $bar.Controls[1].PerformClick()
            $picker.SelectedIndex=$last
            foreach($key in 'scale','ox','oy'){
                $actual=$canvasType.GetField($key,$flags).GetValue($canvas)
                if([Math]::Abs($actual-$test[$key]) -gt 0.01){throw "효과 전환 복원 실패 $key"}
            }
            $picker.SelectedIndex=1
            foreach($key in 'scale','ox','oy'){
                $actual=$canvasType.GetField($key,$flags).GetValue($canvas)
                if([Math]::Abs($actual-$test.other[$key]) -gt 0.01){throw "새로 작성 후 복원 실패 $key"}
            }
            $canvas.Insert($unitType::Multiply,[Drawing.Point]::new(40,155),$true)
            $picker.SelectedIndex=0
            $canvas.Insert($unitType::Subtract,[Drawing.Point]::new(50,155),$true)
            $picker.SelectedIndex=$last
            $canvas.Insert($unitType::Add,[Drawing.Point]::new(100,155),$true)
            $picker.SelectedIndex=1
            if($canvas.Graph.Units[-1].Kind -ne 'Multiply'){throw '다른 효과 작업 복원'}
            foreach($key in 'scale','ox','oy'){$test.other[$key]=$canvasType.GetField($key,$flags).GetValue($canvas)}
            $picker.SelectedIndex=$last
            if($canvas.Graph.Units[-1].Kind -ne 'Add'){throw '미완성 작업 복원'}
            $canvas.History($false)
            if($canvas.Graph.Units.Count -ne 2){throw '효과별 실행 취소'}
            $canvas.History($true)
            if($canvas.Graph.Units[-1].Kind -ne 'Add'){throw '효과별 다시 실행'}
            $canvas.Selected=2
            foreach($key in 'scale','ox','oy'){$test[$key]=$canvasType.GetField($key,$flags).GetValue($canvas)}
        }
        $test.done++
    }catch{$test.err=$_.Exception.ToString()}
    finally{if($form){if($test.err){$form.Dispose()}else{$form.Close()}}}
})
foreach($graph in $false,$true){
    $timer.Start()
    if($graph){
        $text=[Activator]::CreateInstance($asm.GetType("Wind.ModText"),@("$ld/main.lua"))
        $editor.GetType().GetMethod("EditGraph",$flags).Invoke($editor,@($text))
    }else{
        $editor.GetType().GetMethod("EditTraits",$flags).Invoke($editor,@($copy))
    }
    if($test.err){throw $test.err}
}
$editor.Close()
$editor=[Activator]::CreateInstance($asm.GetType("Wind.Editor"),@($w))
$editor.GetType().GetField("graphLayoutPath",$flags).SetValue($editor,$layoutPath)
$editor.GetType().GetField("traitGame",$flags).SetValue($editor,$w)
$editor.Show()
$timer.Start()
$editor.GetType().GetMethod("EditGraph",$flags).Invoke($editor,@($text))
if($test.err){throw $test.err}
if(!$test.restored -or !$test.drafts){throw '패널 복원 검사 누락'}
$timer.Dispose();$editor.Close();$test
$mod="$g/scripts/mods/s8.pungun"
if(Test-Path "$mod/assets/data/technique-balance.json"){
    $sb=$asm.GetType('Wind.SoldierBook').GetConstructors($flags)[0].Invoke(@($mod,$null))
    $soldier=$asm.GetType('Wind.Editor+SoldierWindow').GetConstructors($flags)[0].Invoke(@($sb))
    try{
        $soldier.Show()
        [Windows.Forms.Application]::DoEvents()
        Test-Resize $soldier ($soldier.GetType().GetField('add',$flags).GetValue($soldier))
        $bmp=[Drawing.Bitmap]::new($soldier.Width,$soldier.Height)
        $soldier.DrawToBitmap($bmp,[Drawing.Rectangle]::new(0,0,$bmp.Width,$bmp.Height))
        $bmp.Save("$ui/soldier.png");$bmp.Dispose()
    }finally{$soldier.Dispose()}
}
if($test.done -ne 2 -or $test.count -ne 502){throw "편집 창 검사"}
$w
