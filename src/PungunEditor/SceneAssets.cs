using System.Buffers.Binary;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;

namespace Wind;

sealed partial class Workspace
{
    readonly Dictionary<int,int> faces=new();
    internal int? FaceId(int id)=>faces.TryGetValue(id,out int value)?value:null;
    internal string OfficerLabel(int id)=>officers.GetValueOrDefault(id,$"장수 {id}");
    internal string CityLabel(int id)=>id==0?"모든 도시":cityNames.GetValueOrDefault(id,$"도시 {id}");
    internal string[] CastList()=>
        faces.Keys.Order().Where(i=>!string.IsNullOrWhiteSpace(OfficerLabel(i))).Select(Officer).ToArray();
}

// Read the installed Korean PK archives directly. No native host, game process or extracted files.
sealed partial class SceneAssets
{
    readonly Dictionary<string,uint> textures=new();
    readonly Dictionary<uint,(string File,int Offset)> records=new();
    readonly string root;
#if EDITOR_TESTS
    internal IEnumerable<string> TextureKeys=>textures.Keys.Where(k=>!k.EndsWith("-info"));
#endif
    public SceneAssets(string game){
        root=Path.Combine(game,"0002");
        foreach(var (file,prefix) in new[]{("EventBGTexture","texture_stl_event_bg_"),
            ("CharaUniqueOtomoTexture","texture_chara_unique_otomo_"),
            ("CharaUniqueOtomo_PK","texture_chara_unique_otomo_pk_")}){
            var path=Path.Combine(root,file+".fdata.info");
            if(!File.Exists(path))continue;

            foreach(string line in File.ReadLines(path)){
                var parts=line.Split(',',4);
                if(parts.Length<3 || !parts[2].StartsWith("R_G1T") ||
                    !uint.TryParse(parts[1],NumberStyles.HexNumber,CultureInfo.InvariantCulture,out uint hash))continue;

                int at=parts[2].LastIndexOf(prefix,StringComparison.Ordinal);
                if(at<0)continue;

                string id=parts[2][(at+prefix.Length)..].TrimEnd('］');
                textures[(file=="EventBGTexture"?"texture_stl_event_bg_":"face")+id]=hash;
            }
        }

        foreach(var file in new[]{"UITexture2K","UIGlobalTexture2K"}){
            string ui=Path.Combine(root,file+".fdata.info");
            if(!File.Exists(ui))continue;

            foreach(string line in File.ReadLines(ui)){
                var cols=line.Split(',',4);
                if(cols.Length<3 ||
                    !uint.TryParse(cols[1],NumberStyles.HexNumber,CultureInfo.InvariantCulture,out var hash))continue;

                var pair=cols[2].TrimEnd('］').Split('［');
                if(pair.Length!=2 || pair[0] is not ("R_G1T" or "R_TEXINFO"))continue;

                var key=pair[1] switch{
                    "TexturePack_Parts2K_090_engiden"=>"engiden",
                    "TexturePack_Parts2K_000_cmn"=>"common",
                    "TexturePack_Parts2K_910_map"=>"map",
                    "TexturePack_LangGlobal2K_090_engiden_txt_KR"=>"stamp",
                    "TexturePack_LangGlobal2K_000_cmn_txt_btn_dlg_KR"=>"buttons",
                    _=>null};

                if(key!=null)textures[key+(pair[0]=="R_G1T"?"":"-info")]=hash;
            }
        }

        IndexMods(game);
        if(!File.Exists(Path.Combine(root,"root.rdx")) || !File.Exists(Path.Combine(root,"root.rdb")))return;

        var needed=textures.Values.ToHashSet();
        var locations=File.ReadAllBytes(Path.Combine(root,"root.rdx"));
        Dictionary<int,string> packs=[];
        for(int p=0;p+8<=locations.Length;p+=8)
            packs[U(locations,p)]=$"0x{(uint)I(locations,p+4):x8}.fdata";

        var index=File.ReadAllBytes(Path.Combine(root,"root.rdb"));
        if(index.Length<32 || !index.AsSpan(0,8).SequenceEqual("_DRK0000"u8))return;

        for(int p=I(index,8);p>=32 && p<=index.Length-48;){
            int n=I(index,p+8);
            if(n<48 || n>index.Length-p || !index.AsSpan(p,8).SequenceEqual("IDRK0000"u8))break;

            uint key=(uint)I(index,p+36);
            if(n>=61 && needed.Contains(key) && (uint)I(index,p+40) is 0xafbec60c or 0xf20de437 && I(index,p+16)==13){
                int loc=p+n-13;
                int id=U(index,loc+10) | index[loc+12]<<16;
                if(index[loc]==1 && index[loc+1]==4 && packs.TryGetValue(id,out var file))
                    records[key]=(file,I(index,loc+2));
            }

            p+=(n+3)&~3;
        }
    }

