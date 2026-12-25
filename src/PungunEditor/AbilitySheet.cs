using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Drawing.Text;

namespace Wind;

// 게임 무장정보의 「기능」 탭과 같은 배치로 전법, 특기, 기재를 보여 주고 바로 고친다.
// 바탕과 글자는 편집기 색을 따르고, 명판과 아이콘만 게임 파일에서 읽으며, 읽지 못하면 같은 색의 도형으로 그린다.
sealed class AbilitySheet : Control
{
    const int Highest=3,TraitSlots=3,TacticColumns=5,SkillColumns=6;
    const int HeaderUnits=46,RowUnits=49,TraitUnits=62,GapUnits=8,GuideUnits=34;
    static readonly (string Name,string Icon)[] TacticRows=
        [("보병","ability_00"),("기병","ability_01"),("궁병","ability_02"),
        ("함선","ability_03"),("군략","ability_04"),("보조","ability_05"),("둔갑","ability_07")];
    static readonly (string Name,string Icon)[] SkillRows=
        [("임무","skill_00"),("지모","skill_01"),("병과","skill_02"),("군사","skill_03")];

    static readonly Color Dark=Color.FromArgb(48,34,26),Faint=Color.FromArgb(150,146,146),
        Glow=Color.FromArgb(255,196,40),
        Edited=Color.FromArgb(255,128,0);

    readonly OfficerBook book;
    readonly TraitPicker picker;
    readonly Dictionary<(string Name,Size Size,Color Tint),Bitmap> scaled=[];

    Dictionary<string,Bitmap> parts=[];
    Font title=null!,label=null!,badge=null!,small=null!;
    int id,cursor,hover=-1;
    internal Func<float> Ratio=()=>1;

    internal Func<(Color Ink,Color Quiet,Color Line,Color Accent,Color Back)> Palette=()=>default;
    internal event Action? Edit;
    internal event Action<string>? Refused;

    static int TacticCount=>OfficerBook.Tactics.Length;
    static int SkillCount=>OfficerBook.Skills.Length;
    static int TraitStart=>TacticCount+SkillCount;

    internal AbilitySheet(OfficerBook book)
    {
        this.book=book;
        picker=new(book);
        SetStyle(ControlStyles.AllPaintingInWmPaint|ControlStyles.OptimizedDoubleBuffer|ControlStyles.UserPaint|
            ControlStyles.ResizeRedraw|ControlStyles.Selectable,true);
        TabStop=true;
        AccessibleName="전법, 특기, 기재";
        MakeFonts();
    }

    internal static bool IsPart(string name)=>
        name is "000_mrk_senpo_s_00" or "000_mrk_senpo_s_06" or "000_mrk_senpo_bingo_s_00"
        or "000_mrk_senpo_bingo_s_06" or
        "000_mrk_hanyou_04" or "000_mrk_hanyou_grayout" or "000_mrk_hanyou_bingo_04"
        or "000_mrk_hanyou_bingo_grayout" or
        "000_prt_lamp_0_pk" or "000_prt_lamp_1_pk" or "000_prt_lamp_3_pk" or
        "000_mrk_kisai_s_1_pk" or "000_mrk_kisai_s_2_pk" or "000_mrk_kisai_s_3_pk" ||
        TacticRows.Concat(SkillRows).Any(row=>name=="000_icon_"+row.Icon);

    internal void Use(Dictionary<string,Bitmap> pictures)
    {
        parts=pictures;
        ClearScaled();
        Invalidate();
    }

    internal void Bind(int officer)
    {
        id=officer;
        Invalidate();
    }

    // 배치. 모든 칸의 자리는 여기 한 곳에서만 정한다.
    float Unit=>Height/(float)(
        3*HeaderUnits+(TacticRows.Length+SkillRows.Length)*RowUnits+TraitUnits+3*GapUnits+GuideUnits);
    float Scale2=>Math.Min(Unit,Width/760f);
    int Column=>(int)((Width-Lead-14*Scale2)/SkillColumns);
    int Lead=>(int)(112*Scale2);
    int SkillTop=>(int)(Unit*(HeaderUnits+TacticRows.Length*RowUnits+GapUnits));
    int TraitTop=>SkillTop+(int)(Unit*(HeaderUnits+SkillRows.Length*RowUnits+GapUnits));
    Rectangle RowArea(bool skill,int row)=>
        new(0,(skill?SkillTop:0)+(int)(Unit*(HeaderUnits+row*RowUnits)),Width,(int)(Unit*RowUnits));
    static bool IsSkill(int index)=>index>=TacticCount;
    static (int Row,int Column) Place(int index)=>IsSkill(index)
        ?((index-TacticCount)/SkillColumns,(index-TacticCount)%SkillColumns):(index/TacticColumns,index%TacticColumns);
    static bool IsSpecial(int index)=>Place(index).Column==(IsSkill(index)?SkillColumns:TacticColumns)-1;

