namespace Wind;

sealed partial record FlowGraph
{
    enum Result { Delta, Final, Allow, Block, Burn, Uses, Area, Fire, Line }

    sealed record Moment(string Name,string Kind,string Handler="battle_stat",Result Mode=Result.Delta)
    {
        public bool Turn=>Handler is "turn_start" or "unit_action_end" or "turn_end";
        public bool Battle=>Handler=="battle_stat"||Handler.StartsWith("tactic_");

        public string Help=>Mode switch{
            Result.Final=>"기본 수치에 보정을 더한 최종 금액이나 수량을 반환합니다.",
            Result.Allow=>"0이면 변경 없음, 그 외에는 참을 반환합니다. 논리 반환도 가능합니다.",
            Result.Block=>"0이면 변경 없음, 그 외에는 거짓을 반환해 전법을 막습니다.",
            Result.Burn=>"숫자는 피해 보정입니다. 논리 반환에 거짓을 연결하면 피해를 막습니다.",
            Result.Uses=>"숫자는 사용 횟수 상한입니다. 시작 횟수를 고정하려면 시작 횟수 지정 노드를 사용하세요.",
            Result.Area=>"1은 관통, 2는 대상 주변, 3은 부가 효과 주변입니다. 0이면 변경하지 않습니다.",
            Result.Fire=>"0이면 변경 없음, 그 외에는 불을 붙입니다.",
            Result.Line=>"실행 노드로 값을 변경하세요. 반환 노드에 대사를 쓰면 발동을 표시합니다.",
            _=>"기본 수치에 더할 보정값을 반환합니다. 음수면 감소합니다."
        };
    }

    // 저장된 그래프의 시점 번호는 배열 순서다. 기존 항목 뒤에만 추가한다.
    static readonly Moment[] Moments=[
        new("공격력","attack"),new("방어력","defense"),new("선제","initiative"),
        new("매일 부상병 회복","daily_recovery"),new("이동력","move"),
        new("화재 피해","burn_damage",Mode:Result.Burn),new("화재 전의 피해","burn_morale",Mode:Result.Burn),
        new("월 변경","","month_changed",Result.Line),
        new("수입 · 금","gold","city_income",Result.Final),new("수입 · 군량","grain","city_income",Result.Final),
        new("수입 · 병력","troops","city_income",Result.Final),new("지출 · 봉록","salary","city_income",Result.Final),
        new("지출 · 군량","grain_upkeep","city_income",Result.Final),
        new("계략 · 파괴","sabotage","scheme"),new("계략 · 선동","incite","scheme"),
        new("견문 행동력","","inspection_cost"),
        new("턴 시작","","turn_start",Result.Line),new("부대 행동 종료","","unit_action_end",Result.Line),
        new("턴 종료","","turn_end",Result.Line),
        new("전법 피격","","tactic_receive",Result.Block),new("전법 사용 횟수","","tactic_uses",Result.Uses),
        new("전법 환경 조건","","tactic_environment",Result.Allow),new("전법 범위","","tactic_area",Result.Area),
        new("전법 명중","tactic_hit",Mode:Result.Fire),new("전법 사거리","tactic_range"),
        new("전법 면역","tactic_immunity",Mode:Result.Allow),new("전법 장비","tactic_equipment",Mode:Result.Allow),
        new("전법 부여","tactic_grant"),new("복병 탐지","ambush_detection",Mode:Result.Allow),
        new("이동 비용","move_cost"),new("근처 공격력","nearby_attack"),new("근처 방어력","nearby_defense"),
        new("함정 미리보기","trap_preview",Mode:Result.Allow),new("함정 탐지","trap_detection",Mode:Result.Allow),
        new("함정 전의","trap_morale"),new("공성 위력","tactic_siege_unit_power"),
        new("전법 배치","tactic_deployment",Mode:Result.Allow),new("연속 공격","repeat_attack",Mode:Result.Allow),
        new("상태 확률","status_chance"),new("자신 대상","tactic_self_target",Mode:Result.Allow),
        new("전법 소화","tactic_extinguish",Mode:Result.Allow),
        new("일반 공격 거리","normal_attack_range",Mode:Result.Allow),
        new("상태 피격","status_receive",Mode:Result.Allow)
    ];
    public static readonly string[] Events=Moments.Select(m=>m.Name).ToArray();
    Moment Current=>Moments[Units.Single(n=>n.Kind==UnitKind.Event).A];
    public string ReturnHelp=>Current.Help;
    public bool LineOnly=>Current.Mode==Result.Line;
    public bool Speech=>Current.Mode is Result.Line or Result.Allow or Result.Block or Result.Burn||
        Current.Battle&&Current.Mode==Result.Delta;