    byte[]? Resource(string key){
        if(!textures.TryGetValue(key,out var hash))return null;
        if(!records.TryGetValue(hash,out var rec))
            return packages.TryGetValue(hash,out var package)?ReadPicture(package,hash):null;

        using var stream=File.OpenRead(Path.Combine(root,rec.File));
        stream.Position=rec.Offset;
        byte[] h=new byte[48];
        stream.ReadExactly(h);

        int size=I(h,8),stored=I(h,16),length=I(h,24);
        Require(h.AsSpan(0,8).SequenceEqual("IDRK0000"u8) && (uint)I(h,36)==hash &&
            length>56 && length<=(key=="common"?96:32)*1024*1024 && stored>0 && stored<=length+524288 &&
            (long)size>=48L+stored &&
            rec.Offset+(long)size<=stream.Length,"텍스처 레코드가 올바르지 않습니다.");
        stream.Position=rec.Offset+(long)size-stored;
        byte[] data=new byte[stored];
        stream.ReadExactly(data);

        if(stored!=length){
            var blocks=new List<Range>();
            for(int p=0;p<data.Length;){
                if(p==data.Length-2 && U(data,p)==0)break;

                int n=U(data,p);
                Require(n>0 && p+10+n<=data.Length,"배경 압축 블록 오류");
                blocks.Add(new(p+10,p+10+n));
                p+=10+n;
            }

            data=UnpackAll(data,blocks,length);
        }

        return data;
    }

    public Bitmap? Load(string key){
        if(Resource(key) is not {} bytes)return null;
        // The night pack pads the EventBG viewport with opaque black, unlike the stock alpha padding.
        return key.StartsWith("night",StringComparison.Ordinal)
            ?Decode(bytes,region:new Rectangle(0,0,1920,1080)):Decode(bytes);
    }

    // TEXINFO stores four normalized corners and the page number per 104-byte entry.
    // Only decode blocks inside the selected controls, never the whole 4096² atlas.
    public Dictionary<string,Bitmap> LoadWindows(bool decoration=false){
        var parts=LoadParts("engiden",decoration?IsDecoration:IsWindow);
        if(decoration)return parts;

        foreach(var key in new[]{"common","stamp","buttons"}){
            try{
                foreach(var pair in LoadParts(key,IsWindow))parts.Add(pair.Key,pair.Value);
            }catch(Exception e)when(e is IOException or InvalidDataException or ArgumentException
                or IndexOutOfRangeException or UnauthorizedAccessException){
                System.Diagnostics.Debug.WriteLine(e.Message);
            }
        }

        try{
            string path=Path.Combine(root,"..","scripts","chronicle-backdrop.g1t");
            if(File.Exists(path) && new FileInfo(path).Length is >56 and <=33554432){
                using var full=Decode(File.ReadAllBytes(path));
                // Downsample once for the soft focus behind native result panes.
                var blur=new Bitmap(64,36,PixelFormat.Format32bppArgb);
                using var g=Graphics.FromImage(blur);
                g.InterpolationMode=System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic;
                g.PixelOffsetMode=System.Drawing.Drawing2D.PixelOffsetMode.HighQuality;
                g.DrawImage(full,new Rectangle(0,0,blur.Width,blur.Height));
                parts.Add("backdrop",blur);
            }
        }catch(Exception e)when(e is IOException or InvalidDataException or ArgumentException
            or IndexOutOfRangeException or UnauthorizedAccessException){
            System.Diagnostics.Debug.WriteLine(e.Message);
        }

        return parts;
    }

    internal Dictionary<string,Bitmap> LoadAbility()=>LoadParts("common",AbilitySheet.IsPart);

    static bool IsDecoration(string name)=>
        name is "090_base_chapter_title" or "090_base_event_name" or "090_prt_decoration_line"
            or "090_prt_btn_story_executable_0" or "090_prt_deco_shou" or "090_prt_base_question"
        || name.StartsWith("090_prt_list_icon_0",StringComparison.Ordinal);
    static bool IsWindow(string name)=>
        name is "090_prt_frame_paper_hole" or "090_prt_talk_okuri" or "090_base_event_name"
        or "090_btn_fast_0" or "000_btn_auto_3" or "000_icon_auto_message_0" or "090_btn_skip_3" or "090_btn_skip_0"
        or "090_btn_log_0"
        or "090_base_chapter_title" or "090_prt_base_question" or "090_prt_decoration_line"
        or "090_prt_tassei_bg_5" or "090_prt_txt_tassei_0" or "090_prt_txt_tassei_1"
        or "000_btn_hanyou_0" or "000_btn_hanyou_1" or "000_btn_hanyou_1_frame"
        or "000_btn_dlg_base_0" or "000_btn_dlg_txt_next_0" or "000_win_dlg_xl_frame"
        or "000_win_dlg_xl_pattern";

