using System.Drawing.Drawing2D;
using System.Drawing.Imaging;

namespace Wind;

// 원작 장수의 이름과 작은 초상화. 장수를 다루는 노드를 처음 쓸 때 읽는다.
sealed class OfficerFaces(string game) : IDisposable
{
    const int Side=96;
    readonly Dictionary<int,Bitmap?> images=[];
    readonly Dictionary<int,int> portraits=[];
    Dictionary<int,string>? names;
    SceneAssets? assets;

    // 게임 자료를 읽지 못하면 비어 있고, 노드는 번호를 직접 받는다.
    public IReadOnlyDictionary<int,string> Names=>names??=Load();
    public string Label(int id)=>Names.GetValueOrDefault(id,id==0?"선택":$"번호 {id}");

    Dictionary<int,string> Load(){
        string path=Path.Combine(game,"0010_PK","fixdata.bin");
        if(!File.Exists(path))return [];

        try{
            var book=new OfficerBook(path);
            assets=new SceneAssets(game);
            foreach(int id in book.Ids)portraits[id]=book.Get(id,OfficerBook.Portrait);

            return book.Ids.ToDictionary(id=>id,book.NameOf);
        }catch(Exception e)when(e is IOException or InvalidDataException or UnauthorizedAccessException
            or ArgumentException or IndexOutOfRangeException){
            System.Diagnostics.Trace.WriteLine(e.Message);
            return [];
        }
    }

    public Bitmap? Portrait(int id){
        if(!Names.ContainsKey(id))return null;

        int face=portraits[id];
        if(images.TryGetValue(face,out var known))return known;

        Bitmap? small=null;
        try{
            using var full=assets!.Load($"face{face:D4}");
            if(full!=null){
                small=new Bitmap(Side,Side,PixelFormat.Format32bppPArgb);
                using var g=Graphics.FromImage(small);
                g.InterpolationMode=InterpolationMode.HighQualityBicubic;

                // 상반신 그림에서 얼굴이 있는 위쪽 가운데만 쓴다.
                float size=full.Width*.62f;
                g.DrawImage(full,new Rectangle(0,0,Side,Side),new RectangleF(full.Width*.2f,0,size,size),
                    GraphicsUnit.Pixel);
            }
        }catch(Exception e)when(e is IOException or InvalidDataException or UnauthorizedAccessException
            or ArgumentException or IndexOutOfRangeException){
            System.Diagnostics.Trace.WriteLine(e.Message);
        }

        return images[face]=small;
    }

    public void Dispose(){
        foreach(var image in images.Values)image?.Dispose();
        images.Clear();
    }
}