    internal Rectangle Cell(int index)
    {
        if(index>=TraitStart)
        {
            int wide=(Width-(int)(28*Scale2))/TraitSlots,high=(int)(TraitUnits*Unit);
            return new((int)(14*Scale2)+(index-TraitStart)*wide,TraitTop+(int)(HeaderUnits*Unit),wide,high);
        }

        var (row,column)=Place(index);
        var area=RowArea(IsSkill(index),row);
        return new(Lead+column*Column,area.Top,Column,area.Height);
    }

    Rectangle Badge(int index)
    {
        var cell=Cell(index);
        if(index>=TraitStart)
        {
            int height=(int)Math.Min(cell.Height*0.72f,(cell.Width-8*Scale2)*72/280),width=height*280/72;
            return new(cell.Left+(cell.Width-width)/2,cell.Top+(cell.Height-height)/2,width,height);
        }

        int w=(int)Math.Min(cell.Width-8*Scale2,(IsSpecial(index)?94:86)*Scale2),
            h=(int)(cell.Height*(IsSpecial(index)?0.80f:0.74f));
        return new(cell.Left+(cell.Width-w)/2,cell.Top+(int)(cell.Height*(IsSpecial(index)?0.04f:0.07f)),w,h);
    }

    internal Rectangle Lamp(int index,int level)
    {
        var face=Badge(index);
        int w=(int)(25*Scale2),h=(int)(11*Scale2),left=face.Left+(face.Width-w*Highest)/2;
        return new(left+(level-1)*w,Cell(index).Top+(int)(Cell(index).Height*0.72f),w,h);
    }

    int Level(int index)=>IsSkill(index)?book.Level(id,2,index-TacticCount+1):book.Level(id,1,index+1);
    int InitialLevel(int index)=>
        IsSkill(index)?book.InitialLevel(id,2,index-TacticCount+1):book.InitialLevel(id,1,index+1);
    static string NameOf(int index)=>IsSkill(index)?OfficerBook.Skills[index-TacticCount]:OfficerBook.Tactics[index];

    int HitTest(Point at)
    {
        for(int i=0;i<TraitStart+TraitSlots;i++)
            if(Cell(i).Contains(at))return i>TraitStart+book.TraitsOf(id).Length?-1:i;
        return -1;
    }

    void SetLevel(int index,int level)
    {
        try{
            if(IsSkill(index))book.SetLevel(id,2,index-TacticCount+1,level);
            else book.SetLevel(id,1,index+1,level);
        }catch(InvalidDataException x){Refused?.Invoke(x.Message);}

        Invalidate();
        Edit?.Invoke();
    }

    internal void SetTrait(int slot,int trait)
    {
        var held=book.TraitsOf(id).ToList();
        if(slot<held.Count)held.RemoveAt(slot);
        if(trait!=0)held.Insert(Math.Min(slot,held.Count),trait);
        book.SetTraits(id,[..held]);
        Invalidate();
        Edit?.Invoke();
    }

    void PickTrait(int slot)
    {
        var face=Badge(TraitStart+slot);
        picker.Open(this,new(face.Left,face.Top),Ratio(),Palette(),book.TraitsOf(id),slot,trait=>SetTrait(slot,trait));
    }

    protected override void OnMouseDown(MouseEventArgs e)
    {
        base.OnMouseDown(e);
        Focus();
        int index=HitTest(e.Location);
        if(index<0 || e.Button is not (MouseButtons.Left or MouseButtons.Right))return;

        cursor=index;
        bool raise=e.Button==MouseButtons.Left;
        if(index>=TraitStart)
        {
            int slot=index-TraitStart;
            if(raise)PickTrait(slot);
            else if(slot<book.TraitsOf(id).Length)SetTrait(slot,0);
            return;
        }

        int now=Level(index);
        for(int level=1;level<=Highest && raise;level++)
        {
            // 작은 단계 등을 겨냥하기 쉽게 칸 아래 끝까지 받는다.
            var lamp=Lamp(index,level);
            if(e.X<lamp.Left || e.X>=lamp.Right || e.Y<lamp.Top)continue;

            SetLevel(index,level==now?0:level);
            return;
        }

        SetLevel(index,raise?(now+1)%(Highest+1):Math.Max(0,now-1));
    }

