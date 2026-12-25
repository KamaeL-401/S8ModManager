using System.Text.Json;
using S8.GameScripts;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;
using System.Text.Encodings.Web;


namespace Wind;

sealed class ModText(string path)
{
    public string? Original {get;private set;}=File.Exists(path)?File.ReadAllText(path):null;
    public JsonObject Object()=>Original==null?new():JsonNode.Parse(Original)!.AsObject();

    public void Check(){
        if((File.Exists(path)?File.ReadAllText(path):null)!=Original)
            throw new IOException($"다른 편집기에서 {Path.GetFileName(path)}을 변경했습니다. 창을 다시 열어 주세요.");
    }

    public void Write(string text){
        if(text==Original)return;

        Check();
        string tmp=path+"."+Guid.NewGuid().ToString("N")+".tmp";
        File.WriteAllText(tmp,text);
        if(Original!=null)File.Replace(tmp,path,path+".wind.bak");
        else File.Move(tmp,path);
        Original=text;
    }
}

sealed record TraitSlot(TraitChoice Effect,int Value,int? Parameter);

sealed class TraitBook
{
    public readonly bool Shared,Extended;
    public readonly List<TraitChoice> Choices=[new(0,null,"없음")];
    public readonly List<int> Ids=[];
    public readonly ModText Lua;
    ModText normal;
    readonly ModText extra,map,scripts;
    public string? PresetPath {get;private set;}
    readonly ModText? voiceFile;
    Dictionary<ushort,ushort> voices=[];
    readonly string executable;
    readonly JsonObject numbers;
    JsonObject basic,expanded,bindings;
    readonly Dictionary<int,JsonArray> effectRows=[];
    readonly Dictionary<int,TraitChoice> nativeChoices=[];
    readonly Dictionary<string,TraitChoice> scriptChoices=[];
    readonly Dictionary<int,string> scriptIds=[];
    static readonly JsonSerializerOptions Format=new(){Encoder=JavaScriptEncoder.UnsafeRelaxedJsonEscaping};
    public readonly string Source;
    readonly string[] dictionary;

    public string FileFor(int id)=>
        id>=1001?"S8RPK_traits_extra.json":Shared?"S8RPK_traits_default.json":"san8r_traits_config.json";

