using System.Drawing.Drawing2D;

namespace Wind;

sealed partial class GraphCanvas
{
    static readonly Color Lime=Color.FromArgb(182,238,105);
    static Rectangle TextBoxArea(FlowUnit n)=>new(n.X+8,n.Y+55,NodeWidth(n.Kind)-32,22);
    Rectangle InputBox(FlowUnit u,int i)=>
        u.Kind==UnitKind.OfficerValue?new(u.X+9,u.Y+56,118,20):u.Changes?new(u.X+97,SocketAt(u,false,i).Y-10,59,20)
        :new(u.X+(u.Kind==UnitKind.DistrictSentiment?56:NodeWidth(u.Kind)==162?64:83),u.Y+56+28*i,
            InputOptions(u.Kind,i)!=null?92:54,20);
    bool Editable(FlowUnit u,int i)=>u.Constant||
        !HiddenReturn(u,i)&&u.Spec.Inputs[i]=='n'&&!Graph.Wires.Any(w=>w.To==u.Id&&w.Input==i);

    readonly ContextMenuStrip optionsMenu=new(){ShowImageMargin=false};

    bool Inline(FlowUnit n,Point p){
        if(n.Kind==UnitKind.TextLiteral&&TextBoxArea(n).Contains(p)){
            var area=TextBoxArea(n);
            Selected=n.Id;
            Updated(false);
            Invalidate();

            var input=new TextBox{Text=n.Line??"",MaxLength=200,AccessibleName="문자열 대사",
                PlaceholderText="대사 입력",
                BackColor=Color.FromArgb(30,30,31),ForeColor=Color.White,BorderStyle=BorderStyle.FixedSingle,
                Width=Math.Max(110,(int)(area.Width*scale)),
                Location=new((int)(ox+area.X*scale),(int)(oy+area.Y*scale))};

            input.KeyDown+=(_,e)=>{
                if(e.KeyCode is not (Keys.Enter or Keys.Escape))return;

                e.SuppressKeyPress=true;
                if(e.KeyCode==Keys.Escape)input.Text=n.Line??"";
                Focus();
            };

            input.LostFocus+=(_,_)=>{
                if(input.Modified||input.Text!=(n.Line??""))Replace(n with{Line=input.Text});
                input.Dispose();
            };

            Controls.Add(input);
            input.Focus();
            input.SelectAll();

            return true;
        }

        void Pick(IReadOnlyDictionary<int,string> choices,int pin){
            var menu=optionsMenu;
            while(menu.Items.Count>0)menu.Items[0].Dispose();
            menu.BackColor=BackColor;
            menu.ForeColor=Flow;

            foreach(var (key,label) in choices){
                var item=menu.Items.Add(pin<0?label:$"{label}   ·   {key}",null,(_,_)=>{
                    Selected=n.Id;
                    Replace(pin<0?n with{A=key}:n.WithValue(pin,key));
                });
                if(item is ToolStripMenuItem entry)entry.Checked=key==(pin<0?n.A:n.ValueAt(pin));
            }

            menu.Show(Cursor.Position);
        }

        if(n.Kind==UnitKind.Toggle&&new Rectangle(n.X+9,n.Y+55,118,22).Contains(p)){
            Selected=n.Id;
            Replace(n with{A=n.A!=0?0:1});
            return true;
        }

        if(n.Kind!=UnitKind.Toggle&&Options.TryGetValue(n.Kind,out var choices)&&p.Y>n.Y+48){
            Pick(choices,-1);
            return true;
        }

        for(int i=0;i<(n.Constant?1:n.Spec.Inputs.Length);i++){
            if(!n.HasPin(false,i)||!Editable(n,i))continue;

            var rect=InputBox(n,i);
            if(!rect.Contains(p))continue;

            if(PicksOfficer(n.Kind,i)&&InputOptions(n.Kind,i)!=null){
                Selected=n.Id;
                Updated(false);
                Invalidate();
                PickOfficer(n.Id,new((int)(ox+rect.X*scale),(int)(oy+rect.Bottom*scale)));

                return true;
            }

            if(InputOptions(n.Kind,i) is {} options){
                Pick(options,i);
                return true;
            }

            int index=i;
            var edit=new TextBox{Text=n.ValueText(i),BackColor=Color.FromArgb(30,30,31),ForeColor=Color.White,
                BorderStyle=BorderStyle.FixedSingle,TextAlign=HorizontalAlignment.Center,
                Width=Math.Max(68,(int)(rect.Width*scale)),
                Location=new((int)(ox+rect.X*scale),(int)(oy+rect.Y*scale))};

            Selected=n.Id;
            Updated(false);
            Invalidate();
            bool cancel=false;

            edit.KeyDown+=(_,e)=>{
                if(e.KeyCode is not (Keys.Enter or Keys.Escape))return;

                e.SuppressKeyPress=true;
                cancel=e.KeyCode==Keys.Escape;
                Focus();
            };

            edit.LostFocus+=(_,_)=>{
                if(!cancel){
                    if(n.Kind==UnitKind.Decimal){
                        if(decimal.TryParse(edit.Text,
                            System.Globalization.NumberStyles.AllowLeadingSign|System.Globalization.NumberStyles.AllowDecimalPoint,
                            System.Globalization.CultureInfo.InvariantCulture,out decimal real)&&
                            Math.Abs(real)<=1000000)
                            Replace(n with{Real=decimal.Round(real,3,MidpointRounding.AwayFromZero)});
                        else Notice("-1000000부터 1000000까지의 숫자를 입력하세요.");
                    }else if(int.TryParse(edit.Text,out int v))Replace(n.WithValue(index,v));
                    else Notice("정수를 입력하세요.");
                }

                edit.Dispose();
            };

            Controls.Add(edit);
            edit.Focus();
            edit.SelectAll();

            return true;
        }

        return false;
    }

