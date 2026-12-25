using System.IO.Compression;
using System.Buffers.Binary;
namespace Wind;

static class Codec
{
    public static void Require(bool ok,string message){if(!ok)throw new InvalidDataException(message);}
    public static int I(byte[] b,int i)=>BinaryPrimitives.ReadInt32LittleEndian(b.AsSpan(i));
    public static int U(byte[] b,int i)=>BinaryPrimitives.ReadUInt16LittleEndian(b.AsSpan(i));
    public static void Put(byte[] b,int i,int v)=>BinaryPrimitives.WriteInt32LittleEndian(b.AsSpan(i),v);

    public static byte[] Inflate(ReadOnlySpan<byte> bytes,int size){
        Require(size>=0 && size<=128*1024*1024,"복원 크기가 지원 범위를 벗어났습니다.");
        using var src=new MemoryStream(bytes.ToArray());
        using var z=new ZLibStream(src,CompressionMode.Decompress);
        byte[] dst=new byte[size];
        z.ReadExactly(dst);
        Require(z.ReadByte()==-1,"압축 길이가 맞지 않습니다.");

        return dst;
    }

    public static byte[] Zip(byte[] bytes){
        using var dst=new MemoryStream();
        using(var z=new ZLibStream(dst,CompressionLevel.SmallestSize,true))z.Write(bytes);
        return dst.ToArray();
    }

    internal static int Key(byte[] body,bool slot){
        long mod=slot?0x59c2af8d:0x5ee245c5;
        long sum=0;
        foreach(byte x in body)sum+=x;
        sum%=mod;
        long square=sum*sum%mod,fourth=square*square%mod;

        return (int)((slot?fourth:fourth*square%mod)*sum%mod);
    }

    public static byte[] Payload(Document d,bool slot){
        var src=d.Original;
        int header=slot?476:20,key=slot?435:8;
        Require(src.Length>header && (slot || I(src,4)==unchecked((int)0xcccccccd)),"지원하지 않는 PK 파일입니다.");
        var body=Inflate(src.AsSpan(header),I(src,header-4));
        Require(I(src,key)==Key(body,slot),"원작 파일의 본문 검증값이 맞지 않습니다.");

        d.Encode=()=>{
            var result=src[..header];
            Put(result,key,Key(body,slot));
            Put(result,header-4,body.Length);

            return [..result,..Zip(body)];
        };

        return body;
    }

    public static void Number(Page p,byte[] b,string path,string name,int at,int width=1,int max=-1,int min=0,
        int twin=0){
        // 하한이 음수인 두 바이트 칸은 부호 있는 값이다. twin 은 같은 값을 함께 적는 칸까지의 거리다.
        int current=width switch{1=>b[at],2=>min<0?(short)U(b,at):U(b,at),4=>I(b,at),_=>throw new ArgumentException()};
        if(max<0 && min>=0)max=width switch{1=>255,2=>65535,_=>int.MaxValue};
        string hint=$"{min} ~ {max:N0}";
        p.Rows.Add(new(path,name,current.ToString(),hint,
            v=>Require(int.TryParse(v,out var n) && n>=min && n<=max,hint+" 사이의 정수를 입력하세요."),
            v=>{
                int n=int.Parse(v);
                if(width==1){
                    b[at]=(byte)n;
                    b[at+twin]=(byte)n;
                }
                else if(width==2)BinaryPrimitives.WriteUInt16LittleEndian(b.AsSpan(at),(ushort)n);
                else Put(b,at,n);
            }));
    }
}

sealed partial class Workspace
{
    readonly Dictionary<int,string> cityNames=new(),officers=new();
    string City(int i)=>$"{i:D2}  "+cityNames.GetValueOrDefault(i,"도시");
    string Officer(int i)=>$"{i:D4}  "+officers.GetValueOrDefault(i,"무장");