    public TraitBook(string game,string? presetPath=null){
        PresetPath=presetPath;
        dictionary=File.Exists(Path.Combine(game,"0001_PK_KR/data_msg.bin"))?Workspace.Names(game):[];
        executable=Path.GetFullPath(Path.Combine(game,"SAN8RPK.exe"));
        string mods=Path.Combine(game,"scripts/mods");
        string folder=Path.Combine(mods,"s8.editors");
        Lua=new(Path.Combine(mods,"s8.lua-effect/main.lua"));
        if(!File.Exists(Path.Combine(folder,"mod.json")))folder=Path.Combine(mods,"s8.editors.aot");
        Shared=presetPath!=null||
            File.Exists(Path.Combine(game,"hid.dll"))&&
            (File.Exists(Path.Combine(game,"S8RPK_traits_default.json"))||
                File.Exists(Path.Combine(game,"S8RPK_traits_extra.json")));
        Source=presetPath!=null?"프리셋":Shared?"통합치트":"편집기";
        Extended=presetPath==null&&Shared&&File.Exists(Path.Combine(game,"S8RPK_traits_extra.json"));

        if(Shared&&presetPath==null){
            voiceFile=new(Path.Combine(folder,TraitVoices.FileName));
            voices=TraitVoices.Read(voiceFile.Original);
        }

        normal=new(presetPath??Path.Combine(Shared?game:folder,FileFor(1)));
        extra=new(Path.Combine(game,"S8RPK_traits_extra.json"));
        map=new(Path.Combine(game,"S8RPK_lua_effect_ids.json"));
        scripts=new(Path.Combine(Shared?game:folder,"san8r_script_traits.json"));
        basic=normal.Object();
        if(presetPath!=null&&(basic["hidTraitPreset"]?.GetValue<int>()!=1||
            basic["traits"] is not JsonArray {Count:202}||basic["customNames"] is not JsonObject {Count:202}))
            throw new InvalidDataException("공통 기재 202개가 담긴 통합치트 프리셋을 선택하세요.");

        expanded=Extended?extra.Object():new();
        bindings=Shared?new():scripts.Object();
        if(bindings["version"]?.GetValue<int>()==1)
            throw new InvalidDataException("이전 버전의 효과 파일입니다. 게임 안에서 기재를 먼저 저장해 주세요.");

        numbers=Shared?map.Object():new();
        if(Shared){
            numbers["s8.lua-effect.natural-recovery"]??=30001;
            numbers["s8.lua-effect.attack-up"]??=30002;
            if(numbers["s8.lua-effect.natural-recovery"]!.GetValue<int>()!=30001||
                numbers["s8.lua-effect.attack-up"]!.GetValue<int>()!=30002)
                throw new InvalidDataException("기본 루아 효과 번호가 변경되었습니다.");

            foreach(var pair in numbers){
                int n=pair.Value!.GetValue<int>();
                if(n is <30001 or >32767 || !scriptIds.TryAdd(n,pair.Key))
                    throw new InvalidDataException("루아 효과 번호가 잘못되었습니다.");
            }
        }

        void ReadRows(JsonObject root,int first,int last){
            root["traits"]??=new JsonArray();
            root["customNames"]??=new JsonObject();

            foreach(var row in root["traits"]!.AsArray()){
                int id=row!["id"]!.GetValue<int>();
                if(id<first||id>last||row["index"]!.GetValue<int>()!=id-1||
                    row["effects"] is not JsonArray {Count:6} effects||!effectRows.TryAdd(id,effects))
                    throw new InvalidDataException($"기재 {id}의 번호 또는 효과 칸 구성이 잘못되었습니다.");
                if(presetPath!=null){
                    var info=Meta(id);
                    if(info?["grade"]?.GetValue<int>() is not (-1 or 1 or 2 or 3)||
                       info["restoreOfficial"]?.GetValue<int>() is not (0 or 1)||
                       info["removed"]?.GetValue<int>() is not (0 or 1)||
                       info["name"]?.GetValue<string>()?.Contains('\0')==true||
                       info["desc"]?.GetValue<string>()?.Contains('\0')==true||
                       effects.Any(e=>e?["type"]?.GetValue<int>() is not (>=0 and <=65535)||
                           e["value"]?.GetValue<int>() is not (>=0 and <=65535)||
                           e["param"]?.GetValue<int>() is not (>=0 and <=65535)))
                        throw new InvalidDataException($"프리셋 기재 {id}의 정보가 잘못되었습니다.");
                }
            }

            Ids.AddRange(Enumerable.Range(first,last-first+1));
        }

        if(!Shared||normal.Original!=null)ReadRows(basic,1,Shared?202:254);
        if(Extended&&extra.Original!=null)ReadRows(expanded,1001,1300);
        if(Ids.Count==0)throw new InvalidDataException("통합치트에서 기재 파일을 먼저 저장해 주세요.");

        var definitions=Path.Combine(folder,"assets/effect_definitions.json");
        if(!File.Exists(definitions))definitions=Path.Combine(mods,"s8.editors.aot/assets/effect_definitions.json");

        foreach(var item in JsonNode.Parse(File.ReadAllText(definitions))!.AsArray()){
            int type=item!["type"]!.GetValue<int>();
            string template=item["template"]!.GetValue<string>();
            Choices.Add(new(type,null,$"{type}  "+template.Replace("{value}","[값]").Replace("{param}","[매개변수]")){
                Template=template,Values=item["valueMap"],Parameters=item["paramMap"]
            });
        }

        if(Shared){
            var available=effectRows.Values.SelectMany(row=>row).Select(e=>e!["type"]!.GetValue<int>()).ToHashSet();
            available.ExceptWith(Choices.Select(c=>c.Type));
            Choices.AddRange(TraitChoice.SharedEffects(Choices).Where(c=>available.Contains(c.Type)));
            Choices.Sort((a,b)=>a.Type.CompareTo(b.Type));
        }

        Dictionary<string,(string Name,string Description)> names=[];
        if(Lua.Original is string source){
            source=S8.LuaHost.LegacyExamples.UserSource(source);
            foreach(Match m in Regex.Matches(source,
                """(?m)^\s*effect\s*"((?:\\.|[^"\\])*)"\s*\{\s*(?:id\s*=\s*"([^"]+)"\s*,\s*)?(?:description\s*=\s*"((?:\\.|[^"\\])*)"\s*,)?""")){
                string name=m.Groups[1].Value;
                string key=m.Groups[2].Success?m.Groups[2].Value:"s8.lua-effect/"+name;
                names[key]=(name,m.Groups[3].Value.Replace("\\\"","\"").Replace("\\\\","\\"));
            }

            foreach(var graph in EffectGraph.Read(source))
                names[graph.Id]=(graph.Name,graph.Description??names.GetValueOrDefault(graph.Id).Description??"");
            // 번호표에는 이전에 삭제한 효과도 남는다. 배정이 남은 경우에만 복구용으로 표시한다.
            foreach(var row in effectRows.Values)
                foreach(var entry in row)
                    if(scriptIds.TryGetValue(entry!["type"]!.GetValue<int>(),out var key))
                        names.TryAdd(key,
                            ($"미등록 · {key}","현재 루아 파일에 정의가 없습니다. 기존 배정 번호는 유지됩니다."));
        }

        foreach(var (key,info) in names.OrderBy(p=>p.Value.Name))
            Choices.Add(new(numbers[key]?.GetValue<int>()??0,key,"루아  "+info.Name){Template=info.Description});
        foreach(var choice in Choices){
            if(choice.Script is string script)scriptChoices.Add(script,choice);
            else nativeChoices.TryAdd(choice.Type,choice);
        }
    }