    public static Color Accent(string group)=>group switch{
        "문자"=>StringColor,"변경"=>Color.FromArgb(255,183,104),"조회"=>Color.FromArgb(93,211,195),
        "시작"=>Color.FromArgb(250,217,78),"흐름"=>Lime,"비교" or "논리"=>Bool,
        "계산"=>Color.FromArgb(253,176,100),"전투"=>Number,_=>Color.FromArgb(103,226,205)
    };

    static void Symbol(Graphics g,FlowUnit node,int x,int y){
        var state=g.Save();
        g.TranslateTransform(x,y);
        using var pen=
            new Pen(Accent(node.Spec.Group),2.4f){LineJoin=LineJoin.Round,StartCap=LineCap.Round,EndCap=LineCap.Round};
        void Line(params Point[] points)=>g.DrawLines(pen,points);

        if(node.Changes){
            Line(new(3,24),new(5,16),new(19,2),new(25,8),new(11,22),new(3,24));
            g.DrawLine(pen,15,6,21,12);
            g.Restore(state);

            return;
        }

        if(node.Choices!=null){
            g.DrawEllipse(pen,3,3,16,16);
            g.DrawLine(pen,17,17,25,25);
            g.Restore(state);

            return;
        }

        switch(node.Kind){
            case UnitKind.TextLiteral:
                Line(new(2,3),new(25,3),new(25,19),new(13,19),new(6,25),new(6,19),new(2,19),new(2,3));
                g.DrawLine(pen,7,11,20,11);
                break;
            case UnitKind.Event:
                g.FillPolygon(pen.Brush,new Point[]{new(16,0),new(3,16),new(11,16),new(8,28),new(24,10),new(15,10)});
                break;
            case UnitKind.Branch:
                Line(new(1,14),new(7,14),new(14,6),new(25,6));
                Line(new(7,14),new(14,22),new(25,22));
                foreach(int h in new[]{6,22})Line(new(21,h-4),new(25,h),new(21,h+4));
                break;
            case UnitKind.Return:
                Line(new(23,5),new(23,17),new(4,17));
                Line(new(11,10),new(4,17),new(11,24));
                break;
            case UnitKind.Morale:
                Line(new(4,25),new(4,3),new(14,6),new(24,3),new(24,15),new(14,18),new(4,15));
                break;
            case UnitKind.Value:case UnitKind.Param:
                Line(new(2,7),new(13,1),new(25,7),new(25,20),new(13,26),new(2,20),new(2,7),new(13,13),new(25,7));
                g.DrawLine(pen,13,13,13,26);
                break;
            case UnitKind.Number:case UnitKind.Decimal:g.FillEllipse(pen.Brush,3,3,22,22);break;
            case UnitKind.AtLeast:case UnitKind.AtMost:case UnitKind.Less:case UnitKind.Greater:
                bool gt=node.Kind is UnitKind.AtLeast or UnitKind.Greater;
                Line(new(gt?4:23,4),new(gt?23:4,12),new(gt?4:23,20));
                if(node.Kind is UnitKind.AtLeast or UnitKind.AtMost)g.DrawLine(pen,4,25,23,25);
                break;
            default:
                if(node.Spec.Group=="전투"){
                    for(int i=0;i<3;i++)g.FillRectangle(pen.Brush,3+i*8,17-i*6,5,8+i*6);
                }else{
                    using var icon=new Font("Segoe UI",21,FontStyle.Bold,GraphicsUnit.Pixel);
                    g.DrawString(node.Kind switch{UnitKind.Add=>"+",UnitKind.Subtract=>"−",UnitKind.Multiply=>"×",
                        UnitKind.Divide=>"÷",UnitKind.Percent=>"%",UnitKind.And=>"&",UnitKind.Or=>"∨",UnitKind.Not=>"!",
                        UnitKind.Modulo=>"%",UnitKind.Power=>"^",UnitKind.NotEqual=>"≠",
                        UnitKind.For or UnitKind.While or UnitKind.Repeat=>"↻",UnitKind.Equal=>"=",UnitKind.Toggle=>"⇄",
                        >=UnitKind.NumberToBool and <=UnitKind.NumberToText=>"→",
                        >=UnitKind.CityValue and <=UnitKind.WeatherValue or UnitKind.OfficerValue=>"#",_=>"ƒ"},icon,
                        pen.Brush,2,0);
                }

                break;
        }

        g.Restore(state);
    }

