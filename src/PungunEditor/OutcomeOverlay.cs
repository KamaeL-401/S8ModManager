using System.Drawing.Drawing2D;
using Wind.Stories;

namespace Wind;

sealed partial class Editor
{
    // Coordinates are in the same 1920 × 1080 space as SceneView.LayoutPoint.
    sealed class OutcomeOverlay
    {
        readonly string heading,stageTitle="";
        readonly string[] lines;
        readonly string[] choices=[];
        internal Action<bool>? Select {get;}
        internal bool Choosing=>Select!=null;
        internal int Selected;
        internal string Text=>Choosing?choices[0]:lines[0];
        internal int Page {get;private set;}
        internal int Pages {get;private set;}=1;
        internal static readonly RectangleF Next=new(910,955,100,100);

        internal static RectangleF Option(int index)=>new(564,673+index*60,800,41);
        internal int ChoiceAt(PointF point)=>Option(0).Contains(point)?0:Option(1).Contains(point)?1:-1;

        internal OutcomeOverlay(string question,string first,string second,Action<bool> select){
            heading=question;
            choices=[first,second];
            Select=select;
            lines=[];
        }

        internal OutcomeOverlay(string book,string title,string text,IReadOnlyList<StoryEffect> effects,int fame,
            string hero,string actor){
            heading=book;
            stageTitle=title;
            lines=[text,..effects.Select(e=>e.ToString()),..(fame>0?new[]{$"명성 +{fame}"}:Array.Empty<string>())];
            marked=lines.Select(line=>StoryColors.Paint(line,279,hero,actor)).ToArray();
        }

        readonly string[] marked=[];

        internal bool Turn(int delta){
            int next=Math.Clamp(Page+Math.Sign(delta),0,Pages-1);
            if(next==Page)return false;

            Page=next;
            return true;
        }

        static readonly Color Ink=Color.FromArgb(49,41,40);

        static void Label(Graphics g,string value,RectangleF rect,float pixels,Color ink,bool center=true){
            List<(int Start,int Length,char Code)> spans=[];
            value=StoryColors.Plain(value,spans);

            using var format=new StringFormat{
                Alignment=center?StringAlignment.Center:StringAlignment.Near,
                LineAlignment=StringAlignment.Center,FormatFlags=StringFormatFlags.NoWrap};

            using var font=new Font("바탕",pixels,FontStyle.Bold,GraphicsUnit.Pixel);
            using var brush=new SolidBrush(ink);
            var state=g.Save();
            float width=g.MeasureString(value,font,PointF.Empty,format).Width;

            if(width>rect.Width){
                g.TranslateTransform(rect.X,rect.Y);
                g.ScaleTransform(rect.Width/width,1);
                rect=new RectangleF(0,0,width,rect.Height);
            }

            g.DrawString(value,font,brush,rect,format);
            foreach(var span in spans){
                format.SetMeasurableCharacterRanges([new CharacterRange(span.Start,span.Length)]);
                using var area=g.MeasureCharacterRanges(value,font,rect,format)[0];
                var clip=g.Save();
                g.SetClip(area,CombineMode.Intersect);
                using var tint=new SolidBrush(span.Code switch{
                    'B'=>Color.FromArgb(21,125,34),'D'=>Color.Firebrick,_=>Color.FromArgb(151,75,10)});
                g.DrawString(value,font,tint,rect,format);
                g.Restore(clip);
            }

            g.Restore(state);
        }

        // Scale just the button's center so the ends and cloud ornaments keep their proportions.
        static void Button(Graphics g,Bitmap tile,RectangleF rect,int cap){
            float width=cap*rect.Height/tile.Height;
            g.DrawImage(tile,new RectangleF(rect.X,rect.Y,width,rect.Height),new RectangleF(0,0,cap,tile.Height),
                GraphicsUnit.Pixel);
            g.DrawImage(tile,new RectangleF(rect.X+width,rect.Y,rect.Width-2*width,rect.Height),
                new RectangleF(cap,0,tile.Width-2*cap,tile.Height),GraphicsUnit.Pixel);
            g.DrawImage(tile,new RectangleF(rect.Right-width,rect.Y,width,rect.Height),
                new RectangleF(tile.Width-cap,0,cap,tile.Height),GraphicsUnit.Pixel);
        }

