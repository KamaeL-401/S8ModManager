namespace Wind;

// 초상화, 이름, 번호를 함께 보여 동명이인을 가려 고르는 목록.
sealed class OfficerPicker : ToolStripDropDown
{
    readonly NodeSearchBox query=new(){AccessibleName="무장 이름 또는 번호 검색"};
    readonly ListBox list=new(){AccessibleName="무장 목록",BorderStyle=BorderStyle.None,IntegralHeight=false,
        DrawMode=DrawMode.OwnerDrawFixed,Dock=DockStyle.Fill,TabStop=false};
    readonly Panel panel=new();
    readonly Panel frame;
    readonly Color ink=Color.FromArgb(229,230,233),dim=Color.FromArgb(170,173,180);
    OfficerFaces faces=null!;
    Action<int> picked=delegate{};
    float ratio=1;

    int Pixels(int size)=>(int)Math.Round(size*ratio);

    public OfficerPicker(){
        Padding=Padding.Empty;
        AutoClose=true;
        DropShadowEnabled=true;
        BackColor=panel.BackColor=list.BackColor=Color.FromArgb(43,43,46);
        list.ForeColor=ink;
        query.BackColor=Color.FromArgb(26,26,28);
        query.ForeColor=ink;
        frame=query.Framed(DockStyle.Top);
        panel.Controls.AddRange([list,frame]);
        Items.Add(new ToolStripControlHost(panel){Margin=Padding.Empty,Padding=Padding.Empty,AutoSize=false});
        query.TextChanged+=(_,_)=>Filter();
        query.KeyDown+=(_,e)=>e.SuppressKeyPress=HandleKey(e.KeyData);
        list.DrawItem+=DrawRow;

        list.MouseDown+=(_,e)=>{
            int i=list.IndexFromPoint(e.Location);
            if(i<0||e.Button!=MouseButtons.Left)return;

            list.SelectedIndex=i;
            Accept();
        };
    }

    public int Current=>list.SelectedItem is int id?id:0;
    public int[] Found=>[..list.Items.Cast<int>()];
    public void Search(string text)=>query.Text=text;

    public new void Move(int step){
        if(list.Items.Count>0)list.SelectedIndex=Math.Clamp(list.SelectedIndex+step,0,list.Items.Count-1);
    }
    public void Accept(){
        if(list.SelectedItem is not int id)return;
        Close();
        picked(id);
    }

    public void Open(Control owner,Point at,Font font,float scale,OfficerFaces source,int current,Action<int> choose){
        faces=source;
        picked=choose;
        ratio=scale;
        Font=font;
        list.ItemHeight=Math.Min(255,Pixels(52));
        frame.Height=Pixels(38);
        panel.Padding=new Padding(Pixels(8));
        Items[0].Size=panel.Size=new Size(Pixels(290),Pixels(54)+8*list.ItemHeight);
        query.Clear();
        Filter();

        int row=list.Items.IndexOf(current);
        if(row>=0){
            list.SelectedIndex=row;
            list.TopIndex=Math.Max(0,row-3);
        }

        Show(owner,at);
        query.Focus();
    }

    void Filter(){
        string text=query.Text.Trim();
        var found=faces.Names.Where(p=>p.Value.Contains(text,StringComparison.OrdinalIgnoreCase)
            ||p.Key.ToString()==text).Select(p=>p.Key).ToList();

        // 신무장처럼 원작 목록에 없는 번호도 지정할 수 있다.
        if(int.TryParse(text,out int id)&&id is >0 and <=ushort.MaxValue&&!found.Contains(id))found.Insert(0,id);
        list.BeginUpdate();
        list.Items.Clear();
        list.Items.AddRange([..found.Cast<object>()]);
        if(found.Count>0)list.SelectedIndex=0;
        list.EndUpdate();
    }

    void DrawRow(object? sender,DrawItemEventArgs e){
        if(e.Index<0||e.Index>=list.Items.Count)return;

        int id=(int)list.Items[e.Index];
        var r=e.Bounds;
        using var back=new SolidBrush(e.State.HasFlag(DrawItemState.Selected)?Color.FromArgb(61,93,122):list.BackColor);
        e.Graphics.FillRectangle(back,r);

        int side=r.Height-Pixels(4);
        if(faces.Portrait(id) is {} face)e.Graphics.DrawImage(face,r.Left+Pixels(6),r.Top+Pixels(2),side,side);
        var area=Rectangle.FromLTRB(r.Left+side+Pixels(16),r.Top,r.Right-Pixels(10),r.Bottom);
        const TextFormatFlags flags=TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPrefix;
        TextRenderer.DrawText(e.Graphics,faces.Names.GetValueOrDefault(id,"번호 직접 지정"),Font,area,ink,flags);
        TextRenderer.DrawText(e.Graphics,id.ToString(),Font,area,dim,flags|TextFormatFlags.Right);
    }

    bool HandleKey(Keys key){
        switch(key){
            case Keys.Escape:
                Close();
                return true;
            case Keys.Enter:
                Accept();
                return true;
            case Keys.Up:
                Move(-1);
                return true;
            case Keys.Down:
                Move(1);
                return true;
            case Keys.PageUp:
                Move(-7);
                return true;
            case Keys.PageDown:
                Move(7);
                return true;
            default:return false;
        }
    }

    protected override bool ProcessCmdKey(ref Message m,Keys keyData)=>
        HandleKey(keyData)||base.ProcessCmdKey(ref m,keyData);
}
