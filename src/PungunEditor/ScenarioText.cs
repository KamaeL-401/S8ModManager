namespace Wind;

// 시나리오 이름(data_msg)과 설명(GameMsg)이 든 글 파일. 고른 칸만 바꾸고 나머지는 원본 바이트를 그대로 옮긴다.
internal static class ScenarioText
{
    internal const int Names=15388,Descriptions=215;
    static readonly byte[] blank=[7,7,1,7,7,2,5,5,5];
    // 이름과 설명이 모두 비어 있어 유저 시나리오가 쓸 수 있는 번호.
    internal static readonly int[] Slots=[60,62,..Enumerable.Range(82,68)];

    static (byte[] Raw,int Chunk) Unpack(byte[] file)
    {
        Require(file.Length>=16 && I(file,0)==0x31707a,"글 파일 형식이 다릅니다.");
        int total=I(file,4),chunk=I(file,8),count=I(file,12);
        Require(total is >0 and <=134217728 && chunk>0 && count==(total-1)/chunk+1 && count<=(file.Length-16)/4,
            "글 파일 머리 정보가 다릅니다.");
        var raw=new byte[total];
        int at=16+4*count+2047&~2047;

        for(int i=0;i<count;i++)
        {
            int length=I(file,at);
            Inflate(file.AsSpan(at+4,length),Math.Min(chunk,total-i*chunk)).CopyTo(raw,i*chunk);
            at=at+4+length+127&~127;
        }

        return (raw,chunk);
    }

    static byte[] Pack(byte[] raw,int chunk)
    {
        byte[][] parts=[..raw.Chunk(chunk).AsParallel().AsOrdered().Select(Zip)];
        using var output=new MemoryStream();
        using var writer=new BinaryWriter(output);
        writer.Write(0x31707a);
        writer.Write(raw.Length);
        writer.Write(chunk);
        writer.Write(parts.Length);
        foreach(var part in parts)writer.Write(part.Length+4);

        void Align(int size){while(output.Position%size!=0)writer.Write((byte)0);}
        Align(2048);

        foreach(var part in parts)
        {
            writer.Write(part.Length);
            writer.Write(part);
            Align(128);
        }

        return output.ToArray();
    }

    internal static byte[] SetNames(byte[] file,IReadOnlyDictionary<int,string> changes)
    {
        var (raw,chunk)=Unpack(file);
        int head=I(raw,4),groups=I(raw,12),first=head+I(raw,16),size=I(raw,20),table=first+I(raw,first+16),
            count=U(raw,first+8);
        Require(U(raw,first+10)==4 && I(raw,first+16)==24,"이름 파일의 묶음 구조가 다릅니다.");
        int End(int i)=>i+1==count?first+size:table+I(raw,table+4*i+4);
        using var body=new MemoryStream();

        var index=new byte[4*count];
        for(int i=0;i<count;i++)
        {
            Put(index,4*i,4*count+(int)body.Length);
            int start=table+I(raw,table+4*i);
            if(changes.TryGetValue(i,out string? text))
            {
                body.Write(Encoding.Unicode.GetBytes(text));
                body.Write(new byte[4]);
            }
            else body.Write(raw,start,End(i)-start);
        }

        byte[] group=[..raw.AsSpan(first,24),..index,..body.ToArray()];
        Put(group,4,I(raw,first+4)+group.Length-size);
        int grown=(group.Length+3&~3)-(size+3&~3);
        Require(groups==1 || head+I(raw,24)==(first+size+3&~3),"이름 파일의 묶음 간격이 다릅니다.");
        byte[] next=[..raw.AsSpan(0,first),..group,..new byte[(group.Length+3&~3)-group.Length],
            ..raw.AsSpan(Math.Min(raw.Length,first+size+3&~3))];
        Put(next,20,group.Length);
        for(int i=1;i<groups;i++)Put(next,16+8*i,I(raw,16+8*i)+grown);
        Put(next,8,next.Length-head);

        return Pack(next,chunk);
    }

