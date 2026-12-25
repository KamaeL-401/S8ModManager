namespace Wind;

sealed partial class Workspace
{
    static readonly Dictionary<string,string> Configs=new(){
        ["road-settings.json"]="도로 이동·편성",
        ["settings.user.json"]="개인 설정",
        ["assets/data/rules.json"]="연구·공방·비책",
        ["assets/data/balance.json"]="위명·명성·보상",
        ["assets/data/title-conditions.csv"]="위명 개방 조건",
        ["assets/data/title-jewel-effects.csv"]="위명 보주 효과",
        ["assets/data/title-tactic-effects.csv"]="위명 전법 효과",
        ["assets/data/battle-groups.json"]="전투단",
        ["assets/data/technique-balance.json"]="기법 효과·한도",
        ["assets/data/technique-facilities.json"]="기법 시설",
        ["assets/data/unique-facilities.json"]="고유 시설",
        ["map/cities-map.json"]="전국도·깃발"
    };

    static readonly Dictionary<string,string> Labels=new(StringComparer.OrdinalIgnoreCase){
        ["requiredTechnology"]="연구 기술 조건",["pointsPerMonth"]="연구 점수",["maxResearchers"]="연구 인원",
        ["maxTechniqueCities"]="기법 연구 도시",["inventorBonusPercent"]="발명 특기 보너스",
        ["maxProducingCities"]="재고 생산 도시",
        ["jobsPerForce"]="공방 작업 수",["plunderPercent"]="수탈지책",["rabblePercent"]="오합지책",
        ["wealthPercent"]="구재지책",["granaryPercent"]="점량지책",["throngPercent"]="용중지책",
        ["rallyPercent"]="고무지책",["chainPercent"]="연환지책",["reuseMonths"]="비책 재사용 대기",
        ["loyaltyLoss"]="이간 충성 하락",["loyaltyRecoveryMonths"]="이간 감점 회복",["standard"]="사병 모집 인원",
        ["improved"]="사병 강화 모집 인원",["capacity"]="사병 보유 한도",["reportLevel"]="비책 보고",
        ["publicOrder"]="치안",["research"]="연구",
        ["privateSoldiers"]="사병 수",["privateTraining"]="사병 훈련도",["work"]="공사 기간",["actionPoints"]="행동력",
        ["distanceMultiplier"]="거리 배율",["maxUnits"]="최대 부대 수",["startingPoints"]="시작 명성",["points"]="점수",
        ["percent"]="비율",["gold"]="금",["grain"]="군량",["troops"]="병사",["attack"]="공격",
        ["defense"]="방어",["move"]="이동",["salary"]="봉록",["grainUpkeep"]="군량 유지비",
        ["flagScale"]="깃발 배율",["monthsLeft"]="남은 개월",["count"]="수량",["cost"]="비용",
        ["amount"]="수치",["callPercent"]="야간 호출 확률"
    };

    static readonly Dictionary<string,string> StateLabels=new(){
        ["s8.pungun.schemes.v1"]="비책 공방",["s8.pungun.research.v1"]="기법 연구",
        ["s8.pungun.wounded.v1"]="부상병",["s8.titles.officers.v1"]="위명·장수"
    };

    void ReadConfigs(){
        foreach(var (rel,title) in Configs){
            string path=Path.Combine(Mod,rel);
            if(!File.Exists(path))continue;

            var d=Add(path);
            try{
                var p=d.Add(title,rel.StartsWith("map/")?"지도와 도시":"풍운 설정");
                if(path.EndsWith(".csv"))Csv(p);
                else d.Encode=ParseText(d,d.Original,p);
                if(p.Rows.Count==0)Files.Remove(d);
            }catch(Exception ex){
                Files.Remove(d);
                Notes.Add(rel+" · "+ex.Message);
            }
        }

        if(File.Exists(Path.Combine(Mod,"map","cities-map.json"))){
            try{
                using var j=JsonDocument.Parse(File.ReadAllBytes(Path.Combine(Mod,"map","cities-map.json")));
                foreach(var c in j.RootElement.GetProperty("cities").EnumerateObject())
                    cityNames[int.Parse(c.Name)]=c.Value.GetProperty("name").GetString()!;
            }catch(Exception ex){Notes.Add("도시 이름 · "+ex.Message);}
        }
    }

    static void Csv(Page p){
        var doc=p.File;
        bool bom=doc.Original.AsSpan().StartsWith(Encoding.UTF8.Preamble);
        string all=new UTF8Encoding(false,true).GetString(doc.Original,bom?3:0,doc.Original.Length-(bom?3:0));

        // These three game loaders use simple comma-separated rows. Only replace
        // numeric cells and retain all other column text and line endings.
        string file=Path.GetFileName(doc.Path);
        string[] lines=all.Split('\n'),header=lines[0].TrimEnd('\r').Split(',');
        Require(!all.Contains('"')&&header.Distinct().Count()==header.Length,"지원하지 않는 CSV 형식입니다.");
        var rows=new List<(int Index,string[] Columns)>();

        for(int n=1;n<lines.Length;n++){
            if(string.IsNullOrWhiteSpace(lines[n]))continue;

            string[] row=lines[n].TrimEnd('\r').Split(',');
            Require(row.Length==header.Length,"CSV 열 수가 다릅니다.");
            rows.Add((n,row));

            for(int i=1;i<row.Length;i++){
                int col=i;
                if(CsvLimit(file,header[col]) is not {} limit || !int.TryParse(row[col],out _))continue;
                p.Rows.Add(new(row[0],header[col],row[col],limit.Hint,limit.Check,v=>row[col]=v));
            }
        }

        doc.Encode=()=>{
            foreach(var (i,cols) in rows)lines[i]=string.Join(',',cols)+(lines[i].EndsWith('\r')?"\r":"");
            return Encoding.UTF8.GetBytes((bom?"\uFEFF":"")+string.Join('\n',lines));
        };
    }