    protected override void OnPaint(PaintEventArgs e){
        var g=e.Graphics;
        float gap=16*scale;
        while(gap<9)gap*=2;
        using var grid=new SolidBrush(Color.FromArgb(31,31,33));
        using var major=new SolidBrush(Color.FromArgb(19,19,21));
        for(int i=(int)Math.Floor(-ox/gap);i*gap+ox<Width;i++)
            g.FillRectangle(i%8==0?major:grid,MathF.Floor(i*gap+ox+.5f),0,1,Height);
        for(int i=(int)Math.Floor(-oy/gap);i*gap+oy<Height;i++)
            g.FillRectangle(i%8==0?major:grid,0,MathF.Floor(i*gap+oy+.5f),Width,1);
        g.SmoothingMode=SmoothingMode.AntiAlias;
        g.TextRenderingHint=System.Drawing.Text.TextRenderingHint.AntiAliasGridFit;
        g.TranslateTransform(ox,oy);
        g.ScaleTransform(scale,scale);

        void Link(Point p,Point q,Color color){
            int bend=Math.Max(40,Math.Abs(q.X-p.X)/2);
            using var pen=new Pen(color,1.9f);
            g.DrawBezier(pen,p.X,p.Y,p.X+bend,p.Y,q.X-bend,q.Y,q.X,q.Y);
        }

        foreach(var w in Graph.Wires){
            var from=Graph.Get(w.From);
            Link(SocketAt(from,true,w.Output),SocketAt(Graph.Get(w.To),false,w.Input),
                Tint(from.Spec.Outputs[w.Output]));
        }

        if(drag is {} a){
            var unit=Graph.Get(a.Id);
            var pt=SocketAt(unit,a.Out,a.Index);
            var dest=World(mouse);
            Link(a.Out?pt:dest,a.Out?dest:pt,Tint((a.Out?unit.Spec.Outputs:unit.Spec.Inputs)[a.Index]));
        }

        using var title=new Font("맑은 고딕",14,FontStyle.Bold,GraphicsUnit.Pixel);
        using var normal=new Font("맑은 고딕",12,GraphicsUnit.Pixel);
        using var small=new Font("맑은 고딕",11,GraphicsUnit.Pixel);
        using var body=new SolidBrush(Color.FromArgb(61,61,64));
        using var head=new SolidBrush(Color.FromArgb(53,53,56));
        using var field=new SolidBrush(Color.FromArgb(38,38,41));
        using var dim=new SolidBrush(Color.FromArgb(194,194,200));
        using var shadow=new SolidBrush(Color.FromArgb(100,0,0,0));
        using var border=new Pen(Color.FromArgb(101,101,105));
        using var selected=new Pen(Color.FromArgb(112,196,252),1.6f);
        using var edge=new Pen(Color.FromArgb(24,24,26));
        using var center=new StringFormat{Alignment=StringAlignment.Center,LineAlignment=StringAlignment.Center};

        var hover=Hit(World(mouse));
        foreach(var n in Graph.Units){
            int x=n.X,y=n.Y,h=HeightOf(n),width=NodeWidth(n.Kind);
            var spec=n.Spec;
            using var accent=new SolidBrush(Accent(spec.Group));
            g.FillRectangle(shadow,x+3,y+4,width,h);
            g.FillRectangle(body,x,y,width,h);
            g.FillRectangle(head,x,y,width,49);
            g.FillRectangle(accent,x,y,width,3);
            g.DrawLine(edge,x,y+49,x+width,y+49);
            g.DrawLine(edge,x,y+h-9,x+width,y+h-9);
            g.DrawRectangle(n.Id==Selected?selected:border,x,y,width,h);
            Symbol(g,n,x+10,y+12);
            g.DrawString(spec.Group,small,dim,x+44,y+6);
            g.DrawString(spec.Name,title,Brushes.White,x+43,y+21);
            if(PicksOfficer(n.Kind,0)&&Editable(n,0)&&Officers.Portrait(n.A) is {} face)
                g.DrawImage(face,x+width-48,y+4,44,44);

            if(Options.TryGetValue(n.Kind,out var choices)){
                g.FillRectangle(field,x+9,y+55,118,22);
                g.DrawString(choices.GetValueOrDefault(n.A,"미설치 "+n.A),normal,Brushes.White,
                    new RectangleF(x+13,y+57,99,20));
                if(n.Kind!=UnitKind.Toggle)
                    g.FillPolygon(dim,new Point[]{new(x+111,y+64),new(x+120,y+64),new(x+115,y+69)});
            }

            if(n.Choices!=null){
                int top=QueryTop(n);
                var rows=Rows(n);
                g.FillRectangle(field,x+7,top-11,width-14,23);
                g.DrawString(expanded==n.Id?"▴  항목 접기":n.Changes?"▾  변경 항목 선택":"▾  조회 항목 선택",normal,
                    Brushes.White,x+13,top-9);
                using var check=new Pen(Color.FromArgb(26,48,48),1.8f);
                using var off=new Pen(Color.FromArgb(161,161,166));

                for(int r=0;r<rows.Length;r++){
                    int i=rows[r],cy=top+28*(r+1);
                    bool on=n.Checked(i);
                    if(on){
                        g.FillRectangle(accent,x+12,cy-6,13,13);
                        g.DrawLines(check,new Point[]{new(x+14,cy),new(x+17,cy+3),new(x+23,cy-3)});
                    }else g.DrawRectangle(off,x+12,cy-6,13,13);

                    g.DrawString(n.FieldName(i),normal,
                        !Graph.Available(n.Choices[i])?Brushes.Salmon:on?Brushes.White:dim,x+30,cy-9);
                }
            }

            foreach(bool output in new[]{false,true}){
                string pins=output?spec.Outputs:spec.Inputs;
                for(int i=0;i<pins.Length;i++){
                    if(!n.HasPin(output,i))continue;
                    if(HiddenReturn(n,i))continue;

                    Point pt=SocketAt(n,output,i);
                    bool connected=Graph.Wires.Any(w=>output?w.From==n.Id&&w.Output==i:w.To==n.Id&&w.Input==i);
                    char type=pins[i];
                    using var brush=new SolidBrush(Tint(type));
                    using var outline=new Pen(brush,1.4f);
                    if(hover==new Socket(n.Id,output,i))g.DrawEllipse(outline,pt.X-9,pt.Y-9,18,18);

                    if(type=='f'){
                        Point[] tri=[new(pt.X-4,pt.Y-6),new(pt.X+6,pt.Y),new(pt.X-4,pt.Y+6)];
                        g.FillPolygon(connected?brush:field,tri);
                        g.DrawPolygon(outline,tri);
                        int left=output?x+width-21:x+7;
                        using var arrow=new Pen(Lime,2.4f){EndCap=LineCap.ArrowAnchor};
                        g.DrawLine(arrow,left,pt.Y,left+14,pt.Y);
                    }else{
                        g.FillEllipse(connected?brush:field,pt.X-5,pt.Y-5,10,10);
                        g.DrawEllipse(outline,pt.X-5,pt.Y-5,10,10);
                        if(!n.Changes)g.FillEllipse(brush,(output?x+width-17:x+8),pt.Y-4,8,8);
                    }

                    if(type=='s'&&n.Kind!=UnitKind.NumberToText){
                        var area=output?TextBoxArea(n):new Rectangle(x+22,pt.Y-11,width-30,22);
                        if(output)g.FillRectangle(field,area);
                        string text=!output&&connected?"대사 · 연결됨":string.IsNullOrWhiteSpace(n.Line)
                            ?(output?"대사 입력":"대사"):n.Line;

                        using var format=
                            new StringFormat{FormatFlags=StringFormatFlags.NoWrap,
                                Trimming=StringTrimming.EllipsisCharacter,LineAlignment=StringAlignment.Center};

                        g.DrawString(text,normal,connected||!string.IsNullOrWhiteSpace(n.Line)?Brushes.White:dim,
                            area,format);
                        continue;
                    }

                    if(output&&n.Choices!=null)continue;

                    string label=n.Changes?(i==0?"실행":""):output?n.Kind switch{
                        UnitKind.For or UnitKind.While or UnitKind.Repeat=>i==0?"본문":"완료",
                        UnitKind.Branch=>i==0?"참":"거짓",
                        UnitKind.Number or UnitKind.Decimal or UnitKind.OfficerValue or UnitKind.NumberToBool=>"",
                        _ when Options.ContainsKey(n.Kind)=>"",
                        _=>type=='b'?"판정":type=='n'?"값":type=='s'?"글":"실행"
                    }:n.InputLabel(i);
                    g.DrawString(label,normal,dim,output?x+width-24-g.MeasureString(label,normal).Width:x+22,pt.Y-9);
                    if(n.Changes&&i>0&&connected)
                        g.DrawString("연결됨",small,dim,InputBox(n,i),center);
                    if((!output||n.Constant)&&Editable(n,i)){
                        var box=InputBox(n,i);
                        g.FillRectangle(field,box);
                        g.DrawRectangle(edge,box);
                        if(InputOptions(n.Kind,i) is {} names){
                            int value=n.ValueAt(i);
                            string choice=names.GetValueOrDefault(value,value==0?"선택":$"번호 {value}");
                            if(PicksOfficer(n.Kind,i)&&names.ContainsKey(value))choice+=$" {value}";
                            g.DrawString(choice,normal,Brushes.White,
                                new Rectangle(box.X,box.Y,box.Width-14,box.Height),center);

                            int right=box.Right-9,mid=box.Top+9;
                            g.FillPolygon(dim,new Point[]{new(right-4,mid-2),new(right+4,mid-2),new(right,mid+3)});
                        }else g.DrawString(n.ValueText(i),normal,Brushes.White,box,center);
                    }
                }
            }
        }
    }
}