    JsonObject Root(int id)=>id>=1001?expanded:basic;
    public JsonNode? Meta(int id)=>Root(id)["customNames"]?[(id-1).ToString()];

    public string NameOf(int id){
        if(PresetPath!=null)
            return Meta(id)!["removed"]!.GetValue<int>()==1?"":Meta(id)!["name"]?.GetValue<string>()??"";

        string? name=Meta(id)?["name"]?.GetValue<string>();
        if(!string.IsNullOrWhiteSpace(name))return name;

        if(Shared&&Meta(id)?["restoreOfficial"]?.GetValue<int>()==1){
            if(id==201)return "괴물";
            if(id==202)return "잔병첩보";
        }

        return id<=70&&dictionary.Length>11890+id?dictionary[11890+id]:"";
    }

    public string DescriptionOf(int id){
        if(PresetPath!=null)
            return Meta(id)!["removed"]!.GetValue<int>()==1?"":Meta(id)!["desc"]?.GetValue<string>()??"";

        var desc=Meta(id)?["desc"]?.GetValue<string>();
        if(!string.IsNullOrWhiteSpace(desc))return desc;

        if(Shared&&Meta(id)?["restoreOfficial"]?.GetValue<int>()==1){
            if(id==201)return "전의가 70 이상이면 전의 저하 무효";
            if(id==202)return "자신이 태수/군사/두령이면 매년 1월에 모든 도시가 첩보완료가 됨";
        }

        if(id>70||dictionary.Length<=12292+id)return "";

        string template=dictionary[12292+id];
        var values=Slots(id)[0];
        int index=0;
        bool pair=template.IndexOf("%d",StringComparison.Ordinal)!=template.LastIndexOf("%d",StringComparison.Ordinal);

        return Regex.Replace(template,"%d",_=>pair&&index++==0?(values.Parameter??0).ToString():values.Value.ToString())
            .Replace("%%","%");
    }

