using System.Drawing.Drawing2D;

namespace Wind;

sealed class NodeSearchBox : TextBox
{
    const string Hint="검색";

    public Panel Framed(DockStyle placement){
        var frame=new Panel{Dock=placement,Height=36,Cursor=Cursors.IBeam};
        BorderStyle=BorderStyle.None;
        Dock=DockStyle.None;
        frame.Controls.Add(this);

        void LayoutField(){
            int pad=Math.Max(LogicalToDeviceUnits(12),frame.Height/2-4);
            SetBounds(pad,Math.Max(0,(frame.Height-PreferredHeight)/2),Math.Max(1,frame.Width-2*pad),PreferredHeight);
        }

        frame.Resize+=(_,_)=>LayoutField();
        FontChanged+=(_,_)=>LayoutField();
        frame.HandleCreated+=(_,_)=>LayoutField();
        frame.Click+=(_,_)=>Focus();
        GotFocus+=(_,_)=>frame.Invalidate();
        LostFocus+=(_,_)=>frame.Invalidate();

        frame.Paint+=(_,args)=>{
            if(frame.Width<20||frame.Height<20)return;

            var g=args.Graphics;
            g.SmoothingMode=SmoothingMode.AntiAlias;
            int d=Math.Min(frame.Width,frame.Height)-3;
            int right=frame.Width-d-2,bottom=frame.Height-d-2;
            using var path=new GraphicsPath();
            path.AddArc(1,1,d,d,180,90);
            path.AddArc(right,1,d,d,270,90);
            path.AddArc(right,bottom,d,d,0,90);
            path.AddArc(1,bottom,d,d,90,90);
            path.CloseFigure();
            using var fill=new SolidBrush(BackColor);
            using var stroke=new Pen(Focused?Color.FromArgb(99,179,222):Color.FromArgb(88,90,96),Focused?1.6f:1f);
            g.FillPath(fill,path);
            g.DrawPath(stroke,path);
        };

        LayoutField();
        return frame;
    }

    protected override void OnTextChanged(EventArgs e){
        base.OnTextChanged(e);
        Invalidate();
    }

    protected override void WndProc(ref Message m){
        const int PaintMessage=0x000F,PrintClient=0x0318,Print=0x0317;
        base.WndProc(ref m);
        if(m.Msg is not (PaintMessage or PrintClient or Print)||TextLength!=0||m.Msg!=PaintMessage&&m.WParam==0)return;

        using var g=m.Msg==PaintMessage?CreateGraphics():Graphics.FromHdc(m.WParam);
        float scale=Font.Height/19f;
        float y=ClientSize.Height/2f;
        var color=BackColor.GetBrightness()<.5f?Color.FromArgb(176,179,185):Color.FromArgb(94,105,115);
        using var pen=new Pen(color,1.6f*scale){EndCap=LineCap.Round};
        g.SmoothingMode=SmoothingMode.AntiAlias;
        g.DrawEllipse(pen,3*scale,y-7*scale,11*scale,11*scale);
        g.DrawLine(pen,12.5f*scale,y+2.5f*scale,17*scale,y+7*scale);

        int left=(int)Math.Ceiling(26*scale);
        TextRenderer.DrawText(g,Hint,Font,new Rectangle(left,0,Math.Max(0,ClientSize.Width-left),ClientSize.Height),
            color,TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPadding);
    }
}
