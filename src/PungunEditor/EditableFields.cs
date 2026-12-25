namespace Wind;

// Only exact schema paths may create editable rows. Array positions and names are
// for display only. A familiar key in an unrelated script grants no permission.
sealed partial class Workspace
{
    readonly record struct Bounds(decimal Min,decimal Max,int Digits=0)
    {
        public string Hint=>$"{Min} ~ {Max}"+(Digits==0?"":" (소수 2자리)");

        public void Check(string text){
            bool valid=decimal.TryParse(text,NumberStyles.AllowLeadingSign|NumberStyles.AllowDecimalPoint,
                CultureInfo.InvariantCulture,out var n) && n>=Min && n<=Max;
            if(Digits==0)valid &= int.TryParse(text,NumberStyles.AllowLeadingSign,CultureInfo.InvariantCulture,out _);
            else valid &= decimal.Round(n,Digits)==n;
            Require(valid,Hint+" 범위로 입력하세요.");
        }
    }

    static Bounds? CsvLimit(string file,string column)=> (file,column) switch{
        ("title-conditions.csv","명성점수")=>new(0,10000),
        ("title-conditions.csv","무명" or "문명" or "악명")=>new(0,10000),
        ("title-conditions.csv","소지금")=>new(0,99999),
        ("title-conditions.csv","특기합계" or "보주" or "단기접전승리")=>new(0,100),
        ("title-conditions.csv","특정특기레벨")=>new(1,3),
        ("title-jewel-effects.csv" or "title-tactic-effects.csv","비율")=>new(0,1000),
        _=>null
    };

    static Bounds? EffectLimit(string? kind,string field)=>(kind,field) switch{
        ("publicOrder","amount")=>new(1,20),
        ("schemeStock","amount")=>new(1,3),
        ("orderRecovery","percent" or "amount") or ("privateShare","amount")=>new(1,100),
        ("privateIncomeShare" or "privateShare","percent")=>new(1,50),
        ("buildingGuard","percent")=>new(1,90),
        ("mandate","percent")=>new(-50,-1),
        ("salary" or "grainUpkeep","percent")=>new(-90,-1),
        ("attack" or "defense" or "move" or "research" or "gold" or "grain" or "troops","percent")=>new(1,100),
        _=>null
    };

    static Bounds? ConfigLimit(string file,ReadOnlySpan<string> keys,JsonElement parent){
        if(file=="settings.user.json" && keys.Length>=2){
            file=keys[0];
            if(file is not ("rules.json" or "balance.json" or "technique-balance.json"))return null;
            keys=keys[1..];
        }

        switch(file){
            case "road-settings.json":
                if(keys is ["가도" or "산길" or "수로" or "잔도",var roadKey])
                    return roadKey switch{"distanceMultiplier"=>new(1,4,2),"maxUnits"=>new(1,10),_=>null};

                break;
            case "cities-map.json":return keys is ["flagScale"]?new(0.6m,1,2):null;
            case "rules.json":return keys switch{
                ["research","requiredTechnology"]=>new(0,2000),
                ["research","pointsPerMonth"]=>new(1,320),
                ["research","maxResearchers"]=>new(1,4),
                ["research","maxTechniqueCities"] or ["workshop","maxProducingCities"]=>new(1,6),
                ["research","inventorBonusPercent"] or ["night","callPercent"]=>new(0,50),
                ["workshop","jobsPerForce"]=>new(1,5),
                ["schemes","plunderPercent" or "rabblePercent" or "wealthPercent" or "granaryPercent" or
                    "throngPercent" or "rallyPercent" or "chainPercent" or "loyaltyLoss"]=>new(0,100),
                ["schemes","reuseMonths" or "loyaltyRecoveryMonths"]=>new(1,12),
                ["schemes","reportLevel"]=>new(0,3),
                _=>null
            };

            case "balance.json":return keys switch{
                ["startingPoints"]=>new(0,10000),
                ["chronicleFameByGroup",var group,"points"] when int.TryParse(group,out int id)&&id>0=>new(1,1000),
                ["privateRecruitment","cost"]=>new(1,99999),
                ["privateRecruitment","standard" or "improved" or "capacity"]=>new(1,10000),
                ["privateRecruitment","actionPoints"]=>new(1,200),
                _=>null
            };

            case "technique-balance.json":return keys switch{
                ["limits","gold" or "grain" or "research"]=>new(1,100),
                ["limits","troops"]=>new(1,60),
                ["limits","salary" or "grainUpkeep"]=>new(-50,-1),
                ["limits","attack" or "defense"]=>new(1,30),
                ["limits","move"]=>new(1,40),
                ["limits","publicOrder"]=>new(1,8),
                ["techniques",_,"effects","[]",var field]=>EffectLimit(TextOf(parent,"kind"),field),
                _=>null
            };

            case "battle-groups.json":return keys switch{
                ["upgradeCost","[]"]=>new(1,99999),
                ["groups","[]","main","[]","percent"] or ["groups","[]","main","[]","levels","[]"]=>new(1,50),
                _=>null
            };
            case "technique-facilities.json":return keys switch{
                ["facilities","[]","gold"]=>new(1,99999),
                ["facilities","[]","work"]=>new(1,12),
                _=>null
            };
            case "unique-facilities.json":return keys is ["facilities","[]","percent"]?new(1,100):null;
        }

        return null;
    }