    public TraitSlot[] Slots(int id){
        var native=effectRows.GetValueOrDefault(id);
        if(PresetPath!=null&&Meta(id)!["removed"]!.GetValue<int>()==1)native=null;
        var lua=bindings["traits"]?[id.ToString()];

        return Enumerable.Range(0,6).Select(i=>{
            var e=lua?[i]??native?[i];
            string? key=e is JsonValue?e.GetValue<string>():e?["id"]?.GetValue<string>();
            if(e is JsonValue)e=null;
            int type=e?["type"]?.GetValue<int>()??0;
            if(Shared&&type>=30001)key=scriptIds.GetValueOrDefault(type);

            var choice=(key!=null?scriptChoices.GetValueOrDefault(key):nativeChoices.GetValueOrDefault(type))
                ??new TraitChoice(type,key,key??$"{type}  미등록 효과");
            return new TraitSlot(choice,e?["value"]?.GetValue<int>()??0,e?["param"]?.GetValue<int>());
        }).ToArray();
    }

    public int VoiceOf(int id)=>Shared?
        voices.TryGetValue((ushort)id,out var voice)?voice:-1:
        Meta(id)?["voice"]?.GetValue<int>()??-1;

    public void SaveVoice(int id,int voice){
        var next=new Dictionary<ushort,ushort>(voices);
        if(voice<0)next.Remove((ushort)id);
        else next[(ushort)id]=(ushort)voice;
        voiceFile!.Write(JsonSerializer.Serialize(next,new JsonSerializerOptions{WriteIndented=true}));
        voices=next;
    }

    public void Save(int id,string name,string description,int grade,TraitSlot[] slots)=>
        SaveEdited(id,name,description,grade,slots,VoiceOf(id));

