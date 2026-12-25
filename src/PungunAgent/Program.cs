using System.Text;
using System.Text.Json;
using Wind;

namespace PungunAgent;

static class Program
{
    static readonly JsonSerializerOptions Json=new(){
        Encoder=System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping,
        AllowDuplicateProperties=false,MaxDepth=32
    };

    static string Encode(object obj)=>JsonSerializer.Serialize(obj,Json);
    static JsonElement Parse(string text)=>JsonSerializer.Deserialize<JsonElement>(text,Json);
    internal static readonly JsonElement Empty=Parse("{}");

    [STAThread]
    static int Main(string[] args){
        Console.InputEncoding=Console.OutputEncoding=new UTF8Encoding(false);
        try{
            var words=new Queue<string>(args);
            string? mod=null,saves=null;
            bool writes=false;

            while(words.TryPeek(out var option) && option.StartsWith("--") && option!="--help"){
                switch(words.Dequeue()){
                    case "--mod":mod=words.Dequeue();break;
                    case "--saves":saves=Path.GetFullPath(words.Dequeue());break;
                    case "--allow-write":writes=true;break;
                    default:throw new ArgumentException($"지원하지 않는 옵션 {option}");
                }
            }

            var command=words.Count>0?words.Dequeue():"help";
            if(command is "help" or "--help" or "tools"){
                Console.WriteLine(
                    Encode(new{usage=
                        "PungunAgent [--mod DIR] [--saves DIR] [--allow-write] mcp | TOOL [JSON or - for UTF-8 stdin]",
                    tools=Catalog.List()}));
                return 0;
            }

            var path=(mod==null?Editor.Detect():Editor.FindMod(mod)??Editor.TraitRoot(mod))
                ??throw new ArgumentException("풍운 또는 기재 모드가 설치된 게임 폴더를 지정하세요.");
            var api=new Agent(path,saves,writes);
            if(command=="mcp" && words.Count==0){
                Serve(api);
                return 0;
            }

            if(words.Count>1)throw new ArgumentException("명령 인수는 JSON 객체 하나만 사용하세요.");

            string payload=words.Count>0?words.Dequeue():"{}";
            var result=api.Call(command,Parse(payload=="-"?Console.In.ReadToEnd():payload));
            Console.WriteLine(Encode(result));

            return 0;
        }catch(Exception e){
            Console.Error.WriteLine(Encode(new{error=e.Message}));
            return 1;
        }
    }

    static void Serve(Agent api){
        string[] versions=["2025-11-25","2025-06-18","2025-03-26","2024-11-05"];
        bool initialized=false;
        string? line;

        while((line=Console.ReadLine())!=null){
            object? id=null;
            void Error(int code,string message)=>
                Console.WriteLine(Encode(new{jsonrpc="2.0",id,error=new{code,message}}));
            JsonElement msg;

            try{msg=Parse(line);}
            catch(JsonException){
                Error(-32700,"Parse error");
                continue;
            }

            try{
                if(msg.ValueKind!=JsonValueKind.Object || !msg.TryGetProperty("jsonrpc",out var rpc) ||
                    !rpc.ValueEquals("2.0") ||
                    !msg.TryGetProperty("method",out var method) || method.ValueKind!=JsonValueKind.String){
                    Error(-32600,"Invalid request");
                    continue;
                }

                if(!msg.TryGetProperty("id",out var requestId))continue;

                if(requestId.ValueKind is not (JsonValueKind.Number or JsonValueKind.String)){
                    Error(-32600,"Invalid id");
                    continue;
                }

                id=requestId;
                var p=msg.TryGetProperty("params",out var value)?value:Empty;
                var name=method.GetString();
                object result;

                if(name=="initialize"){
                    var asked=p.GetProperty("protocolVersion").GetString();
                    result=new{protocolVersion=versions.Contains(asked)?asked:versions[0],
                        capabilities=new{tools=new{listChanged=false}},
                        serverInfo=new{name="pungun-editor",
                            version=typeof(Program).Assembly.GetName().Version!.ToString(3)},
                        instructions="먼저 status를 호출하세요. 기재 효과는 effect_list, effect_options, 기존 효과는 effect_read로 확인하고 effect_write로 노드를 작성하세요. 장수는 officer_options와 officer_read, 시나리오는 scenario_list와 scenario_options로 항목을 확인하세요. 수정은 변경안을 검토하고 사용자가 허용한 경우에만 confirm 값과 함께 다시 호출합니다."};

                    initialized=true;
                }else if(name=="ping")result=new{};
                else if(!initialized){
                    Error(-32002,"Initialize first");
                    continue;
                }
                else if(name=="tools/list")result=new{tools=Catalog.List()};
                else if(name=="tools/call"){
                    var tool=p.GetProperty("name").GetString()!;
                    if(!Catalog.Tools.ContainsKey(tool)){
                        Error(-32602,"Unknown tool");
                        continue;
                    }

                    var input=p.TryGetProperty("arguments",out var a)?a:Empty;
                    try{
                        var response=api.Call(tool,input);
                        var content=new List<object>();
                        if(response is ImageReply image){
                            content.Add(new{type="text",text=image.source});
                            content.Add(new{type="image",mimeType="image/png",data=image.png});
                        }else content.Add(new{type="text",text=Encode(response)});

                        result=new{content,isError=false};
                    }catch(Exception ex){result=new{content=new[]{new{type="text",text=ex.Message}},isError=true};}
                }else{
                    Error(-32601,"Method not found");
                    continue;
                }
                Console.WriteLine(Encode(new{jsonrpc="2.0",id,result}));
            }catch(Exception e){Error(-32602,e.Message);}
        }
    }
}

record ImageReply(string source,byte[] png);