    Dictionary<string,Bitmap> LoadParts(string key,Func<string,bool> wanted){
        Dictionary<string,Bitmap> parts=[];
        if(Resource(key+"-info") is not {} table || Resource(key) is not {} pack)return parts;

        Require(pack.AsSpan(0,8).SequenceEqual("GT1G0600"u8) && I(table,0)==(table.Length-4)/104,"연의전 UI 표 오류");
        int start=I(pack,12),count=I(pack,16);
        Require(start>=32 && count is >0 and <100 && start<=pack.Length-count*4,"연의전 UI 페이지 오류");

        try{
            for(int p=4;p<=table.Length-104;p+=104){
                string name=Encoding.ASCII.GetString(table,p,64).Split('\0')[0];
                if(!wanted(name))continue;

                int page=I(table,p+64);
                Require(page>=0 && page<count,"잘못된 연의전 UI 페이지");
                int at=checked(start+I(pack,start+page*4));
                Require(at>=start && at<=pack.Length-20,"연의전 UI 데이터가 잘렸습니다.");

                int w=1<<(pack[at+2]&15),h=1<<(pack[at+2]>>4);
                int Coord(int delta,int size)=>checked((int)Math.Round(BitConverter.ToSingle(table,p+68+delta*4)*size));
                var area=Rectangle.FromLTRB(Coord(0,w),Coord(1,h),Coord(6,w),Coord(7,h));
                if(parts.ContainsKey(name))continue;

                parts[name]=Decode(pack,at,area);
            }

            return parts;
        }catch{foreach(var part in parts.Values)part.Dispose();throw;}
    }

    // 원작 블록은 마지막을 빼고 모두 푼 크기가 16 KiB여서 자리를 미리 알고 나누어 풀 수 있다.
    const int BlockSize=16384;

    static byte[] UnpackAll(byte[] data,List<Range> blocks,int length){
        Require(blocks.Count==(length+BlockSize-1)/BlockSize,"텍스처 크기 오류");
        byte[] raw=new byte[length];

        try{
            Parallel.For(0,blocks.Count,i=>{
                int at=i*BlockSize,size=Math.Min(BlockSize,length-at);
                Require(Unpack(data.AsSpan(blocks[i]),raw.AsSpan(at,size))==size,"텍스처 크기 오류");
            });
        }catch(AggregateException e){
            System.Runtime.ExceptionServices.ExceptionDispatchInfo.Throw(e.InnerExceptions[0]);
        }

        return raw;
    }

    static int Unpack(ReadOnlySpan<byte> src,Span<byte> output){
        static int Size(ReadOnlySpan<byte> bytes,ref int i,int value){
            if(value==15){
                byte ext;
                do{
                    ext=bytes[i++];
                    value+=ext;
                }while(ext==255);
            }

            return value;
        }

        int pos=0,at=0;
        while(pos<src.Length){
            byte tag=src[pos++];
            int n=Size(src,ref pos,tag>>4);
            src.Slice(pos,n).CopyTo(output[at..]);
            pos+=n;
            at+=n;
            if(pos==src.Length)break;

            int offset=BinaryPrimitives.ReadUInt16LittleEndian(src[pos..]);
            pos+=2;
            int count=Size(src,ref pos,tag&15)+4;
            Require(offset>0 && offset<=at && count<=output.Length-at,"잘못된 텍스처 압축입니다.");

            // 이미 푼 되풀이 구간까지 한 번에 옮겨 복사 횟수를 줄인다.
            for(int from=at-offset;count>0;){
                int copy=Math.Min(at-from,count);
                output.Slice(from,copy).CopyTo(output[at..]);
                count-=copy;
                at+=copy;
            }
        }

        return at;
    }