    public void SaveEdited(int id,string name,string description,int grade,TraitSlot[] slots,int voice,
        string? copyTo=null){
        if(PresetPath!=null){
            if(slots.Any(s=>s.Effect.Script!=null&&numbers[s.Effect.Script]==null))
                throw new InvalidDataException("새 루아 효과는 게임에서 번호를 등록한 뒤 프리셋에 넣어 주세요.");
        }

        if(Shared&&PresetPath==null&&voice!=VoiceOf(id))voiceFile!.Check();
        if(slots.Any(s=>(Shared||s.Effect.Script==null)&&(s.Value is <0 or >65535||s.Parameter is <0 or >65535)))
            throw new InvalidDataException("기본 효과의 값과 매개변수는 0부터 65535 사이여야 합니다.");
        if(string.IsNullOrWhiteSpace(name))throw new InvalidDataException("기재 이름을 입력하세요.");

        var file=id>=1001?extra:normal;
        file.Check();
        var root=Root(id).DeepClone().AsObject();
        var rows=root["traits"]!.AsArray();
        var row=rows.FirstOrDefault(r=>r!["id"]!.GetValue<int>()==id);

        if(row==null){
            row=new JsonObject{["index"]=id-1,["id"]=id};
            rows.Add(row);
        }

        var names=root["customNames"]!;
        var meta=names[(id-1).ToString()]??=new JsonObject();
        bool original=meta["restoreOfficial"]?.GetValue<int>()==1&&name==NameOf(id)&&description==DescriptionOf(id)&&
            slots.SequenceEqual(Slots(id));
        if(!original)meta.AsObject().Remove("restoreOfficial");
        meta.AsObject().Remove("scriptDesc");

        if(!original){
            meta["name"]=name.Trim();
            meta["desc"]=description;
        }

        meta["grade"]=grade;
        if(!Shared){
            if(voice<0)meta.AsObject().Remove("voice");
            else meta["voice"]=voice;
        }

        var next=bindings.DeepClone().AsObject();
        var codes=numbers.DeepClone().AsObject();
        var effects=new JsonArray();
        var links=new JsonArray();

        foreach(var slot in slots){
            int type=slot.Effect.Type;
            JsonObject? link=null;
            if(slot.Effect.Script is string key){
                if(Shared){
                    if(codes[key]==null){
                        int number=codes.Max(p=>p.Value!.GetValue<int>())+1;
                        if(number>32767)throw new InvalidDataException("루아 효과 번호가 부족합니다.");
                        codes[key]=number;
                    }

                    type=codes[key]!.GetValue<int>();
                }else{
                    link=new JsonObject{["id"]=key,["value"]=slot.Value};
                    if(slot.Parameter!=null)link["param"]=slot.Parameter.Value;
                }
            }

            links.Add(link);
            effects.Add(new JsonObject{["type"]=type,["value"]=type==0?0:slot.Value,
                ["param"]=type==0?0:slot.Parameter??0});
        }

        row["effects"]=effects;
        if(PresetPath!=null){
            meta["restoreOfficial"]=original?1:0;
            meta["removed"]=0;
            string data=root.ToJsonString(Format);
            if(copyTo==null)normal.Write(data);
            else SavePresetCopy(copyTo,data);
        }else if(Shared){
            map.Check();
            if(!JsonNode.DeepEquals(codes,numbers)||map.Original==null&&slots.Any(s=>s.Effect.Script!=null)){
                foreach(var process in System.Diagnostics.Process.GetProcessesByName("SAN8RPK"))
                    using(process)
                        if(string.Equals(process.MainModule?.FileName,executable,StringComparison.OrdinalIgnoreCase))
                            throw new IOException("새 루아 효과 번호를 등록하려면 해당 게임을 먼저 종료해 주세요.");
                map.Write(codes.ToJsonString());

                foreach(var pair in codes){
                    int number=pair.Value!.GetValue<int>();
                    numbers[pair.Key]=number;
                    scriptIds[number]=pair.Key;
                }
            }

            string data="{\n  \"version\": 2,\n  \"traits\": [\n"+
                string.Join(",\n",rows.Select(r=>"    "+r!.ToJsonString(Format)))+
                "\n  ],\n  \"customNames\": {\n"+
                string.Join(",\n",
                    names.AsObject().Select(p=>$"    \"{int.Parse(p.Key)}\": {p.Value!.ToJsonString(Format)}"))+
                "\n  }\n}\n";
            file.Write(data);
        }else{
            scripts.Check();
            string? old=scripts.Original;
            if(links.Any(v=>v!=null)||next["traits"]?[id.ToString()]!=null){
                next["version"]=3;
                next["traits"]??=new JsonObject();
                next["traits"]![id.ToString()]=links;
                scripts.Write(next.ToJsonString(Format));
            }

            try{file.Write(root.ToJsonString(Format));}
            catch(IOException){
                if(old!=null)scripts.Write(old);
                else if(scripts.Original!=null)scripts.Write("{\"version\":3,\"traits\":{}}");
                throw;
            }

            bindings=next;
        }

        effectRows[id]=effects;
        if(id>=1001)expanded=root;
        else basic=root;
        if(Shared&&PresetPath==null&&voice!=VoiceOf(id))SaveVoice(id,voice);
    }

    public void SavePresetCopy(string copyTo,string? data=null){
        if(data==null)normal.Check();
        if(!string.Equals(Path.GetExtension(copyTo),".json",StringComparison.OrdinalIgnoreCase))
            throw new IOException("프리셋 파일의 확장자는 .json이어야 합니다.");
        if(File.Exists(copyTo))throw new IOException("같은 이름의 파일이 있습니다. 새 이름을 입력하세요.");

        var copy=new ModText(copyTo);
        copy.Write(data??normal.Original!);
        normal=copy;
        PresetPath=copyTo;
    }
}
