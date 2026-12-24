using System.Buffers.Binary;

namespace Wind;

internal enum ScenarioTable{City,Diplomacy,Enemy,Force,Item,League,Conflict,Marriage,Officer,Bond,Recommend}

// 원작과 유저 시나리오 파일. 메뉴 정보 100칸 뒤에 압축한 본문이 있고, 본문은 줄 수가 정해진 표 11개다.
// 형식은 「8리 유저시나리오 생성기 1.2」의 공개 소스와 대조했다.
internal sealed class ScenarioFile
{
    internal const int InfoCount=100,InfoSize=102;
    const int Start=12,Body=Start+InfoCount*InfoSize+8;
    static readonly int[] sizes=[41,10,8,6,7,22,32,8,17,32,7],counts=[2000,500,200,1000,1001,5,300,100,8500,1200,1000];

    readonly byte[] source,clean;
    readonly int[] offsets=new int[sizes.Length];
    internal byte[] Data {get;private set;}
    internal byte[][] Info {get;}

    internal ScenarioFile(byte[] file)
    {
        source=file;
        Require(file.Length>Body,"시나리오 파일이 너무 짧습니다.");
        try{Data=Inflate(file.AsSpan(Body),I(file,Body-4));}
        catch(Exception e)when(e is InvalidDataException or EndOfStreamException){throw new InvalidDataException("시나리오 본문을 풀 수 없습니다. 암호화된 추가 콘텐츠이거나 손상된 파일입니다.",e);}
        Require(I(file,8)==Key(Data,false),"시나리오 본문의 검증값이 맞지 않습니다.");
        Info=[..Enumerable.Range(0,InfoCount).Select(i=>file.AsSpan(Start+i*InfoSize,InfoSize).ToArray())];
        int at=4;
        for(int i=0;i<sizes.Length;i++)
        {
            Require(at+4<=Data.Length && I(Data,at)==counts[i],"시나리오 본문의 표 구조가 다릅니다.");
            offsets[i]=at+4;
            at+=4+counts[i]*sizes[i];
            Require(at+4<=Data.Length && I(Data,at)==i,"시나리오 본문의 표 경계가 다릅니다.");
            at+=4;
        }
        clean=(byte[])Data.Clone();
    }

    internal static int Count(ScenarioTable table)=>counts[(int)table];
    internal static int Size(ScenarioTable table)=>sizes[(int)table];
    internal Span<byte> Row(ScenarioTable table,int index)=>Data.AsSpan(offsets[(int)table]+index*Size(table),Size(table));
    internal ReadOnlySpan<byte> CleanRow(ScenarioTable table,int index)=>clean.AsSpan(offsets[(int)table]+index*Size(table),Size(table));
    internal Span<byte> All(ScenarioTable table)=>Data.AsSpan(offsets[(int)table],Count(table)*Size(table));
    internal byte[] Snapshot()=>(byte[])Data.Clone();
    internal void Restore(byte[] body)=>Data=(byte[])body.Clone();
    internal bool Changed=>!Data.AsSpan().SequenceEqual(clean);

    internal byte[] Encode()
    {
        // 본문이 그대로면 압축도 원본 것을 쓴다.
        byte[] head=source[..Body];
        for(int i=0;i<InfoCount;i++)Info[i].CopyTo(head,Start+i*InfoSize);
        if(!Changed)return [..head,..source.AsSpan(Body)];
        Put(head,8,Key(Data,false));
        Put(head,Body-4,Data.Length);
        return [..head,..Zip(Data)];
    }

    // 메뉴에 나오는 칸. 꺼 둔 유저 시나리오는 이름 번호가 0이므로 번호와 시대로 찾는다.
    internal int MainSlot()
    {
        int found=Array.FindIndex(Info,b=>Valid(b) && U(b,7)!=0);
        return found>=0?found:Array.FindIndex(Info,Valid);
    }
    internal static bool Valid(byte[] b)=>I(b,0) is >0 and <1000000 && b[14] is >=1 and <=9;

    // 유저 시나리오는 안 쓰는 메뉴 칸에 이름과 설명을 넣어 파일 하나로 주고받는다.
    // 그 뒤에는 유저 시나리오 모드가 읽는 의형제, 능력치 기록이 이어지므로 모르는 부분도 그대로 옮긴다.
    const int TextAt=16,TextSize=InfoSize-TextAt;
    static ReadOnlySpan<byte> Magic=>"S8RU"u8;
    static bool IsText(byte[] b)=>b.AsSpan(TextAt,4).SequenceEqual(Magic) && U(b,7)==0 && b[14]==0;
    internal sealed record Story(string Name,string Description,byte[] Rest);

    internal Story? Text
    {
        get{
            int first=Array.FindIndex(Info,IsText);
            if(first<0)return null;
            byte[] all=[..Info.Skip(first).SelectMany(b=>b.Skip(TextAt))];
            int length=6+U(all,4);
            if(length+4>all.Length || (uint)I(all,length)!=Crc(all.AsSpan(0,length)))return null;
            int name=U(all,7);
            if(11+name>length)return null;
            int description=U(all,9+name);
            if(11+name+description>length)return null;
            return new(Encoding.Unicode.GetString(all,9,name),Encoding.Unicode.GetString(all,11+name,description),all[(11+name+description)..length]);
        }
        set{
            byte[] name=Encoding.Unicode.GetBytes(value!.Name),description=Encoding.Unicode.GetBytes(value.Description);
            byte[] body=[1,..Short(name.Length),..name,..Short(description.Length),..description,..value.Rest];
            byte[] all=[..Magic,..Short(body.Length),..body];
            var sum=new byte[4];
            Put(sum,0,(int)Crc(all));
            all=[..all,..sum];
            int first=InfoCount-(all.Length+TextSize-1)/TextSize,main=MainSlot();
            for(int i=0;i<InfoCount;i++)if(i!=main && Info[i].AsSpan(TextAt,4).SequenceEqual(Magic) && IsText(Info[i]))
                for(int k=i;k<InfoCount;k++)Info[k]=Empty();
            Require(first>main,"이름과 설명을 넣을 빈칸이 부족합니다. 설명을 줄이세요.");
            for(int i=first;i<InfoCount;i++)
            {
                Require((I(Info[i],0) is <=0 or >=1000000) && U(Info[i],7)==0 && Info[i][14]==0,"이름과 설명을 넣을 칸을 이미 쓰고 있습니다.");
                Info[i].AsSpan(TextAt).Clear();
                var part=all.AsSpan((i-first)*TextSize);
                part[..Math.Min(TextSize,part.Length)].CopyTo(Info[i].AsSpan(TextAt));
            }
        }
    }
    internal static byte[] Empty()
    {
        var b=new byte[InfoSize];
        b[9]=5;b[10]=4;
        foreach(int at in new[]{74,84,94})Word(b,at,0xFFFF);
        return b;
    }
    static byte[] Short(int value)=>[(byte)value,(byte)(value>>8)];
    internal static void Word(Span<byte> b,int at,int value)=>BinaryPrimitives.WriteUInt16LittleEndian(b[at..],(ushort)value);
    static uint Crc(ReadOnlySpan<byte> bytes)
    {
        uint crc=0xFFFFFFFF;
        foreach(byte b in bytes)
        {
            crc^=b;
            for(int i=0;i<8;i++)crc=(crc&1)!=0?crc>>1^0xEDB88320:crc>>1;
        }
        return ~crc;
    }
}
