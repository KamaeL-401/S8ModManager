using System.Text.Json;
using Wind;
using static Wind.Codec;

namespace PungunAgent;

sealed partial class Agent
{
    static object EffectOptions(JsonElement args){
        var events=FlowGraph.Events.Select((name,index)=>new{index,name});
        int index=Num(args,"event",0);
        var sample=new FlowGraph([
            new(1,UnitKind.Event,0,0,index),
            new(2,UnitKind.Return,360,0)
        ],[new(1,0,2,0)]);

        return new{
            events,index,sample.ReturnHelp,
            guide="effect_write의 flow에 Units와 Wires를 넣습니다. 좌표 X,Y는 가로 300, 세로 200 이상 띄우세요. 시작 노드는 Kind=0, A=시점 번호입니다. 단자는 0부터 f 실행, n 숫자, b 논리, s 문자열입니다. 조건 분기 출력은 0 참, 1 거짓입니다. 상수와 이름 선택 번호, 입력 0은 A, 소수 상수는 Real, 참 · 거짓은 A에 1 또는 0, 입력 1은 B, 대사는 Line입니다. 조회·변경은 선택한 mask를 더해 Mask에 넣고 변경값은 Values에 입력 번호별로 넣습니다.",
            example=new{sample.Units,sample.Wires},
            nodes=FlowGraph.MenuEntries.Where(p=>sample.Available(p.Key)).Select(p=>{
                var unit=new FlowUnit(1,p.Key,0,0);
                return new{Kind=(int)p.Key,p.Value.Group,p.Value.Name,p.Value.Inputs,p.Value.Outputs,
                    inputs=Enumerable.Range(0,p.Value.Inputs.Length).Select(unit.InputLabel),
                    fields=unit.Choices?.Select((kind,i)=>
                        new{pin=unit.Changes?i+1:i,mask=1<<i,name=unit.FieldName(i),kind})
                        .Where(f=>sample.Available(f.kind)).Select(f=>new{f.pin,f.mask,f.name})};
            }).ToArray()
        };
    }

    object Effects(string name,JsonElement args){
        if(name=="effect_options")return EffectOptions(args);

        string path=effectPath
            ??throw new FileNotFoundException("연결한 게임 폴더에 루아 기재 효과 모드를 설치해 주세요.");
        var file=new ModText(path);
        string source=
            file.Original??throw new FileNotFoundException("게임 폴더에 루아 기재 효과 모드를 설치해 주세요.");
        string revision=Digest(new{path,source});
        var graphs=EffectGraph.Read(source).ToDictionary(g=>g.Id);
        if(name=="effect_list")
            return new{revision,effects=graphs.Values.Select(g=>new{id=g.Id,name=g.Name,description=g.Description})};

        string? id=Str(args,"id");
        var old=id==null?null
            :(graphs.GetValueOrDefault(id)??throw new ArgumentException("노드 효과 목록에서 번호를 확인하세요."));
        if(name=="effect_read"){
            var graph=FlowGraph.From(old);
            return new{revision,id,name=old!.Name,description=old.Description,flow=new{graph.Units,graph.Wires},
                code=old.Code()};
        }

        Require(revision==Str(args,"revision"),"효과 파일이 변경되었습니다. 목록을 다시 읽어 주세요.");
        string title=Str(args,"name")!.Trim(),description=Str(args,"description")!.Trim();
        Require(title.Length>0&&description.Length>0,"효과 이름과 설명을 모두 입력하세요.");
        var flow=args.GetProperty("flow").Deserialize<FlowGraph>(Strict)!;
        Require(flow.Units!=null&&flow.Wires!=null&&flow.Units.All(u=>u!=null&&u.Values!=null&&u.Id<int.MaxValue)
            &&flow.Wires.All(w=>w!=null),"노드와 연결 정보를 확인하세요.");
        flow.Validate();

        id??="s8.lua-effect.wind-"+Digest(new{revision,title,description,flow})[..32].ToLowerInvariant();
        var graphToSave=new EffectGraph(id,title,0,0,[]){Description=description,Flow=flow};
        string next=graphToSave.Merge(source);
        Require(next!=source,"변경한 효과 내용이 없습니다.");

        string token=Digest(new{operation=name,revision,next});
        bool applied=Confirmed(args,token);
        if(applied)file.Write(next);

        return new{applied,token,id,created=old==null,before=old?.Code(),after=graphToSave.Code(),
            backup=applied?path+".wind.bak":null};
    }
}