    protected override void OnMouseMove(MouseEventArgs e)
    {
        base.OnMouseMove(e);
        HoverOn(HitTest(e.Location));
    }

    protected override void OnMouseLeave(EventArgs e)
    {
        base.OnMouseLeave(e);
        HoverOn(-1);
    }

    void HoverOn(int index)
    {
        if(index==hover)return;

        foreach(int i in new[]{hover,index,cursor})if(i>=0)Invalidate(Cell(i));
        hover=index;
        Cursor=index<0?Cursors.Default:Cursors.Hand;
        Invalidate(Guide);
    }

    protected override bool IsInputKey(Keys key)=>
        (key&Keys.KeyCode) is Keys.Left or Keys.Right or Keys.Up or Keys.Down or Keys.Enter || base.IsInputKey(key);

    protected override void OnKeyDown(KeyEventArgs e)
    {
        base.OnKeyDown(e);
        int last=TraitStart+Math.Min(TraitSlots-1,book.TraitsOf(id).Length);
        int digit=e.KeyCode switch{>=Keys.D0 and <=Keys.D3=>e.KeyCode-Keys.D0,
            >=Keys.NumPad0 and <=Keys.NumPad3=>e.KeyCode-Keys.NumPad0,_=>-1};

        switch(e.KeyCode)
        {
            case Keys.Left:cursor=Math.Max(0,cursor-1);break;
            case Keys.Right:cursor=Math.Min(last,cursor+1);break;
            case Keys.Up:cursor=Vertical(-1,last);break;
            case Keys.Down:cursor=Vertical(1,last);break;
            case Keys.Enter or Keys.Space when cursor>=TraitStart:PickTrait(cursor-TraitStart);break;
            case Keys.Enter or Keys.Space:SetLevel(cursor,(Level(cursor)+1)%(Highest+1));break;
            case Keys.Delete when cursor>=TraitStart && cursor-TraitStart<book.TraitsOf(id).Length:
                SetTrait(cursor-TraitStart,0);
                break;
            case Keys.Delete when cursor<TraitStart:SetLevel(cursor,0);break;
            default:
                if(digit<0 || cursor>=TraitStart)return;

                SetLevel(cursor,digit);
                break;
        }

        e.Handled=true;
        Invalidate();
    }

    int Vertical(int step,int last)
    {
        var from=Cell(cursor);
        int x=from.Left+from.Width/2;

        // 위아래로 가장 가까운 줄에서 가로로 가장 가까운 칸을 고른다.
        var next=Enumerable.Range(0,last+1).Where(i=>step>0?Cell(i).Top>from.Top:Cell(i).Top<from.Top)
            .OrderBy(i=>Math.Abs(Cell(i).Top-from.Top)).ThenBy(i=>Math.Abs(Cell(i).Left+Cell(i).Width/2-x)).ToArray();
        return next.Length==0?cursor:next[0];
    }

    protected override void OnGotFocus(EventArgs e)
    {
        base.OnGotFocus(e);
        Invalidate();
    }

    protected override void OnLostFocus(EventArgs e)
    {
        base.OnLostFocus(e);
        Invalidate();
    }

    protected override void OnSizeChanged(EventArgs e)
    {
        ClearScaled();
        MakeFonts();
        base.OnSizeChanged(e);
    }

    void MakeFonts()
    {
        foreach(var font in new[]{title,label,badge,small})font?.Dispose();
        Font Serif(float size)=>new("바탕",Math.Max(8,size*Scale2),FontStyle.Bold,GraphicsUnit.Pixel);
        Font Plain(float size,bool bold=false)=>
            new("맑은 고딕",Math.Max(9,size*Scale2),bold?FontStyle.Bold:FontStyle.Regular,GraphicsUnit.Pixel);
        title=Plain(19,true);
        label=Plain(17);
        badge=Serif(21.5f);
        small=Plain(14.5f);
    }

    void ClearScaled()
    {
        foreach(var picture in scaled.Values)picture.Dispose();
        scaled.Clear();
    }