    public void ReadSave(string path){
        var d=Slot=Add(path);
        SavePath=path;
        var b=Payload(d,true);
        int count=I(b,32),end=36+224*count;
        Require(I(b,28)==3 && count is 52 or 66 or 68 && I(b,end)==4 && I(b,end+4)==101,
            "도시 표 구조가 다릅니다. 지원하는 도시 수는 51, 65, 67입니다.");

        Page city=d.Add("도시 자원·내정","게임 세이브");
        string[] resources=["금","군량","병사","인구"], stats=["개발","상업","방어","기술"];

        for(int i=1;i<count;i++){
            int start=36+224*i;
            string label=City(i);
            for(int k=0;k<4;k++)Number(city,b,label,resources[k],start+61+k*4,4,999999,k==3?1:0);

            for(int k=0;k<4;k++){
                int cap=U(b,start+80+k*4);
                Number(city,b,label,stats[k],start+78+k*4,2,cap);
                if(k!=3 && cap>0)
                    Number(city,b,label,stats[k]+" 상한",start+80+k*4,2,9999,Math.Max(1,(int)U(b,start+78+k*4)));
            }

            Number(city,b,label,"치안",start+94,1,100);
        }

        // PK's officer directory can move with variable-length records before it.
        int offset=0;
        for(int pos=end;pos+8+1801*637+8<=b.Length;pos++){
            if(b[pos]!=22 || I(b,pos)!=22 || I(b,pos+4)!=1801)continue;

            int start=pos+8,after=start+1801*637;
            if(I(b,after)!=23 || I(b,after+4)!=8500)continue;

            var seen=new HashSet<int>();
            for(int i=1;i<=1000;i++){
                int id=U(b,start+i*637+574);
                if(id is <1 or >1000 || !seen.Add(id))break;
            }

            if(seen.Count!=1000)continue;

            Require(offset==0,"무장 표가 두 개 이상 발견됐습니다.");
            offset=start;
        }

        if(offset==0)Notes.Add("무장 표를 검증할 수 없어 도시만 표시합니다.");
        else{
            var p=d.Add("무장 능력","게임 세이브");
            for(int i=1;i<=1800;i++){
                int at=offset+i*637;
                int id=U(b,at+574);
                if(id is <1 or >5200 || b.AsSpan(at+592,5).IndexOfAnyExcept((byte)0)<0)continue;

                string label=Officer(id)+$"  / 행 {i}";
                for(int k=0;k<5;k++){
                    Number(p,b,label,Abilities[k],at+5+k,1,200,1);
                    Number(p,b,label,"기본 "+Abilities[k],at+592+k,1,100,1);
                }
            }
        }

        // Match the game's preference. Do not bind an unrelated legacy file
        // just because its filename shares a slot number.
        string selected=path+".s8mods.bin";
        if(!File.Exists(selected)){
            Absent.Add(selected);
            selected=path+".s8mods";
        }

        if(File.Exists(selected))ReadState(State=Add(selected),d.Original);
        else {
            Absent.Add(selected);
            Notes.Add("연결된 .s8mods 저장 파일 없음");
        }

        if(File.Exists(path+".cities.bin"))ReadCities(Add(path+".cities.bin"),count);
        else{
            Absent.Add(path+".cities.bin");
            Notes.Add("연결된 .cities.bin 없음");
        }
    }

    void ReadState(Document d,byte[] game){
        var bytes=d.Original;
        Require(bytes.Length>=76 && bytes.Length<=76+2097152+64 && I(bytes,0)==0x3153384D &&
            I(bytes,4) is 1 or 2 && I(bytes,8) is >=0 and <=1048576,"모드 세이브의 형식이나 크기가 맞지 않습니다.");
        Require(bytes.AsSpan(12,32).SequenceEqual(SHA256.HashData(game)),
            "슬롯과 모드 세이브의 검증값이 다릅니다. 같은 시점에 저장한 파일로 열어 주세요.");
        Require(bytes.AsSpan(44,32).SequenceEqual(SHA256.HashData(bytes.AsSpan(76))),"모드 세이브가 손상됐습니다.");

        bool zipped=I(bytes,4)==2;
        var raw=zipped?Inflate(bytes.AsSpan(76),I(bytes,8)):bytes[76..];
        Require(raw.Length==I(bytes,8),"모드 저장 크기가 다릅니다.");
        if(raw.Length==0)return;

        using var json=JsonDocument.Parse(raw);
        Require(json.RootElement.GetProperty("Version").GetInt32()==1 &&
            json.RootElement.GetProperty("Values").ValueKind==JsonValueKind.Object,"지원하지 않는 모드 세이브입니다.");
        var build=ParseText(d,raw,null);

        d.Encode=()=>{
            var next=build();
            Require(next.Length<=1048576,"모드 저장 크기 한도 1 MiB를 초과합니다.");
            byte[] head=bytes[..76],packed=zipped?Zip(next):next;
            Put(head,8,next.Length);
            SHA256.HashData(packed).CopyTo(head,44);

            return [..head,..packed];
        };
    }

    void ReadCities(Document d,int count){
        bool packed=d.Original.AsSpan().StartsWith(CityCodec.Magic);
        var b=packed?CityCodec.Unpack(d.Original):(byte[])d.Original.Clone();
        Require(b.Length>=16 && b.AsSpan(0,8).SequenceEqual("S8CITY01"u8) && I(b,8)==4096 && I(b,12)==6 &&
            b.Length>=4118,"추가 도시 저장 형식을 확인할 수 없습니다.");
        d.Encode=()=>packed?CityCodec.Pack(b):b;

        var p=d.Add("외출·첩보","도시 세이브");
        for(int i=52;i<count;i++)Number(p,b,City(i),"첩보 잔여 기간",16+255*16+i-52);
        if(b.Length==4118)return;

        Require(b.Length>=4126,"외출 기록이 잘렸습니다.");
        double value=BitConverter.ToDouble(b,4118);
        Require(value>=0 && value<24,"외출 누적 거리가 범위를 벗어났습니다.");
        p.Rows.Add(new("외출","이월 거리",value.ToString("R",CultureInfo.InvariantCulture),"0 이상 24 미만",
            v=>Require(double.TryParse(v,NumberStyles.Float,CultureInfo.InvariantCulture,out var n)&&n>=0&&n<24,
                "0 이상 24 미만의 수를 입력하세요."),
            v=>BitConverter.TryWriteBytes(b.AsSpan(4118),double.Parse(v,CultureInfo.InvariantCulture))));
        // Spy assignments, night dates, travel and dawn records form linked
        // state machines. Preserve their entire tail without exposing fields.
    }
}