    static string? TextOf(JsonElement parent,string name)=>
        parent.ValueKind==JsonValueKind.Object && parent.TryGetProperty(name,out var v) &&
        v.ValueKind==JsonValueKind.String?v.GetString():null;
    static int IntOf(JsonElement parent,string name,int fallback=0)=>
        parent.ValueKind==JsonValueKind.Object && parent.TryGetProperty(name,out var v) &&
        v.ValueKind==JsonValueKind.Number && v.TryGetInt32(out int n)?n:fallback;

    int baseCapacity=3000;
    int? personalCapacity;

    Bounds? StateLimit(ReadOnlySpan<string> keys,JsonElement parent){
        switch(keys){
            case ["Values","s8.titles.officers.v1",var officer,var field] when int.TryParse(officer,out int id)&&
                id is >=1 and <=5200:
                return field switch{
                    "Points"=>new(0,999999),
                    "PrivateTraining"=>new(0,100),
                    "PrivateSoldiers" when IntOf(parent,"PrivateSoldiersAssigned")==0 &&
                        (!parent.TryGetProperty("DeployedPrivateTroops",out var deployed)||
                            deployed.ValueKind==JsonValueKind.Null)=>
                            new(0,Math.Min(10000,personalCapacity??baseCapacity)),
                    _=>null
                };

            case ["Values","s8.pungun.wounded.v1","Cities",_,"Count"]:return new(0,99999);
            case ["Values","s8.pungun.research.v1","Projects","[]","Points"]:
                int goal=IntOf(parent,"Goal");
                return goal>0?new(0,goal):null;
            case ["Values","s8.pungun.schemes.v1","Jobs","[]","MonthsLeft"]:return new(1,12);
            default:return null;
        }
    }

    // The mod validates this relationship after applying settings.user.json.
    // A valid base table must also remain usable with no personal overrides.
    void ValidateRecruitment(Dictionary<string,byte[]> batch){
        var balance=Files.FirstOrDefault(f=>Path.GetFileName(f.Path)=="balance.json");
        var user=Files.FirstOrDefault(f=>Path.GetFileName(f.Path)=="settings.user.json");
        if(balance==null || (!balance.Dirty && user?.Dirty!=true))return;

        JsonDocument Read(Document f){
            var data=batch.GetValueOrDefault(f.Path)??f.Original;
            int start=data.AsSpan().StartsWith(Encoding.UTF8.Preamble)?3:0;
            return JsonDocument.Parse(data.AsMemory(start));
        }

        using var source=Read(balance);
        if(!source.RootElement.TryGetProperty("privateRecruitment",out var baseValues))return;

        void Validate(JsonElement overrides){
            int Value(string k)=>IntOf(overrides,k,IntOf(baseValues,k));
            Require(Value("standard")>0 && Value("standard")<=Value("improved") && Value("improved")<=Value("capacity"),
                "사병 모집 인원은 강화 모집 인원 이하여야 합니다. 강화 모집 인원은 보유 한도를 넘을 수 없습니다. 개인 설정도 확인하세요.");
        }

        Validate(default);
        if(user==null)return;

        using var personal=Read(user);
        if(personal.RootElement.TryGetProperty("balance.json",out var data) &&
            data.TryGetProperty("privateRecruitment",out var values))
            Validate(values);
    }
}