    internal static byte[] SetDescriptions(byte[] file,IReadOnlyDictionary<int,string> changes)
    {
        var (raw,chunk)=Unpack(file);
        int groups=I(raw,0);
        Require(groups>Descriptions,"설명 파일의 묶음 수가 다릅니다.");
        using var output=new MemoryStream();
        output.Write(new byte[4+8*groups]);

        var head=new byte[4+8*groups];
        Put(head,0,groups);

        for(int i=0;i<groups;i++)
        {
            while(output.Length%4!=0)output.WriteByte(0);
            byte[] group=raw.AsSpan(I(raw,4+8*i),I(raw,8+8*i)).ToArray();
            if(i==Descriptions)group=Replace(group,changes);
            Put(head,4+8*i,(int)output.Length);
            Put(head,8+8*i,group.Length);
            output.Write(group);
        }

        byte[] next=output.ToArray();
        head.CopyTo(next,0);
        return Pack(next,chunk);
    }

    static byte[] Replace(byte[] group,IReadOnlyDictionary<int,string> changes)
    {
        int count=I(group,0),at=4+4*count;
        var head=new byte[at];
        Put(head,0,count);
        using var body=new MemoryStream();

        for(int i=0;i<count;i++)
        {
            int start=I(group,4+4*i),end=i+1<count?I(group,8+4*i):group.Length;
            Put(head,4+4*i,at+(int)body.Length);
            body.Write(changes.TryGetValue(i-1,out string? text)?Markup(text):group[start..end]);
        }

        return [..head,..body.ToArray()];
    }

    internal static string Description(byte[] file,int number)
    {
        var (raw,_)=Unpack(file);
        int at=I(raw,4+8*Descriptions),count=I(raw,at),i=number+1;
        if(i>=count)return "";

        int start=I(raw,at+4+4*i),end=i+1<count?I(raw,at+8+4*i):I(raw,8+8*Descriptions);
        return Plain(raw.AsSpan(at+start,end-start));
    }

    // {인물}, [지명], ■번호는 게임 설명 칸의 색 기호로 바뀐다.
    static readonly System.Text.RegularExpressions.Regex marks=new(@"\{([^{}\[\n]+)\}|\[([^{}\[\]\n]+)\]|■(\d{1,3})");
    internal static string Visible(string text)=>
        marks.Replace(text,m=>m.Groups[1].Success?m.Groups[1].Value:m.Groups[2].Success?m.Groups[2].Value:"■");

    internal static byte[] Markup(string text)
    {
        if(text.Length==0)return blank;

        using var output=new MemoryStream();
        bool colored=false;

        void Run(string part,byte[] color)
        {
            if(part.Length==0)return;

            if(colored)output.Write([0x1B,(byte)'C',(byte)'Z']);
            output.Write(color);
            output.Write([7,7,1]);
            output.Write(Encoding.Unicode.GetBytes(part));
            output.Write([7,7,2]);
            colored=color.Length>0;
        }

        var found=marks.Matches(text);
        if(found.Count>0 && char.IsAsciiDigit(Visible(text)[0]))output.Write([0x1B,(byte)'H']);
        int at=0;

        foreach(System.Text.RegularExpressions.Match m in found)
        {
            if(m.Groups[3].Success && int.Parse(m.Groups[3].Value) is <1 or >155)continue;

            Run(text[at..m.Index],[]);
            if(m.Groups[1].Success)Run(m.Groups[1].Value,[0x1B,(byte)'C',(byte)'J',0x1B,(byte)'E',(byte)'K']);
            else if(m.Groups[2].Success)Run(m.Groups[2].Value,[0x1B,(byte)'C',(byte)'L',0x1B,(byte)'E',(byte)'M']);
            else Run("■",[0x1B,(byte)'C',(byte)(0x64+int.Parse(m.Groups[3].Value))]);
            at=m.Index+m.Length;
        }

        Run(text[at..],[]);
        output.Write([5,5,5]);
        return output.ToArray();
    }

    static string Plain(ReadOnlySpan<byte> b)
    {
        var output=new StringBuilder();
        int color=0;

        for(int i=0;i+2<b.Length;)
        {
            if(b[i]==0x1B)
            {
                if(b[i+1]=='C')color=b[i+2]=='Z'?0:b[i+2];
                i+=b[i+1]=='H'?2:3;
            }
            else if(b[i]==7 && b[i+1]==7 && b[i+2]==1)
            {
                int end=i+3;
                while(end+2<b.Length && !(b[end]==7 && b[end+1]==7 && b[end+2]==2))end+=2;
                string part=Encoding.Unicode.GetString(b[(i+3)..end]);
                output.Append(color switch{'J'=>"{"+part+"}",'L'=>"["+part+"]",
                    >0x64 when part.StartsWith('■')=>$"■{color-0x64}{part[1..]}",_=>part});
                i=end+3;
            }
            else i++;
        }

        return output.ToString();
    }
}
