namespace Wind;

// 기재를 이름과 설명으로 찾아 고르는 목록. 게임의 기재정보처럼 등급 색과 설명을 함께 보인다.
sealed class TraitPicker : ToolStripDropDown
{
    readonly OfficerBook book;
    readonly NodeSearchBox query=new(){AccessibleName="기재 이름 또는 설명 검색"};
    readonly ListBox list=new(){AccessibleName="기재 목록",BorderStyle=BorderStyle.None,IntegralHeight=false,
        DrawMode=DrawMode.OwnerDrawFixed,Dock=DockStyle.Fill,TabStop=false};
    readonly Panel panel=new();
    readonly Panel frame;

    (Color Ink,Color Quiet,Color Line,Color Accent,Color Back) colors;
    int[] held=[];
    int slot;
    Action<int> picked=delegate{};
    float ratio=1;

    int Pixels(int size)=>(int)Math.Round(size*ratio);
    internal static Color Tone(int trait)=>OfficerBook.TraitGrade(trait) switch{
        1=>Color.FromArgb(128,84,16),2=>Color.FromArgb(72,106,72),_=>Color.FromArgb(118,40,40)};

    internal TraitPicker(OfficerBook book)
    {
        this.book=book;
        Padding=Padding.Empty;
        frame=query.Framed(DockStyle.Top);
        panel.Controls.AddRange([list,frame]);
        Items.Add(new ToolStripControlHost(panel){Margin=Padding.Empty,Padding=Padding.Empty,AutoSize=false});
        query.TextChanged+=(_,_)=>Filter();

        query.KeyDown+=(_,e)=>{
            switch(e.KeyCode)
            {
                case Keys.Up:Step(-1);break;
                case Keys.Down:Step(1);break;
                case Keys.PageUp:Step(-8);break;
                case Keys.PageDown:Step(8);break;
                case Keys.Enter:Accept();break;
                default:return;
            }

            e.SuppressKeyPress=true;
        };

        list.DrawItem+=DrawRow;
        list.MouseMove+=(_,e)=>{
            int i=list.IndexFromPoint(e.Location);
            if(i>=0)list.SelectedIndex=i;
        };

        list.MouseDown+=(_,e)=>{
            int i=list.IndexFromPoint(e.Location);
            if(i<0 || e.Button!=MouseButtons.Left)return;

            list.SelectedIndex=i;
            Accept();
        };
    }

    internal int[] Found=>[..list.Items.Cast<int>()];
    internal void Search(string text)=>query.Text=text;

    void Step(int step)
    {
        if(list.Items.Count>0)list.SelectedIndex=Math.Clamp(list.SelectedIndex+step,0,list.Items.Count-1);
    }

    // 다른 칸에 이미 있는 기재는 고를 수 없다.
    bool Taken(int trait)=>trait!=0 && Array.IndexOf(held,trait) is >=0 and var at && at!=slot;

    internal void Accept()
    {
        if(list.SelectedItem is not int trait || Taken(trait))return;
        Close();
        picked(trait);
    }

    internal void Open(Control owner,Point at,float scale,
        (Color Ink,Color Quiet,Color Line,Color Accent,Color Back) palette,int[] traits,int index,Action<int> choose)
    {
        (held,slot,picked,ratio,colors)=(traits,index,choose,scale,palette);
        BackColor=panel.BackColor=list.BackColor=query.BackColor=colors.Back;
        list.ForeColor=query.ForeColor=colors.Ink;
        Font?.Dispose();
        Font=new Font("맑은 고딕",14*ratio,GraphicsUnit.Pixel);
        list.ItemHeight=Math.Min(255,Pixels(36));
        frame.Height=Pixels(38);
        panel.Padding=new Padding(Pixels(8));
        Items[0].Size=panel.Size=new Size(Pixels(700),Pixels(54)+12*list.ItemHeight);
        query.Clear();
        Filter();

        if(slot<held.Length)
        {
            list.SelectedItem=held[slot];
            list.TopIndex=Math.Max(0,list.SelectedIndex-4);
        }

        Show(owner,at,ToolStripDropDownDirection.AboveRight);
        query.Focus();
    }

    void Filter()
    {
        string text=query.Text.Trim();
        var found=Enumerable.Range(1,OfficerBook.TraitCount)
            .Where(n=>book.TraitName(n).Contains(text,StringComparison.OrdinalIgnoreCase)
                || book.TraitHelp(n).Contains(text,StringComparison.OrdinalIgnoreCase)).ToList();
        if(text.Length==0 && slot<held.Length)found.Insert(0,0);
        list.BeginUpdate();
        list.Items.Clear();
        list.Items.AddRange([..found.Cast<object>()]);
        if(found.Count>0)list.SelectedIndex=0;
        list.EndUpdate();
    }

    void DrawRow(object? sender,DrawItemEventArgs e)
    {
        if(e.Index<0 || e.Index>=list.Items.Count)return;

        int trait=(int)list.Items[e.Index];
        bool taken=Taken(trait);
        using(var back=
            new SolidBrush(e.State.HasFlag(DrawItemState.Selected) && !taken?colors.Line
                :colors.Back))e.Graphics.FillRectangle(back,e.Bounds);
        const TextFormatFlags flags=
            TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPrefix|TextFormatFlags.EndEllipsis;
        var plate=new Rectangle(e.Bounds.Left+Pixels(6),e.Bounds.Top+Pixels(4),Pixels(104),e.Bounds.Height-Pixels(8));
        var rest=Rectangle.FromLTRB(plate.Right+Pixels(12),e.Bounds.Top,e.Bounds.Right-Pixels(6),e.Bounds.Bottom);

        if(trait==0)
        {
            TextRenderer.DrawText(e.Graphics,"이 칸 비우기",Font,
                Rectangle.FromLTRB(plate.Left,rest.Top,rest.Right,rest.Bottom),colors.Ink,flags);
            return;
        }

        using(var fill=new SolidBrush(taken?colors.Line:Tone(trait)))e.Graphics.FillRectangle(fill,plate);
        TextRenderer.DrawText(e.Graphics,book.TraitName(trait),Font,plate,Color.White,
            flags|TextFormatFlags.HorizontalCenter);
        TextRenderer.DrawText(e.Graphics,taken?"이미 가지고 있습니다":book.TraitHelp(trait),Font,rest,
            taken?colors.Quiet:colors.Ink,flags);
    }
}