        internal void Draw(Graphics g,IReadOnlyDictionary<string,Bitmap> parts){
            void Part(string key,RectangleF area){
                if(parts.TryGetValue(key,out var tile))g.DrawImage(tile,area);
            }

            if(Choosing){
                if(parts.TryGetValue("090_prt_base_question",out var paper))
                    g.DrawImage(paper,new RectangleF(495,559,938,244));
                else{
                    using var bg=new SolidBrush(Color.FromArgb(216,25,19,20));
                    g.FillRectangle(bg,506,573,916,218);
                }

                Label(g,heading,new(547,581,834,74),31,Color.WhiteSmoke);
                for(int i=0;i<2;i++){
                    bool active=i==Selected;
                    var area=Option(i);
                    if(parts.TryGetValue(active?"000_btn_hanyou_1":"000_btn_hanyou_0",out var btn))
                        Button(g,btn,new(area.X-2,area.Y-1,804,48),110);
                    else g.FillRectangle(active?Brushes.Gold:Brushes.DarkGoldenrod,area);
                    if(active && parts.TryGetValue("000_btn_hanyou_1_frame",out var glow))
                        Button(g,glow,new(area.X-8,area.Y-7,816,60),122);
                    area.Offset(0,3);
                    Label(g,choices[i],RectangleF.Inflate(area,-40,0),28,
                        active?Color.FromArgb(121,60,12):Color.FromArgb(255,240,201));
                }

                return;
            }

            g.FillRectangle(Brushes.Wheat,0,0,1920,1080);
            if(parts.TryGetValue("backdrop",out var landscape)){
                using var attrs=new System.Drawing.Imaging.ImageAttributes();
                attrs.SetWrapMode(WrapMode.TileFlipXY);
                g.DrawImage(landscape,new Rectangle(0,0,1920,1080),0,0,landscape.Width,landscape.Height,
                    GraphicsUnit.Pixel,attrs);
            }

            using(var mist=new SolidBrush(Color.FromArgb(50,221,218,206)))g.FillRectangle(mist,0,0,1920,1080);
            var sheet=new RectangleF(339,71,1250,799);

            using(var fill=
                new LinearGradientBrush(sheet,Color.Transparent,Color.Transparent,LinearGradientMode.Horizontal)){
                var center=Color.FromArgb(227,208,203,190);
                fill.InterpolationColors=
                    new ColorBlend{Colors=[Color.Transparent,center,center,Color.Transparent],
                        Positions=[0,.11f,.89f,1]};

                g.FillRectangle(fill,sheet);
            }

            if(parts.TryGetValue("000_win_dlg_xl_pattern",out var pattern)){
                using var texture=new TextureBrush(pattern);
                using var shade=new SolidBrush(Color.FromArgb(225,205,200,185));
                g.FillRectangle(texture,467,114,994,720);
                g.FillRectangle(shade,467,114,994,720);
            }

            if(parts.TryGetValue("000_win_dlg_xl_frame",out var edge)){
                g.DrawImage(edge,new RectangleF(339,66,1250,90),new RectangleF(0,0,512,96),GraphicsUnit.Pixel);
                g.DrawImage(edge,new RectangleF(339,786,1250,90),new RectangleF(0,96,512,96),GraphicsUnit.Pixel);
            }

            void Panel(int y,int h){
                for(int k=4;k>0;k--){
                    using var border=new SolidBrush(Color.FromArgb(8,76,59,36));
                    g.FillRectangle(border,469-k,y-k,990+2*k,h+2*k);
                }

                using var fill=new LinearGradientBrush(new Rectangle(469,y,990,h),Color.FromArgb(227,222,209),
                    Color.FromArgb(221,218,202),LinearGradientMode.Vertical);
                g.FillRectangle(fill,469,y,990,h);
            }

            Panel(184,120);
            Panel(326,508);
            if(parts.ContainsKey("090_base_chapter_title"))Part("090_base_chapter_title",new(467,114,994,72));
            else g.FillRectangle(Brushes.Maroon,467,114,994,72);
            Label(g,heading,new(629,114,670,72),42,Color.FromArgb(240,208,139));
            Label(g,stageTitle,new(493,210,942,78),54,Ink);
            Part("090_prt_decoration_line",new(615,280,698,16));

            var stamp=new RectangleF(1154,-20,320,320);
            Part("090_prt_tassei_bg_5",stamp);
            if(parts.ContainsKey("090_prt_txt_tassei_1") && parts.ContainsKey("090_prt_txt_tassei_0")){
                Part("090_prt_txt_tassei_1",stamp);
                Part("090_prt_txt_tassei_0",stamp);
            }else Label(g,"달성",new(1190,42,240,123),76,Gold);

            using var font=new Font("바탕",32,FontStyle.Bold,GraphicsUnit.Pixel);
            var rows=new List<string>();

            foreach(var line in marked){
                List<(int Start,int Length,char Code)> spans=[];
                string plain=StoryColors.Plain(line,spans);

                for(int start=0;start<plain.Length;){
                    g.MeasureString(plain[start..],font,new SizeF(805,50),StringFormat.GenericTypographic,
                        out int count,out _);
                    int end=Math.Min(plain.Length,start+Math.Max(1,count));
                    if(end<plain.Length){
                        int split=plain.LastIndexOf(' ',end-1,end-start);
                        if(split>start+count/2)end=split+1;
                    }

                    var row=plain[start..end];
                    foreach(var span in spans.AsEnumerable().Reverse()){
                        int lo=Math.Max(start,span.Start),hi=Math.Min(end,span.Start+span.Length);
                        if(lo<hi)row=row.Insert(hi-start,"^00").Insert(lo-start,"^0"+span.Code);
                    }

                    rows.Add(row.TrimEnd());
                    start=end;
                }
            }

            const int perPage=10;
            Pages=Math.Max(1,(rows.Count+perPage-1)/perPage);
            int y=349;

            foreach(var row in rows.Skip(Page*perPage).Take(perPage)){
                Label(g,row,new(560,y,818,46),32,Ink,false);
                y+=46;
            }

            if(Pages>1)Label(g,$"{Page+1} / {Pages}",new(1315,802,116,30),20,Ink);
            if(parts.ContainsKey("000_btn_dlg_base_0"))Part("000_btn_dlg_base_0",Next);
            else g.FillRectangle(Brushes.Maroon,Next);
            if(parts.ContainsKey("000_btn_dlg_txt_next_0"))Part("000_btn_dlg_txt_next_0",new(918,971,84,68));
            else Label(g,"다음",Next,30,Gold);
        }
    }
}