    // 크기를 맞춘 그림을 한 번만 만들어 둔다. 병과 그림은 흰색이라 글자 색을 입힌다.
    bool Draw(Graphics g,string name,Rectangle at,Color tint=default)
    {
        if(at.Width<=0 || at.Height<=0 || !parts.TryGetValue("000_"+name,out var source))return false;

        if(!scaled.TryGetValue((name,at.Size,tint),out var ready))
        {
            ready=new Bitmap(at.Width,at.Height,PixelFormat.Format32bppPArgb);
            using var canvas=Graphics.FromImage(ready);
            using var look=new ImageAttributes();
            canvas.InterpolationMode=InterpolationMode.HighQualityBicubic;
            canvas.PixelOffsetMode=PixelOffsetMode.HighQuality;
            look.SetWrapMode(WrapMode.TileFlipXY);
            if(tint!=default)look.SetColorMatrix(new(){Matrix00=tint.R/255f,Matrix11=tint.G/255f,Matrix22=tint.B/255f});
            canvas.DrawImage(source,new Rectangle(Point.Empty,at.Size),0,0,source.Width,source.Height,
                GraphicsUnit.Pixel,look);
            scaled[(name,at.Size,tint)]=ready;
        }

        g.DrawImageUnscaled(ready,at.Location);
        return true;
    }

    static void Write(Graphics g,string text,Font font,Color color,Rectangle at,
        StringAlignment align=StringAlignment.Center)
    {
        using var brush=new SolidBrush(color);
        using var format=
            new StringFormat(StringFormat.GenericTypographic){Alignment=align,LineAlignment=StringAlignment.Center,
            FormatFlags=StringFormatFlags.NoWrap|StringFormatFlags.NoClip,Trimming=StringTrimming.EllipsisCharacter};

        g.DrawString(text,font,brush,at,format);
    }

    Rectangle Guide=>new(0,Height-(int)(GuideUnits*Unit),Width,(int)(GuideUnits*Unit));

    string GuideText()
    {
        if(hover<0)return "명판을 누르면 한 단계 오르고, 오른쪽 단추는 내립니다. 단계 등을 누르면 바로 그 단계가 됩니다.";

        if(hover<TraitStart)
        {
            int now=Level(hover),before=InitialLevel(hover);
            return $"{NameOf(hover)}   {(now==0?"없음":now+"단계")}"
                +(now==before?"":$"   (저장된 값 {(before==0?"없음":before+"단계")})");
        }

        var held=book.TraitsOf(id);
        int slot=hover-TraitStart;
        return slot<held.Length?$"{book.TraitName(held[slot])}   {book.TraitHelp(held[slot])}"
            :"눌러서 기재를 넣습니다. 장수마다 세 개까지 가집니다.";
    }

    protected override void OnPaint(PaintEventArgs e)
    {
        var g=e.Graphics;
        g.SmoothingMode=SmoothingMode.AntiAlias;
        g.TextRenderingHint=TextRenderingHint.AntiAlias;
        var colors=Palette();
        g.Clear(colors.Back);
        using var line=new Pen(colors.Line);

        void Section(string name,int top,string note="")
        {
            var head=new Rectangle((int)(16*Scale2),top,Width-(int)(32*Scale2),(int)(HeaderUnits*Unit));
            Write(g,name,title,colors.Accent,head,StringAlignment.Near);
            Write(g,note,small,colors.Quiet,head,StringAlignment.Far);
        }

        Section("전법",0,$"공용 습득 목록에 {book.Free:N0}줄 더 넣을 수 있습니다");
        Section("특기",SkillTop);
        Section("기재",TraitTop);

        foreach(bool skill in new[]{false,true})
        {
            var rows=skill?SkillRows:TacticRows;
            for(int i=0;i<rows.Length;i++)
            {
                var area=RowArea(skill,i);
                int side=(int)(30*Scale2);
                Draw(g,"icon_"+rows[i].Icon,new((int)(16*Scale2),area.Top+(area.Height-side)/2,side,side),colors.Quiet);
                Write(g,rows[i].Name,label,colors.Ink,new((int)(50*Scale2),area.Top,Lead-(int)(50*Scale2),area.Height),
                    StringAlignment.Near);
                if(i>0)g.DrawLine(line,(int)(14*Scale2),area.Top,Width-(int)(14*Scale2),area.Top);
            }
        }

        for(int i=0;i<TraitStart;i++)if(e.ClipRectangle.IntersectsWith(Cell(i)))PaintLevel(g,i);
        PaintTraits(g,colors.Quiet);
        Write(g,GuideText(),small,colors.Quiet,Rectangle.Inflate(Guide,-(int)(16*Scale2),0),StringAlignment.Near);
    }

