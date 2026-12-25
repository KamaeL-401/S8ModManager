using S8.Scripting;
using Wind.Stories;

namespace S8.Titles;

public sealed partial class TitleMod
{
    // A single description pass owns its snapshots. Never keep handles across loads or reuse a
    // condition result between the list, opening the event, and awarding the result.
    sealed class StoryFacts(TitleMod mod,GameWorld world,OfficerComponent? hero,OfficerComponent? other)
    {
        readonly Dictionary<ushort,OfficerAffiliation> people=[];
        readonly Dictionary<ushort,CityAffiliation> towns=[];
        readonly Dictionary<(ushort,byte),int> skills=[];

        OfficerTitle? title;
        TechniqueStock? stock;
        SchemeState? schemes;
        Dictionary<ushort,ConstructionSlot[]>? construction;
        byte[]? opened;

        OfficerAffiliation Aff(ushort id){
            if(!people.TryGetValue(id,out var a))
                people[id]=a=world.GetOfficer(id).GetComponent<OfficerAffiliationComponent>()!.Read();
            return a;
        }

        int Skill(ushort id,byte number){
            if(!skills.TryGetValue((id,number),out int value))
                skills[(id,number)]=value=
                (int)world.GetOfficer(id).GetComponent<OfficerTrainingComponent>()!.GetSkill(number);
            return value;
        }

        static int Stat(Officer o,string name)=>name switch{
            "통솔"=>o.Leadership,"무력"=>o.Strength,"지력"=>o.Intelligence,
            "정치"=>o.Politics,"매력"=>o.Charm,_=>throw new InvalidDataException()
        };

        static string? Role(OfficerAffiliation a)=>a.ForceId==null?"재야":a.RoleId switch {
            1=>"군주",2=>"도독",3=>"태수",4 or 5 or 6=>"군사",7=>"일반",8=>"두령",9=>"동지",_=>null
        };

        public ChronicleCondition Evaluate(StoryRule r)
        {
            // Unavailable session data must never satisfy an upper bound, a zero or a negative test.
            try{
                if(hero!=null && (!r.NeedsActor || other!=null && other.Id!=hero.Id)){
                    var answer=ReadRule(r,hero.Id,other?.Id);
                    if(answer!=null && answer.Text.Length<=279 && !answer.Text.Any(char.IsControl))return answer;
                }
            }catch(Exception e) when(e is not OutOfMemoryException){
                System.Diagnostics.Debug.WriteLine($"연의전 조건 {r.Field} 조회 실패 {e.Message}");
            }

            return new($"{r.Field} (확인 불가)",false);
        }

