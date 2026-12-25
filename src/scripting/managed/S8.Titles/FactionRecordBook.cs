using System.IO.Compression;
using System.Text.Json;

namespace S8.Soul;

internal sealed record FactionEntry(int Id,int Date,string Name,string Kind,string Text,bool Closed=false,
    ushort? Witness=null)
{
    internal string When=>Date==0 ? "시기 미상" : $"{(Date-1)/12}년 {(Date-1)%12+1}월";

    internal bool VisibleTo(ushort hero) => Kind switch
    {
        "결성" or "해산" or "수장 교체" or "분열" or "독립" or "흡수 합병" or
        "연합 결성" or "연합 종료" or "후계 분열" => true,
        // 구판에서도 이 다섯 사건은 주인공이 직접 선택한 경우에만 기록됐다.
        "밀서" or "밀회" or "고변" or "배신" or "화해" when Witness is null => true,
        _ => hero!=0 && Witness==hero
    };
}

// 사당은 압축된 평정 장부에서 연대기만 읽는다. 해산한 일파도 첫 기록의 번호로 찾는다.
internal sealed record FactionRecordBook(FactionEntry[]? Chronicle)
{
    internal static FactionEntry[] Entries(byte[]? packed)
    {
        if (packed==null) return [];

        using var zip=new BrotliStream(new MemoryStream(packed),CompressionMode.Decompress);
        var entries=JsonSerializer.Deserialize<FactionRecordBook>(zip)?.Chronicle;
        if (entries==null) return [];
        if (entries.Any(e=>e is not { Id:>0,Date:>=0,Name.Length:>0,Kind.Length:>0,Text.Length:>0 }))
            throw new InvalidDataException("파벌 연대기 항목이 올바르지 않습니다.");

        return entries;
    }

    internal static FactionEntry[][] Read(byte[]? packed) =>
        Entries(packed).Reverse().GroupBy(e=>e.Id).Select(g=>g.ToArray()).OrderBy(g=>g[0].Closed).ToArray();
}