    static readonly Dictionary<UnitKind,(string Help,Func<Moment,bool> Available)> Fields=[];

    static FlowGraph(){
        // 각 묶음의 시작 번호를 고정해 다른 묶음을 확장해도 저장 번호가 바뀌지 않는다.
        void Field(int id,string group,string name,string expr,Func<Moment,bool> available,
                   string output="n",string input="",string? help=null){
            var key=(UnitKind)id;
            Library.Add(key,new(group,name,input,output,expr));
            Fields.Add(key,(help??$"{group}의 {name} 항목을 읽습니다.",available));
        }

        static bool City(Moment m)=>m.Handler is "month_changed" or "city_income" or "scheme";
        static bool Month(Moment m)=>m.Handler=="month_changed";
        static bool Battle(Moment m)=>m.Battle;
        static bool Turn(Moment m)=>m.Turn;
        Field(100,"기재","기재 번호","e.id",m=>m.Handler!="inspection_cost");
        Field(101,"내정","연도","e.year",Month);
        Field(102,"내정","월","e.month",Month);
        Field(103,"내정","신분 번호","e.role",m=>Month(m)||m.Handler=="city_income");
        Field(104,"내정","태수 여부","e.governor",m=>Month(m)||m.Handler=="city_income","b");
        Field(105,"내정","실제 결산","e.settling == true",m=>m.Handler=="city_income","b");
        Field(106,"내정","견문 번호","e.action",m=>m.Handler=="inspection_cost");
        Field(107,"내정","시설 민심","game.district_sentiment({0}, {1})",_=>true,"n","nn",
            "도시와 시설을 선택하면 해당 시설의 민심을 읽습니다. 번호를 연결해 대상을 바꿀 수도 있습니다.");
        Field(108,"내정","견문 비용","game.inspection_cost({0}, {1})",m=>m.Handler!="inspection_cost","n","nn",
            "무장 번호를 입력하고 견문 장소를 선택하면 필요한 행동력을 읽습니다.");
        Field(109,"도시","도시 번호","e.city.id",City);
        Field(110,"플레이어","주인공 번호","game.player.id",_=>true);
        string[] officers=
            ["leadership","strength","intelligence","politics","charm","gold","action_points","civil_fame",
                "martial_fame","infamy"];
        string[] names=["통솔","무력","지력","정치","매력","소지금","행동력","문명","무명","악명"];

        for(int i=0;i<officers.Length;i++){
            string key=officers[i],name=names[i];
            Field(120+i,"무장",name,"officer."+key,m=>!m.Turn);
            Field(140+i,"플레이어",name,"game.player."+key,_=>true);
            Field(160+i,"무장 조회",name,"game.officer({0})."+key,_=>true,"n","n",
                "입력한 무장 번호로 "+name+" 수치를 읽습니다.");
            Field(180+i,"상대 무장",name,"side and side.officers[{0}] and side.officers[{0}]."+key+" or 0",Battle,"n",
                "n","상대 또는 시전 부대의 무장 순번입니다. 1은 대장이고 없으면 0입니다.");
            Field(200+i,"월 변경",name+" 지정","officer."+key,Month,"f","fn",
                "보유 무장의 "+name+" 수치를 입력값으로 바꿉니다.");
        }

        string[] cities=
            ["gold","grain","troops","development","commerce","defense","technology","revolt","public_order","harvest",
                "development_limit","commerce_limit","defense_limit","troop_limit","technology_limit",
                "public_order_limit"];
        string[] labels=
            ["금","군량","병력","개간","상업","방어","기술","반란","치안","수확","개간 상한","상업 상한","방어 상한",
                "병력 상한","기술 상한","치안 상한"];

        for(int i=0;i<cities.Length;i++){
            string key=cities[i],name=labels[i];
            Field(220+i,"도시",name,"e.city."+key,City);
            Field(240+i,"도시 조회",name,"game.city({0})."+key,_=>true,"n","n",
                "입력한 도시 번호로 "+name+" 수치를 읽습니다.");
            if(i<14)Field(260+i,"월 변경","도시 "+name+" 지정","e.city."+key,Month,"f","fn",
                "소속 도시의 "+name+" 수치를 입력값으로 바꿉니다.");
        }

        Field(280,"전투","이동 단가","e.step_cost",Battle);
        Field(281,"전투","목적지 지형","e.destination_terrain",m=>m.Kind=="move_cost");
        Field(282,"전투","전법 번호","e.tactic",Battle);
        Field(283,"전투","전법 종류","e.tactic_kind",Battle);
        Field(284,"전투","풍력","e.wind",Battle);
        Field(285,"전투","풍향","e.wind_direction",Battle);
        Field(286,"전투","실행 중","e.executing == true",Battle,"b");
        Field(287,"전투","부가 효과","e.secondary",m=>m.Handler=="tactic_area","b");
        Field(288,"전투","상태 번호","e.status",m=>m.Kind is "status_receive" or "status_chance");
        Field(289,"전투","복병 여부","e.ambush",m=>m.Kind=="status_chance","b");
        Field(290,"전투","조건 번호","e.condition",m=>m.Handler=="tactic_environment"||m.Kind=="tactic_deployment");
        Field(291,"전투","함정 유발","e.source == 'trap'",m=>m.Kind=="status_receive","b");
        Field(292,"전투","자체 유발","e.source == 'self_triggered'",m=>m.Kind=="status_receive","b");
        Field(293,"전투","사건 유발","e.source == 'battle_event'",m=>m.Kind=="status_receive","b");
        Field(294,"전투","직접 유발","e.source == 'direct'",m=>m.Kind=="status_receive","b");
        Field(300,"상대","상대 있음","side ~= nil",Battle,"b");
        Field(301,"상대","전의","side and side.morale or 0",Battle);
        Field(302,"상대","병력","side and side.soldiers or 0",Battle);
        Field(303,"상대","최대 병력","side and side.capacity or 0",Battle);
        Field(304,"상대","지형","side and side.terrain or 0",Battle);
        Field(305,"상대","병종","side and side.troop or 0",Battle);
        Field(306,"상대","수비 측","side and side.defending or false",Battle,"b");
        Field(307,"상대","무장 수","side and #side.officers or 0",Battle);
        Field(308,"상대","무장 번호","side and side.officers[{0}] and side.officers[{0}].id or 0",Battle,"n","n",
            "상대 무장 순번을 넣습니다. 1은 대장입니다.");
        Field(310,"부대","부대 번호","unit.id",Turn);
        Field(311,"부대","가로 좌표","unit.x",Turn);
        Field(312,"부대","세로 좌표","unit.y",Turn);
        Field(313,"부대","격파 수","unit.destroyed",Turn);
        Field(314,"부대","부상병","unit.wounded",Turn);
        Field(315,"부대","치료","unit:heal({0})",Turn,"f","fn","현재 부대의 부상병을 입력한 수만큼 치료합니다.");
        Field(316,"부대","병력 회복","unit:restore_soldiers({0})",Turn,"f","fn","현재 부대의 병력을 회복합니다.");
        Field(317,"부대","전의 가산","unit:add_morale({0})",Turn,"f","fn","현재 부대의 전의를 입력값만큼 변경합니다.");
        Field(320,"전장","부대 수","#units",Turn);
        string[] keys=["id","soldiers","capacity","morale","x","y","distance","defending","ally","self"];
        string[] titles=
            ["부대 번호","병력","최대 병력","전의","가로 좌표","세로 좌표","거리","수비 측","아군 여부","자신 여부"];
        for(int i=0;i<keys.Length;i++)
            Field(321+i,"전장",titles[i],"units[{0}] and units[{0}]."+keys[i]+(i<7?" or 0":" or false"),Turn,
                i<7?"n":"b","n",
                "부대 순번을 입력하세요. 반복 순번을 연결하면 각 부대의 "+titles[i]+" 항목을 읽습니다.");
        RegisterQueries();
    }
}