        ChronicleCondition? ReadRule(StoryRule r,ushort id,ushort? guest)
        {
            string field=r.Field,test=r.Test;
            string? item=null,cityName=null;
            ChronicleCondition Is(bool met)=>new(r.Describe(cityName,item),met);
            ChronicleCondition Num(long value)=>new($"{r.Describe(cityName,item)} (현재 {value})",r.Meets(value));

            if(StoryRule.IsCity(field)){
                ushort? cid=r.City==0?Aff(id).CityId:(ushort)r.City;
                if(cid is not >0 || cid>world.MaxCityId || world.TryGetCity(cid.Value) is not {} obj)return null;

                ushort cityId=cid.Value;
                cityName=obj.GetComponent<CityComponent>()?.Name;
                var city=world.City(cityId);
                if(field is "도시 건설" or "도시 시설 단계"){
                    var slots=Construction.SlotsOf(construction??=mod.LoadConstruction(),cityId);
                    if(field=="도시 건설")return Is(slots.Any(x=>x.Target>0)==(test=="공사 중"));

                    var facility=mod.FacilityTable().FirstOrDefault(x=>x.Line==r.Key);
                    if(facility==null)return null;

                    return Num(slots.FirstOrDefault(x=>x.Line==r.Key)?.Built??(facility.Existing?1:0));
                }

                if(field=="도시 체류"){
                    var location=Aff(r.NeedsActor?guest!.Value:id).CityId;
                    return location is not >0?null:Is((location==cityId)==test.EndsWith("있음"));
                }

                if(StoryRule.States.ContainsKey(field)){
                    if(!towns.TryGetValue(cityId,out var owner))
                        towns[cityId]=owner=obj.GetComponent<CityAffiliationComponent>()!.Read();
                    if(field=="도시 지배"){
                        if(test=="공백지")return Is(owner.ForceId==null);
                        if(test=="점령지")return Is(owner.ForceId!=null);

                        var force=Aff(r.NeedsActor?guest!.Value:id).ForceId;
                        return Is(force!=null && owner.ForceId!=null && (owner.ForceId==force)==(test!="타 세력"));
                    }

                    ushort? leader=field switch{"도시 태수"=>owner.GovernorId,"도시 군단장"=>owner.DistrictLeaderId,
                        "도시 군주"=>owner.LordId,_=>null};
                    return Is(test switch{"태수 있음"=>leader!=null,"태수 없음"=>leader==null,
                        "주인공"=>leader==id,"상대"=>leader!=null && leader==guest,_=>false});
                }

                ChronicleCondition? Ratio(long value,long max)=>max>0?Num(Math.Min(100,value*100/max)):null;
                return field[3..] switch{
                    "금"=>Num(city.Gold),"군량"=>Num(city.Grain),"병사"=>Num(city.Troops),
                    "병역인구"=>Num(city.Conscripts),
                    "개발"=>Num(city.Development),"상업"=>Num(city.Commerce),"기술"=>Num(city.Technology),
                    "방어"=>Num(city.Defense),"치안"=>Num(city.PublicOrder),
                    "개발 상한"=>Num(city.DevelopmentLimit),"상업 상한"=>Num(city.CommerceLimit),
                    "기술 상한"=>Num(city.TechnologyLimit),"방어 상한"=>Num(city.DefenseLimit),
                    "병사 상한"=>Num(city.TroopLimit),
                    "개발 달성률"=>Ratio(city.Development,city.DevelopmentLimit),
                    "상업 달성률"=>Ratio(city.Commerce,city.CommerceLimit),
                    "기술 달성률"=>Ratio(city.Technology,city.TechnologyLimit),
                    "방어 달성률"=>Ratio(city.Defense,city.DefenseLimit),
                    "병사 달성률"=>Ratio(city.Troops,city.TroopLimit),_=>null
                };
            }

            if(field is "월" or "계절" or "평정월"){
                if(world.Date is not {} date || date.Month is <1 or >12)return null;
                return field switch{
                    "월"=>Num(date.Month),"계절"=>Is(test==StoryRule.States["계절"][(date.Month-1)/3]),
                    _=>Is((date.Month%3==1)==(test=="정규 평정월"))
                };
            }

            if(field=="선행 연의전"){
                var entry=mod.userEvents.FirstOrDefault(e=>e.Id=="s8.pungun."+r.Key);
                if(entry==null)return null;

                item=entry.Caption;
                return Is(mod.UserStoryDone(r.Key));
            }

            if(field=="비책 경험")return Num(mod.WindSchemeExperience(id));

            if(field=="주인공 전투단 단계"){
                var group=mod.LoadBattleGroups();
                return Num(group.ProtagonistKey==null?0:group.ProtagonistLevel);
            }

            if(field is "개방 보주 수" or "보주"){
                opened??=world.GetPlayer().Jewels.Read().Opened;
                bool Open(ushort raw)=>(opened[raw>>3] & (1<<(raw&7)))!=0;
                if(field=="개방 보주 수")return Num(mod.jewelBits.Count(Open));
                if(!mod.jewelDefinitions.TryGetValue(ushort.Parse(r.Key),out var jewel))return null;

                item=jewel.Name;
                return Is(Open(jewel.Raw)==(test=="개방"));
            }

            if(StoryRule.Groups["비책·방책"].Contains(field)){
                if(Aff(id).ForceId is not {} force)return null;

                if(field is "적용 중인 효과 수" or "발동 중인 효과 수"){
                    if(world.Date==null)return null;
                    int now=mod.SchemeMonth();
                    return Num(mod.activeEffects.Count(e=>e.Until>=now &&
                        (field=="적용 중인 효과 수"?e.Target:e.Force)==force));
                }

                schemes??=mod.LoadSchemes();
                if(field=="습득 수")return Num(Schemes.Count(s=>SchemeWorkshop.Knows(schemes,force,s.Id)));

                var entry=Schemes.FirstOrDefault(x=>x.Name==r.Key);
                if(entry==null)return null;

                return field=="재고"?Num(SchemeWorkshop.StockOf(schemes,force,entry.Id)):
                    Is(SchemeWorkshop.Knows(schemes,force,entry.Id)==(test=="습득"));
            }

            if(StoryRule.Groups["세력 기법"].Contains(field)){
                if(Aff(id).ForceId is not {} force)return null;

                stock??=mod.LoadResearch().Techniques.GetValueOrDefault(force)??new TechniqueStock();
                var known=stock.Opened??[];
                if(field=="기법"){
                    if(!mod.techniqueBalance.Techniques.TryGetValue(r.Key,out var tech))return null;
                    item=tech.Name??r.Key;
                    return Is(known.Contains(r.Key)==(test=="개방"));
                }

                return field switch{"기법 개발서"=>Num(stock.Books),"기법 점수"=>Num(stock.Points),
                    "개방 기법 수"=>Num(known.Distinct().Count()),_=>null};
            }

            if(StoryRule.Groups["풍운"].Contains(field)){
                title??=world.SaveData.Get<Dictionary<ushort,OfficerTitle>>(SaveKey)?.GetValueOrDefault(id)
                    ??new OfficerTitle(mod.balance.StartingPoints,null);
                if(field=="위명"){
                    item=TitleLineages.DisplayName(r.Key);
                    return Is(test=="장착"?title.Title==r.Key:title.HasAcquired(r.Key)==(test=="개방"));
                }

                var tree=TitleLineages.All.FirstOrDefault(x=>x.Titles.Any(y=>y.Name==title.Title));
                return field switch{
                    "보유 명성"=>Num(title.Points),"소비 명성"=>Num(title.SpentPoints),
                    "사병 수"=>Num(title.PrivateSoldiers),"사병 훈련도"=>Num(title.PrivateTraining),
                    "출진 사병 수"=>Num(title.PrivateSoldiersAssigned),
                    "완료 연의전 수"=>Num(title.CompletedStories?.Distinct().Count()??0),
                    "개방 위명 수"=>Num(TitleLineages.All.SelectMany(x=>x.Titles).Count(y=>title.HasAcquired(y.Name))),
                    "장착 위명 단계" when tree!=null=>Num(tree.Titles.First(x=>x.Name==title.Title).Rank+1),
                    "장착 위명 계통"=>Is(tree!=null && TitleLineages.DisplayName(tree.Name)==test),_=>null
                };
            }

            var me=world.Officer(id);
            if(field=="주인공 소속"){
                var a=Aff(id);
                return Is(test switch{"군주"=>a.ForceId!=null && a.LordId==id,"재야"=>a.ForceId==null,
                    _=>a.ForceId!=null});
            }

            if(StoryRule.Groups["두 사람"].Contains(field)){
                var them=world.Officer(guest!.Value);
                if(field.EndsWith(" 비교") && field!="상대 성별 비교"){
                    var stat=field[3..^3];
                    int diff=Stat(me,stat)-Stat(them,stat);
                    return Is(test==(diff==0?"동일":diff>0?"주인공 우위":"상대 우위"));
                }

                switch(field){
                    case "상대 성별 비교":return Is((me.IsFemale==them.IsFemale)==(test=="동성"));
                    case "상대 친밀도":return Num(me.Intimacy(them));
                    case "상대의 친밀도":return Num(them.Intimacy(me));
                    case "상대 친밀 단계":return Is(StoryRule.Stages[(int)me.Stage(them)]==test);
                    case "상대 관계":return Is(me.Relation(them)==(test switch{
                        "배우자"=>OfficerRelation.Spouse,"의형제"=>OfficerRelation.SwornSibling,
                        "원수"=>OfficerRelation.Enemy,_=>OfficerRelation.None}));
                }

                var a=Aff(id);
                var b=Aff(them.Id);
                return Is(test switch{
                    "같은 도시"=>a.CityId is >0 && a.CityId==b.CityId,
                    "다른 도시"=>a.CityId is >0 && b.CityId is >0 && a.CityId!=b.CityId,
                    "재야"=>b.ForceId==null,
                    "같은 세력"=>a.ForceId!=null && a.ForceId==b.ForceId,
                    "다른 세력"=>a.ForceId!=null && b.ForceId!=null && a.ForceId!=b.ForceId,
                    "상대가 내 군주"=>a.LordId==them.Id,"내가 상대의 군주"=>b.LordId==id,_=>false});
            }

            var person=r.NeedsActor?world.Officer(guest!.Value):me;
            string name=r.NeedsActor?field[3..]:field;

            return name switch{
                "통솔" or "무력" or "지력" or "정치" or "매력"=>Num(Stat(person,name)),
                "무명"=>Num(person.MartialFame),"문명"=>Num(person.CivilFame),"악명"=>Num(person.Infamy),
                "소지금"=>Num(person.Gold),"특권"=>Num(person.Privileges),"상주 잔여"=>Num(person.Petitions),
                "전략P"=>Num(person.StrategyPoints),"행동력"=>Num(person.ActionPoints),"충성"=>Num(person.Loyalty),
                "성별"=>Is(person.IsFemale==(test=="여성")),"신분"=>Is(Role(Aff(person.Id))==test),
                "작위"=>Is(Aff(person.Id).TitleGrade==(test=="황제"?1:2)),
                "배우자 수"=>Num(person.RelationCount(OfficerRelation.Spouse)),
                "의형제 수"=>Num(person.RelationCount(OfficerRelation.SwornSibling)),
                "혼인"=>Is(test switch{
                    "미혼"=>person.RelationCount(OfficerRelation.Spouse)==0,
                    "기혼"=>person.RelationCount(OfficerRelation.Spouse)>0,
                    "혼인 자리 있음"=>person.FreeRelationSlots(OfficerRelation.Spouse)>0,
                    _=>person.FreeRelationSlots(OfficerRelation.Spouse)==0}),
                "특기 합계"=>Num(Enumerable.Range(1,StoryRule.Skills.Length).Sum(n=>Skill(person.Id,(byte)n))),
                "특기 등급"=>Num(Skill(person.Id,checked((byte)(Array.IndexOf(StoryRule.Skills,r.Key)+1)))),
                _=>null
            };
        }
    }
}