    static Bitmap Decode(byte[] data,int at=36,Rectangle? region=null){
        Require(at>=0 && at<=data.Length-20,"텍스처 헤더 오류");
        int w=1<<(data[at+2]&15),h=1<<(data[at+2]>>4);
        if(data[at+1]==1 && region==null){
            Require(data.AsSpan(0,8).SequenceEqual("GT1G0600"u8) && w is >=4 and <=4096 && h is >=4 and <=4096 &&
                at+20+4*w*h<=data.Length,"연의전 배경 형식 오류");
            var bg=new Bitmap(w,h,PixelFormat.Format32bppArgb);
            var ptr=bg.LockBits(new Rectangle(0,0,w,h),ImageLockMode.WriteOnly,bg.PixelFormat);
            try{Marshal.Copy(data,at+20,ptr.Scan0,w*h*4);}finally{bg.UnlockBits(ptr);}

            return bg;
        }

        Require(data.AsSpan(0,8).SequenceEqual("GT1G0600"u8) && data[at+1] is 0x5b or 0x08 or 0x06 &&
            w is >=4 and <=4096 && h is >=4 and <=4096,"지원하지 않는 장면 텍스처입니다.");
        bool bc3=data[at+1] is 0x5b or 0x08;
        int stride=bc3?16:8;
        Require(at+20+w*h/16*stride<=data.Length,"불완전한 텍스처입니다.");

        var rect=region??new Rectangle(0,0,w,h);
        Require(rect.Width>0 && rect.Height>0 && new Rectangle(0,0,w,h).Contains(rect),"잘못된 텍스처 영역");
        int[] pixels=new int[rect.Width*rect.Height];
        int firstRow=rect.Top/4,rows=(rect.Bottom+3)/4-firstRow;
        var bounds=new Rectangle[rows];

        // 블록 줄끼리는 서로 겹치지 않아 나누어 풀 수 있다.
        Parallel.For(0,rows,i=>bounds[i]=DecodeRow(data,at+20,w,bc3,(firstRow+i)*4,rect,pixels));
        var used=bounds.Where(r=>!r.IsEmpty).ToArray();
        Require(used.Length>0,"빈 이미지입니다.");
        var area=region!=null?new Rectangle(Point.Empty,rect.Size):used.Aggregate(Rectangle.Union);
        var image=new Bitmap(area.Width,area.Height,PixelFormat.Format32bppArgb);
        var bits=image.LockBits(new Rectangle(Point.Empty,area.Size),ImageLockMode.WriteOnly,image.PixelFormat);

        try{
            for(int y=0;y<area.Height;y++)
                Marshal.Copy(pixels,(area.Y+y)*rect.Width+area.X,bits.Scan0+y*bits.Stride,area.Width);
        }finally{image.UnlockBits(bits);}

        return image;
    }

    // 색 단계를 섞은 값은 가짓수가 적어 미리 계산한다. 첨자는 섞는 비율의 합(1~3)이다.
    static readonly int[][] Mix5=MixTable(31),Mix6=MixTable(63);
    static int[][] MixTable(int max)=>
        [..Enumerable.Range(0,4).Select(s=>Enumerable.Range(0,max*s+1).Select(v=>s==0?0:v*255/(max*s)).ToArray())];

    static int Mix(int a,int b,int x,int y){
        int[] five=Mix5[x+y],six=Mix6[x+y];
        return five[(a>>11)*x+(b>>11)*y]<<16 | six[((a>>5)&63)*x+((b>>5)&63)*y]<<8 | five[(a&31)*x+(b&31)*y];
    }

    // 4x4 블록 한 줄을 풀고, 투명하지 않은 점을 감싸는 범위를 영역 기준으로 돌려준다.
    static Rectangle DecodeRow(byte[] data,int start,int w,bool bc3,int y,Rectangle rect,int[] pixels){
        Span<int> rgb=stackalloc int[4],alpha=stackalloc int[8];
        int stride=bc3?16:8,l=int.MaxValue,t=int.MaxValue,r=-1,b=-1;

        for(int x=rect.Left&~3;x<rect.Right;x+=4){
            int p=start+(y/4*(w/4)+x/4)*stride;
            int c=p+stride-8,first=U(data,c),second=U(data,c+2);
            bool four=bc3 || first>second;
            uint codes=(uint)I(data,c+4);
            ulong levels=0;

            if(bc3){
                int a0=data[p],a1=data[p+1],n=a0>a1?7:5;
                levels=BinaryPrimitives.ReadUInt64LittleEndian(data.AsSpan(p))>>16;
                if(a0==0 && levels==0)continue;

                alpha[0]=a0;
                alpha[1]=a1;
                alpha[6]=0;
                alpha[7]=255;
                if(levels!=0)for(int k=1;k<n;k++)alpha[k+1]=((n-k)*a0+k*a1)/n;
            }

            rgb[0]=Mix(first,second,1,0);
            rgb[1]=Mix(first,second,0,1);
            rgb[2]=Mix(first,second,four?2:1,1);
            rgb[3]=four?Mix(first,second,1,2):0;

            for(int k=0;k<16;k++,codes>>=2,levels>>=3){
                int color=(int)(codes&3);
                int a=bc3?alpha[(int)(levels&7)]:four || color!=3?255:0;
                if(a==0)continue;

                int u=x+(k&3)-rect.X,v=y+(k>>2)-rect.Y;
                if((uint)u>=(uint)rect.Width || (uint)v>=(uint)rect.Height)continue;

                pixels[v*rect.Width+u]=a<<24|rgb[color];
                if(u<l)l=u;
                if(u>r)r=u;
                if(v<t)t=v;
                if(v>b)b=v;
            }
        }

        return r<0?Rectangle.Empty:Rectangle.FromLTRB(l,t,r+1,b+1);
    }
}