    void PaintLevel(Graphics g,int index)
    {
        int now=Level(index);
        bool skill=IsSkill(index),special=IsSpecial(index),on=now>0;
        var face=Badge(index);

        string picture=(skill,special) switch{
            (false,false)=>on?"mrk_senpo_s_00":"mrk_senpo_s_06",
            (false,true)=>on?"mrk_senpo_bingo_s_00":"mrk_senpo_bingo_s_06",
            (true,false)=>on?"mrk_hanyou_04":"mrk_hanyou_grayout",
            (true,true)=>on?"mrk_hanyou_bingo_04":"mrk_hanyou_bingo_grayout"};

        Plate(g,picture,face,on?skill?Color.FromArgb(74,96,124):Color.FromArgb(163,68,70):Color.FromArgb(98,96,98));
        Write(g,NameOf(index),badge,special?Dark:on?Color.White:Faint,
            new(face.Left,face.Top,face.Width,(int)(face.Height*0.96f)));

        for(int level=1;level<=Highest;level++)
        {
            bool lit=level<=now;
            var lamp=Lamp(index,level);
            if(Draw(g,!lit?"prt_lamp_0_pk":skill?"prt_lamp_3_pk":"prt_lamp_1_pk",lamp))continue;

            using var fill=
                new SolidBrush(!lit?Color.FromArgb(50,50,48):skill?Color.FromArgb(130,210,205)
                    :Color.FromArgb(240,205,70));
            g.FillRectangle(fill,Rectangle.Inflate(lamp,-1,-1));
        }

        if(now!=InitialLevel(index))Dot(g,face);
        Outline(g,index);
    }

    void PaintTraits(Graphics g,Color quiet)
    {
        var held=book.TraitsOf(id);
        var before=book.InitialTraits(id);

        for(int slot=0;slot<Math.Min(TraitSlots,held.Length+1);slot++)
        {
            var face=Badge(TraitStart+slot);
            if(slot==held.Length)
            {
                using var pen=new Pen(quiet,Math.Max(1,1.5f*Scale2)){DashStyle=DashStyle.Dash};
                g.DrawRectangle(pen,Rectangle.Inflate(face,-face.Height/4,-(int)(3*Scale2)));
                Write(g,"＋ 기재 넣기",label,quiet,face);
            }else{
                Plate(g,$"mrk_kisai_s_{OfficerBook.TraitGrade(held[slot])}_pk",face,TraitPicker.Tone(held[slot]));
                Write(g,book.TraitName(held[slot]),badge,Color.FromArgb(255,238,190),face);
                if(!before.Contains(held[slot]))Dot(g,face);
            }

            Outline(g,TraitStart+slot);
        }
    }

    void Plate(Graphics g,string picture,Rectangle at,Color color)
    {
        if(Draw(g,picture,at))return;
        using var fill=new SolidBrush(color);
        g.FillRectangle(fill,at);
    }

    void Dot(Graphics g,Rectangle face)
    {
        int size=(int)(9*Scale2);
        using var fill=new SolidBrush(Edited);
        g.FillEllipse(fill,face.Right-size,face.Top,size,size);
        g.DrawEllipse(Pens.White,face.Right-size,face.Top,size,size);
    }

    void Outline(Graphics g,int index)
    {
        if(hover>=0?index!=hover:!Focused || index!=cursor)return;
        using var pen=new Pen(Glow,Math.Max(2,2.5f*Scale2));
        g.DrawRectangle(pen,Rectangle.Inflate(Cell(index),-(int)(3*Scale2),-(int)(2*Scale2)));
    }

    protected override void Dispose(bool disposing)
    {
        if(disposing)
        {
            ClearScaled();
            foreach(var picture in parts.Values)picture.Dispose();
            parts=[];
            foreach(var font in new[]{title,label,badge,small})font.Dispose();
            picker.Dispose();
        }

        base.Dispose(disposing);
    }
#if EDITOR_TESTS
    internal TraitPicker Picker=>picker;
    internal bool HasPictures=>parts.Count>0;
    internal static int TraitCell(int slot)=>TraitStart+slot;
    internal static int SkillCell(int number)=>TacticCount+number-1;
    internal Rectangle BadgeOf(int index)=>Badge(index);
    internal void Press(Point at,MouseButtons button=MouseButtons.Left)=>OnMouseDown(new(button,1,at.X,at.Y,0));
    internal void Hover(Point at)=>OnMouseMove(new(MouseButtons.None,0,at.X,at.Y,0));
#endif
}