    // Pair the structural walk with byte offsets from the reader. Retain the
    // original encoding of all unmodified values, including unknown mod data.
    Func<byte[]> ParseText(Document doc,byte[] data,Page? page){
        int bom=data.AsSpan().StartsWith(Encoding.UTF8.Preamble)?3:0;
        string file=Path.GetFileName(doc.Path);
        using var json=JsonDocument.Parse(data.AsMemory(bom));
        var reader=new Utf8JsonReader(data.AsSpan(bom));
        var edits=new SortedDictionary<int,(int End,byte[] Value)>();
        string[] route=new string[65];
        Parse(ref reader,json.RootElement,default,0,"",page);
        doc.Pages.RemoveAll(p=>p.Rows.Count==0);

        return ()=>{
            using var stream=new MemoryStream();
            int last=0;

            foreach(var (at,e) in edits){
                stream.Write(data,last,at-last);
                stream.Write(e.Value);
                last=e.End;
            }

            stream.Write(data,last,data.Length-last);
            byte[] output=stream.ToArray();
            using var parsed=JsonDocument.Parse(output.AsMemory(bom));

            return output;
        };

        void Parse(ref Utf8JsonReader r,JsonElement node,JsonElement parent,int depth,string path,Page? sheet){
            Require(r.Read(),"JSON 값이 누락됐습니다.");
            if(node.ValueKind==JsonValueKind.Object){
                var seen=new HashSet<string>();
                foreach(var pair in node.EnumerateObject()){
                    string part=pair.Name;
                    Require(r.Read() && r.TokenType==JsonTokenType.PropertyName && seen.Add(part),
                        "중복되거나 잘못된 JSON 키 · "+part);
                    route[depth]=part;
                    var target=sheet;

                    if(page==null && depth==1 && route[0]=="Values"){
                        if(!StateLabels.TryGetValue(part,out var title)){
                            r.Read();
                            r.Skip();
                            continue;
                        }

                        target=doc.Add(title,"모드 세이브");
                    }

                    string segment=part;
                    if(depth==2 && route[1]=="s8.titles.officers.v1" && int.TryParse(part,out int id))
                        segment=Officer(id);
                    if(depth==3 && route[1]=="s8.pungun.wounded.v1" && int.TryParse(part,out int cid))segment=City(cid);
                    if(depth==1 && route[0]=="techniques" && TextOf(pair.Value,"name") is string name)segment=name;
                    if(depth==1 && route[0]=="chronicleFameByGroup")segment="묶음 "+part;

                    string next=page==null&&depth<2?"":path==""?segment:path+" / "+segment;
                    Parse(ref r,pair.Value,node,depth+1,next,target);
                }

                Require(r.Read() && r.TokenType==JsonTokenType.EndObject,"잘못된 JSON 객체입니다.");
                return;
            }

            if(node.ValueKind==JsonValueKind.Array){
                int i=0;
                foreach(var child in node.EnumerateArray()){
                    route[depth]="[]";
                    string name=TextOf(child,"name")??TextOf(child,"kind")??TextOf(child,"stat")??TextOf(child,"Target")
                        ??TextOf(child,"Scheme")??"";
                    if(IntOf(child,"City") is >0 and var city)name=City(city)+" "+name;
                    Parse(ref r,child,node,depth+1,$"{path} / [{i++}] {name}".TrimEnd(),sheet);
                }

                Require(r.Read() && r.TokenType==JsonTokenType.EndArray,"잘못된 JSON 배열입니다.");
                return;
            }

            if(sheet==null || node.ValueKind!=JsonValueKind.Number || depth==0)return;

            var keys=route.AsSpan(0,depth);
            var bounds=page==null?StateLimit(keys,parent):ConfigLimit(file,keys,parent);
            if(bounds is not {} limit)return;

            if(page!=null && keys is ["privateRecruitment","capacity"]
                or ["balance.json","privateRecruitment","capacity"]){
                if(node.TryGetInt32(out var cap) && cap>0){
                    if(file=="settings.user.json")personalCapacity=cap;
                    else baseCapacity=cap;
                }
            }

            int start=bom+(int)r.TokenStartIndex,end=bom+(int)r.BytesConsumed;
            string original=node.GetRawText(),key=keys[^1];
            string label=Labels.GetValueOrDefault(key,key);
            if(key=="[]")label=keys[0]=="upgradeCost"?"강화 비용":"단계별 비율";
            else if(label!=key)label+=" · "+key;

            string display=key=="[]"?path:path[..Math.Max(0,path.Length-key.Length-3)];
            if(key=="points" && display.StartsWith("chronicleFameByGroup / "))
                display=display.Replace("chronicleFameByGroup / ","연의전 ");
            if(display=="privateRecruitment")display="사병 모집";
            if(display=="")display=sheet.Title;
            sheet.Rows.Add(new(display,label,original,limit.Hint,v=>{
                limit.Check(v);
                using var valid=JsonDocument.Parse(v);
                Require(valid.RootElement.ValueKind==JsonValueKind.Number,limit.Hint);
            },v=>{
                if(v==original)edits.Remove(start);
                else edits[start]=(end,Encoding.UTF8.GetBytes(v));
            }));
        }
    }
}
