using System.Text.Json;

namespace Wind;

sealed partial class Editor
{
#if EDITOR_TESTS
    readonly string graphLayoutPath=Path.Combine(Path.GetTempPath(),"PungunEditorTests","graph-layout.txt");
#else
    readonly string graphLayoutPath=
        Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
        "PungunEditor","graph-layout.txt");
#endif

    sealed record GraphSession(string Game,string Effect,bool HideSide,bool Preview,
        Dictionary<string,GraphCanvas.ViewState>? Views,Dictionary<string,FlowGraph>? Drafts=null);

    void EditGraph(ModText source){
        using var win=ToolWindow("루아 효과 제작");
        string windowTitle=win.Text;
        win.ClientSize=new(1250,810);
        win.MinimumSize=new(1010,700);
        win.KeyPreview=true;

        Color surface=Color.FromArgb(42,42,45),light=Color.FromArgb(220,229,240),mint=Color.FromArgb(157,219,103);
        win.BackColor=surface;
        win.ForeColor=light;
        var canvas=new GraphCanvas();
        canvas.LoadTroops(traitGame);

        var choose=TraitPicker(new object[]{"새 효과"}.Concat(EffectGraph.Read(source.Original!)));
        choose.Width=165;

        void StyleField(Control c){
            c.BackColor=Color.FromArgb(29,29,32);
            c.ForeColor=light;
            if(c is ComboBox box)box.FlatStyle=FlatStyle.Flat;
            if(c is TextBox t)t.BorderStyle=BorderStyle.FixedSingle;
        }

        StyleField(choose);
        choose.Margin=new Padding(4,6,4,0);
        var top=new FlowLayoutPanel{Dock=DockStyle.Top,AutoSize=true,Padding=new Padding(9,10,0,6),BackColor=surface};
        var side=new Panel{Name="nodeSide",Dock=DockStyle.Right,Width=300};
        var content=new Panel{Dock=DockStyle.Fill,Padding=new Padding(9,0,11,8)};
        var inspect=new FlowLayoutPanel{Name="nodeInspector",Dock=DockStyle.Top,Height=296,AutoScroll=true,
            FlowDirection=FlowDirection.TopDown,WrapContents=false};
        var filter=new NodeSearchBox{AccessibleName="노드 검색"};
        var library=new ListBox{Dock=DockStyle.Fill,BackColor=surface,ForeColor=light,BorderStyle=BorderStyle.None,
            IntegralHeight=false};
        StyleField(filter);

        void StyleList(ListBox list){
            list.DrawMode=DrawMode.OwnerDrawFixed;
            list.ItemHeight=29;

            list.DrawItem+=(_,e)=>{
                if(e.Index<0)return;

                var spec=(UnitSpec)list.Items[e.Index];
                using var bg=new SolidBrush((e.State&DrawItemState.Selected)!=0?Color.FromArgb(63,71,82):surface);
                e.Graphics.FillRectangle(bg,e.Bounds);
                var color=GraphCanvas.Accent(spec.Group);
                using var dot=new SolidBrush(color);

                int x=e.Bounds.Left,y=e.Bounds.Top;
                int S(int v)=>(int)Math.Round(v*e.Bounds.Height/29f);
                e.Graphics.FillEllipse(dot,x+S(6),y+S(10),S(8),S(8));
                TextRenderer.DrawText(e.Graphics,spec.Group,list.Font,new Point(x+S(20),y+S(4)),color);
                TextRenderer.DrawText(e.Graphics,spec.Name,list.Font,new Point(x+S(73),y+S(4)),light);
            };
        }

        StyleList(library);
        var preview=new TextBox{Dock=DockStyle.Bottom,Height=174,ReadOnly=true,Multiline=true,
            ScrollBars=ScrollBars.Both,
            WordWrap=false,BorderStyle=BorderStyle.None,BackColor=Color.FromArgb(25,25,27),ForeColor=mint,Font=Face(9)};

        Label Caption(string text,int height=34)=>new(){Text=text,Height=height,Width=212,ForeColor=light,
            TextAlign=ContentAlignment.MiddleLeft,Font=Face(9,true),Dock=DockStyle.Top};
        var note=Caption("",36);
        note.Dock=DockStyle.Bottom;
        note.Padding=new Padding(12,0,0,0);

        var summary=Caption("");
        summary.BackColor=Color.FromArgb(34,34,37);
        summary.ForeColor=Color.Silver;
        summary.Padding=new Padding(10,0,0,0);
        summary.Text="   실행  ▸     숫자  ●     논리  ●     문자열  ●      배경 우클릭 또는 Shift+A 로 노드 검색     ·     연결점 우클릭으로 해제";

        var previewBar=Caption("   생성된 루아");
        previewBar.Dock=DockStyle.Bottom;
        preview.Visible=previewBar.Visible=false;
        var middle=new Panel{Dock=DockStyle.Fill};
        middle.Controls.AddRange([canvas,summary,previewBar,preview]);

        const float defaultWidth=300,defaultHeight=296;
        float preferredWidth=defaultWidth,preferredHeight=defaultHeight;
        var culture=System.Globalization.CultureInfo.InvariantCulture;

        try{
            if(File.Exists(graphLayoutPath)&&File.ReadAllLines(graphLayoutPath) is [var width,var height]&&
               float.TryParse(width,culture,out float w)&&w is >=238 and <=100000&&
               float.TryParse(height,culture,out float h)&&h is >=110 and <=100000){
                preferredWidth=w;
                preferredHeight=h;
            }
        }catch(Exception error) when(error is IOException or UnauthorizedAccessException){
            System.Diagnostics.Trace.WriteLine(error.Message);
        }

        void SaveLayout(){
            try{
                Directory.CreateDirectory(Path.GetDirectoryName(graphLayoutPath)!);
                File.WriteAllLines(graphLayoutPath,
                    new[]{preferredWidth.ToString("R",culture),preferredHeight.ToString("R",culture)});
            }catch(Exception error) when(error is IOException or UnauthorizedAccessException){
                Warn("패널 크기를 저장하지 못했습니다. "+error.Message);
            }
        }

        int Pixels(float v)=>(int)Math.Round(v*win.LayoutRatio);
        void FitSide(){
            if(win.WindowState==FormWindowState.Minimized)return;
            side.Width=Math.Clamp(Pixels(preferredWidth),Pixels(238),
                Math.Max(Pixels(238),win.ClientSize.Width-Pixels(400)));
            inspect.Height=
                Math.Clamp(Pixels(preferredHeight),Pixels(110),Math.Max(Pixels(110),side.Height-Pixels(196)));
        }

        Panel Divider(bool vertical){
            var bar=new Panel{
                Name=vertical?"sideWidth":"inspectorHeight",AccessibleName=vertical?"오른쪽 너비 조절":"속성 높이 조절",
                Dock=vertical?DockStyle.Left:DockStyle.Top,Size=new Size(8,8),
                Cursor=vertical?Cursors.VSplit:Cursors.HSplit,BackColor=Color.FromArgb(28,28,31)
            };

            bar.SizeChanged+=(_,_)=>bar.Invalidate();
            bar.Paint+=(_,e)=>{
                int x=bar.Width/2,y=bar.Height/2,r=Pixels(17);
                using var pen=new Pen(Color.FromArgb(106,108,115),Math.Max(2,Pixels(2)));
                if(vertical)e.Graphics.DrawLine(pen,x,y-r,x,y+r);
                else e.Graphics.DrawLine(pen,x-r,y,x+r,y);
            };

            bar.MouseEnter+=(_,_)=>bar.BackColor=Color.FromArgb(68,95,123);
            bar.MouseLeave+=(_,_)=>bar.BackColor=Color.FromArgb(28,28,31);
            int offset=0;
            bool resized=false;

            bar.MouseDown+=(_,e)=>{
                if(e.Button!=MouseButtons.Left)return;
                offset=vertical?e.X:e.Y;
                bar.Capture=true;
            };

            bar.MouseMove+=(_,e)=>{
                if(!bar.Capture||e.Button!=MouseButtons.Left)return;

                if(vertical)preferredWidth=(side.Width+offset-e.X)/win.LayoutRatio;
                else preferredHeight=(inspect.Height+e.Y-offset)/win.LayoutRatio;
                FitSide();
                if(vertical)preferredWidth=Math.Max(238,side.Width/win.LayoutRatio);
                else preferredHeight=Math.Max(110,inspect.Height/win.LayoutRatio);
                resized=true;
            };

            bar.MouseCaptureChanged+=(_,_)=>{
                if(bar.Capture||!resized)return;
                resized=false;
                SaveLayout();
            };

            bar.MouseUp+=(_,_)=>bar.Capture=false;
            bar.MouseDoubleClick+=(_,e)=>{
                if(e.Button!=MouseButtons.Left)return;

                if(vertical)preferredWidth=defaultWidth;
                else preferredHeight=defaultHeight;
                FitSide();
                SaveLayout();
            };

            return bar;
        }

        content.Controls.AddRange([library,filter.Framed(DockStyle.Top),Caption("노드 목록   ·   두 번 눌러 추가",38),
            Divider(false),inspect]);
        side.Controls.AddRange([content,Divider(true)]);
        win.Controls.AddRange([middle,side,top,note]);

        Button Command(string label,int width,Action run,bool accent=false){
            var b=new Button{Text=label,Width=width,Height=33,FlatStyle=FlatStyle.Flat,
                BackColor=accent?mint:Color.FromArgb(60,60,65),ForeColor=accent?Color.FromArgb(17,35,36):light,
                Font=Face(9,true),Cursor=Cursors.Hand};

            b.FlatAppearance.BorderSize=0;
            b.Click+=(_,_)=>run();
            return b;
        }

        string id="";
        bool dirty=false,changing=false;
        int selected=0;
        string name="";
        string? description=null;

        void Warn(string text){
            note.ForeColor=Color.FromArgb(255,189,117);
            note.Text=text;
        }

        void UpdateCode(){
            win.Text=dirty?windowTitle+" · 작성 중":windowTitle;
            try{
                preview.Text=canvas.Graph.Compile(id,name==""?"새 효과":name,description).Replace("\n","\r\n");
                note.ForeColor=light;
                note.Text=$"{canvas.Graph.Units.Count}개 노드   ·   {canvas.Graph.Wires.Count}개 연결      |      휠로 확대 · 빈 곳을 끌어 이동 · 숫자와 문자열은 칸을 눌러 편집";
            }catch(InvalidDataException e){
                preview.Text="";
                Warn(e.Message);
            }
        }

        bool sizing=false;
        void FitFields(){
            if(sizing||inspect.ClientSize.Width<=0)return;

            sizing=true;
            inspect.SuspendLayout();

            foreach(Control field in inspect.Controls){
                int width=Math.Max(1,inspect.ClientSize.Width-field.Margin.Horizontal);
                field.Width=width;
                if(field is Label label)
                    label.Height=Math.Max(Pixels(32),label.GetPreferredSize(new Size(width,0)).Height+Pixels(5));
                if(field is FlowLayoutPanel row){
                    var number=row.Controls[1];
                    number.Width=Math.Max(1,
                        width-row.Controls[0].Width-row.Controls[0].Margin.Horizontal-number.Margin.Horizontal);
                    row.Height=Math.Max(row.Controls[0].Height+row.Controls[0].Margin.Vertical,
                        number.Height+number.Margin.Vertical);
                }
            }

            inspect.ResumeLayout(true);
            sizing=false;
        }

        inspect.ClientSizeChanged+=(_,_)=>FitFields();
        win.Resize+=(_,_)=>FitSide();
        side.SizeChanged+=(_,_)=>FitSide();

        void Inspector(){
            inspect.SuspendLayout();
            while(inspect.Controls.Count>0)inspect.Controls[0].Dispose();
            if(canvas.Selected==0){
                var help=Caption("노드를 선택하세요",40);
                help.Dock=DockStyle.None;
                var hint=Caption(
                    "삼각형은 실행 순서입니다.\n파란 점은 숫자, 보라색 점은 논리값입니다.\n분홍색은 문자열입니다. 같은 색끼리 연결하세요.",128);
                hint.Dock=DockStyle.None;
                inspect.Controls.AddRange([help,hint]);
            }else{
                var unit=canvas.Graph.Get(canvas.Selected);
                var heading=Caption(unit.Spec.Group+"   /   "+unit.Spec.Name,36);
                heading.Dock=DockStyle.None;
                inspect.Controls.Add(heading);

                var description=
                    Caption(unit.Kind is UnitKind.Return or UnitKind.Event?canvas.Graph.ReturnHelp
                        :FlowGraph.Explain(unit.Kind),69);
                description.Dock=DockStyle.None;
                description.Font=win.Font;
                description.ForeColor=Color.Silver;
                description.TextAlign=ContentAlignment.TopLeft;
                inspect.Controls.Add(description);

                if(canvas.Options.TryGetValue(unit.Kind,out var options)){
                    var values=options.Keys.ToList();
                    if(!options.ContainsKey(unit.A))values.Add(unit.A);
                    var events=TraitPicker(values.Select(k=>options.GetValueOrDefault(k,"미설치")+"   ·   "+k));
                    StyleField(events);
                    events.Width=207;
                    events.SelectedIndex=values.IndexOf(unit.A);

                    events.SelectedIndexChanged+=(_,_)=>{
                        canvas.Replace(unit with{A=values[events.SelectedIndex]});
                        if(unit.Kind==UnitKind.Event){
                            description.Text=canvas.Graph.ReturnHelp;
                            FitFields();
                        }
                    };

                    inspect.Controls.Add(events);
                    if(unit.Kind!=UnitKind.Event)inspect.Controls.Add(Command("노드 삭제",136,canvas.DeleteSelected));
                }else{
                    if(unit.Kind is UnitKind.TextLiteral or UnitKind.ShowLine or UnitKind.CityName||
                        canvas.Graph.Speech&&unit.Kind is (UnitKind.Return or UnitKind.ReturnBool)){
                        string prompt=unit.Kind==UnitKind.CityName?"도시 이름":"발동 대사";
                        var speech=new TextBox{Width=207,PlaceholderText=prompt,AccessibleName=prompt,
                            Text=unit.Line??"",MaxLength=200};
                        int linePin=unit.Spec.Inputs.IndexOf('s');
                        if(linePin>=0&&canvas.Graph.Wires.Any(w=>w.To==unit.Id&&w.Input==linePin)){
                            speech.Text="연결한 노드의 글을 사용";
                            speech.ReadOnly=true;
                        }

                        StyleField(speech);
                        speech.TextChanged+=(_,_)=>canvas.Replace(canvas.Graph.Get(unit.Id) with{Line=speech.Text});
                        inspect.Controls.Add(speech);
                        if(!canvas.Graph.LineOnly&&unit.Kind is (UnitKind.Return or UnitKind.ReturnBool)){
                            var badge=new TextBox{Width=207,PlaceholderText="대사 명패 (선택)",
                                AccessibleName="대사 명패",Text=unit.Caption??"",MaxLength=30};
                            StyleField(badge);
                            badge.TextChanged+=(_,_)=>
                                canvas.Replace(canvas.Graph.Get(unit.Id) with{Caption=badge.Text});
                            inspect.Controls.Add(badge);
                        }
                    }

                    for(int i=0;i<(unit.Constant?1:unit.Spec.Inputs.Length);i++){
                        if(!unit.HasPin(false,i))continue;
                        if(!unit.Constant&&
                            (unit.Spec.Inputs[i]!='n'||canvas.Graph.Wires.Any(w=>w.To==unit.Id&&w.Input==i)))continue;
                        if(unit.Kind==UnitKind.Return&&canvas.Graph.LineOnly&&unit.B==0)continue;

                        int index=i;
                        var row=new FlowLayoutPanel{Width=214,Height=35,WrapContents=false,Margin=Padding.Empty};
                        var title=Caption(unit.InputLabel(i),28);
                        title.Width=78;
                        title.Dock=DockStyle.None;

                        if(canvas.InputOptions(unit.Kind,index) is {} names){
                            if(GraphCanvas.PicksOfficer(unit.Kind,index)){
                                int officer=unit.ValueAt(index);
                                Button pick=null!;
                                pick=Command($"{canvas.Officers.Label(officer)}   ·   {officer}",110,()=>
                                    canvas.PickOfficer(unit.Id,
                                        canvas.PointToClient(pick.PointToScreen(new(0,pick.Height)))));
                                pick.AccessibleName=title.Text;
                                row.Controls.AddRange([title,pick]);
                                inspect.Controls.Add(row);
                                inspect.Controls.Add(new PictureBox{AccessibleName="무장 초상화",Height=96,Width=207,
                                    SizeMode=PictureBoxSizeMode.Zoom,Image=canvas.Officers.Portrait(officer)});
                                continue;
                            }

                            var keys=names.Keys.ToList();
                            int current=unit.ValueAt(index);
                            if(!names.ContainsKey(current))keys.Add(current);
                            var picker=TraitPicker(keys.Select(k=>
                                names.TryGetValue(k,out var label)?$"{label}   ·   {k}":k==0?"선택":$"번호 {k}"));
                            picker.AccessibleName=title.Text;
                            picker.Width=110;
                            StyleField(picker);
                            picker.SelectedIndex=keys.IndexOf(current);
                            picker.SelectedIndexChanged+=(_,_)=>
                                canvas.Replace(canvas.Graph.Get(unit.Id).WithValue(index,keys[picker.SelectedIndex]));
                            row.Controls.AddRange([title,picker]);
                            inspect.Controls.Add(row);
                            continue;
                        }

                        bool real=unit.Kind==UnitKind.Decimal;
                        var value=new NumericUpDown{Minimum=real?-1000000:int.MinValue,
                            Maximum=real?1000000:int.MaxValue,
                            DecimalPlaces=real?3:0,Increment=real?0.1m:1,Value=real?unit.Real:unit.ValueAt(i),
                            Width=unit.Changes?108:136};

                        StyleField(value);
                        value.ValueChanged+=(_,_)=>{
                            var live=canvas.Graph.Get(unit.Id);
                            canvas.Replace(real
                                ?live with{Real=decimal.Round(value.Value,3,MidpointRounding.AwayFromZero)}
                                :live.WithValue(index,(int)value.Value));
                        };

                        row.Controls.AddRange([title,value]);
                        inspect.Controls.Add(row);
                    }

                    inspect.Controls.Add(Command("노드 삭제",136,canvas.DeleteSelected));
                }
            }

            void SizeFields(Control panel){
                foreach(Control c in panel.Controls){
                    c.Margin=new Padding((int)Math.Round(3*win.LayoutRatio));
                    if(c is FlowLayoutPanel row){
                        row.Margin=Padding.Empty;
                        SizeFields(row);
                    }

                    if(c is Label or Button)c.Font=win.GraphFont(c.Font.Bold);
                    if(c is ComboBox box)box.DropDownWidth=(int)(385*win.LayoutRatio);
                    c.Size=new Size((int)Math.Round(c.Width*win.LayoutRatio),(int)Math.Round(c.Height*win.LayoutRatio));
                }
            }

            SizeFields(inspect);
            FitFields();
            inspect.ResumeLayout(true);
        }

        win.ScaleChanged+=()=>{
            FitSide();
            Inspector();
            canvas.SetLayoutRatio(win.LayoutRatio);
        };

        var drafts=new Dictionary<string,FlowGraph>();
        var histories=new Dictionary<string,GraphCanvas.EditHistory>();
        string CurrentKey()=>selected==0?"":id;

        void Load(EffectGraph? graph){
            changing=true;
            id=graph?.Id??"s8.lua-effect.wind-"+Guid.NewGuid().ToString("N");
            name=graph?.Name??"";
            description=graph?.Description;

            string key=CurrentKey();
            dirty=drafts.TryGetValue(key,out var draft);
            canvas.LoadGraph(draft?.Copy()??FlowGraph.From(graph));
            if(histories.TryGetValue(key,out var history))canvas.RestoreHistory(history);
            changing=false;
        }

        int shownMoment=-1;
        canvas.Updated=changed=>{
            int moment=canvas.Graph.Units.Single(u=>u.Kind==UnitKind.Event).A;
            if(shownMoment!=moment){
                shownMoment=moment;
                Populate(library,filter.Text);
            }

            if(changed&&!changing)dirty=true;
            if(canvas.Selected==0||!inspect.ContainsFocus||!changed)Inspector();
            UpdateCode();
        };

        canvas.Edit=_=>{
            var field=inspect.Controls.Cast<Control>().SelectMany(c=>c.Controls.Cast<Control>().Prepend(c))
                .FirstOrDefault(c=>c is NumericUpDown or ComboBox or TextBox);
            field?.Focus();
            if(field is NumericUpDown v)v.Select(0,v.Text.Length);
        };

        canvas.Notice=Warn;
        using var tips=new ToolTip{InitialDelay=360,ReshowDelay=100,AutoPopDelay=8000};
        int hovered=-1;

        library.MouseMove+=(_,e)=>{
            int i=library.IndexFromPoint(e.Location);
            if(i==hovered)return;

            hovered=i;
            tips.SetToolTip(library,
                i<0?"":FlowGraph.Explain(FlowGraph.Library.Single(k=>k.Value==(UnitSpec)library.Items[i]).Key));
        };

        void Populate(ListBox target,string text){
            target.BeginUpdate();
            target.Items.Clear();
            foreach(var pair in FlowGraph.MenuEntries)
                if(canvas.Graph.Matches(pair.Key,text))
                    target.Items.Add(pair.Value);
            if(target.Items.Count>0)target.SelectedIndex=0;
            target.EndUpdate();
        }

        void AddNode(ListBox target,Point p){
            if(target.SelectedItem is UnitSpec spec)canvas.Insert(FlowGraph.Library.Single(k=>k.Value==spec).Key,p);
        }

        filter.TextChanged+=(_,_)=>Populate(library,filter.Text);
        library.DoubleClick+=(_,_)=>AddNode(library,canvas.Center);

        filter.KeyDown+=(_,e)=>{
            if(e.KeyCode==Keys.Enter){
            e.SuppressKeyPress=true;
            AddNode(library,canvas.Center);
        }};

        Populate(library,"");
        using var popup=new NodeMenu(canvas);
        canvas.NodePicker=popup;
        var views=new Dictionary<string,GraphCanvas.ViewState>();
        string oldPath=Path.ChangeExtension(graphLayoutPath,"view.json");
        var gameKey=Convert.ToHexString(System.Security.Cryptography.SHA256.HashData(
            System.Text.Encoding.UTF8.GetBytes(traitGame.ToUpperInvariant())))[..24];
        string viewPath=Path.ChangeExtension(graphLayoutPath,gameKey+".view.json");

        bool Remember(){
            string key=CurrentKey();
            views[key]=canvas.CaptureView();
            if(dirty){
                drafts[key]=canvas.Graph.Copy();
                histories[key]=canvas.CaptureHistory();
            }

            var snapshot=new GraphSession(traitGame,CurrentKey(),!side.Visible,preview.Visible,views,drafts);
            try{
                Directory.CreateDirectory(Path.GetDirectoryName(viewPath)!);
                string temp=viewPath+".tmp";
                File.WriteAllText(temp,JsonSerializer.Serialize(snapshot));
                File.Move(temp,viewPath,true);

                return true;
            }catch(Exception error) when(error is IOException or UnauthorizedAccessException){
                Warn("임시 저장에 실패했습니다. "+error.Message);
                return false;
            }
        }

        choose.SelectedIndexChanged+=(_,_)=>{
            if(changing)return;

            if(!Remember()){
                changing=true;
                choose.SelectedIndex=selected;
                changing=false;

                return;
            }

            selected=choose.SelectedIndex;
            Load(choose.SelectedItem as EffectGraph);
            if(views.TryGetValue(CurrentKey(),out var view))canvas.RestoreView(view);
        };

        void SaveGraph(){
            using var dialog=new WindWindow{
                Text="효과 저장",Font=win.Font,StartPosition=FormStartPosition.CenterParent,
                MaximizeBox=false,MinimizeBox=false,ClientSize=new(500,330),Padding=new Padding(18),
                AutoScaleMode=AutoScaleMode.Dpi,AutoScaleDimensions=new SizeF(96,96)
            };

            var title=new TextBox{Name="effectName",AccessibleName="효과 이름",Text=name,MaxLength=60,
                Dock=DockStyle.Fill};
            var details=new TextBox{Name="effectDescription",AccessibleName="효과 설명",Text=description??"",
                Multiline=true,Dock=DockStyle.Fill,
                ScrollBars=ScrollBars.Vertical,PlaceholderText="배정값은 {value}, 매개변수는 {param}으로 표시됩니다."};

            var titleFrame=new Panel{Dock=DockStyle.Top,Height=title.PreferredHeight+4,Padding=new Padding(2)};
            var detailsFrame=new Panel{Dock=DockStyle.Fill,Padding=new Padding(2)};
            titleFrame.Controls.Add(title);
            detailsFrame.Controls.Add(details);

            var titleLabel=Caption("효과 이름");
            var detailsLabel=Caption("효과 설명",38);
            var save=ActionButton("저장",94,()=>dialog.DialogResult=DialogResult.OK,true);
            var cancel=ActionButton("취소",90,()=>dialog.DialogResult=DialogResult.Cancel);
            var actions=new FlowLayoutPanel{Dock=DockStyle.Bottom,Height=52,Padding=new Padding(0,12,0,0),
                FlowDirection=FlowDirection.RightToLeft};
            actions.Controls.AddRange([save,cancel]);
            dialog.Controls.AddRange([detailsFrame,detailsLabel,titleFrame,titleLabel,actions]);
            dialog.AcceptButton=save;
            dialog.CancelButton=cancel;

            void UpdateRequiredFields(object? sender,EventArgs args){
                bool missingName=string.IsNullOrWhiteSpace(title.Text);
                bool missingDescription=string.IsNullOrWhiteSpace(details.Text);
                var warning=Shade(0xFF7777,0xBF2525);
                titleFrame.BackColor=missingName?warning:dialog.BackColor;
                detailsFrame.BackColor=missingDescription?warning:dialog.BackColor;
                titleLabel.Text=missingName?"효과 이름을 입력하세요.":"효과 이름";
                detailsLabel.Text=missingDescription?"효과 설명을 입력하세요.":"효과 설명";
                titleLabel.ForeColor=missingName?warning:Ink;
                detailsLabel.ForeColor=missingDescription?warning:Ink;
                save.Enabled=!missingName&&!missingDescription;
            }

            title.TextChanged+=UpdateRequiredFields;
            details.TextChanged+=UpdateRequiredFields;
            dialog.Shown+=UpdateRequiredFields;

            dialog.Shown+=(_,_)=>{
                title.Focus();
                title.SelectAll();
            };

            if(dialog.ShowDialog(win)!=DialogResult.OK)return;

            try{
                var graph=new EffectGraph(id,title.Text.Trim(),0,0,[]){
                    Flow=canvas.Graph.Copy(),Description=details.Text.Trim()
                };

                Transactions.WithWriteLock(()=>{
                    source.Write(graph.Merge(source.Original!));
                    return true;
                });
                drafts.Remove(CurrentKey());
                histories.Remove(CurrentKey());
                name=graph.Name;
                description=graph.Description;
                changing=true;

                if(selected==0){
                    views.Remove("");
                    selected=choose.Items.Add(graph);
                    choose.SelectedIndex=selected;
                }
                else choose.Items[selected]=graph;

                changing=false;
                dirty=false;
                UpdateCode();
                if(!Remember())return;

                note.ForeColor=mint;
                note.Text="저장 완료   ·   기재 편집에서 ‘루아  "+graph.Name+"’을 선택하세요.";
            }catch(Exception e){Warn(e.Message);}
        }

        void NewGraph(){
            if(selected!=0)choose.SelectedIndex=0;
            else if(!dirty)Load(null);
            else Warn("새 효과를 작성 중입니다. 먼저 저장하거나 임시본을 버리세요.");
            canvas.Focus();
        }

        void DiscardDraft(){
            if(!dirty||!Confirm("현재 효과의 임시 작업을 버리고 마지막 저장 상태로 되돌릴까요?"))return;

            drafts.Remove(CurrentKey());
            histories.Remove(CurrentKey());
            Load(choose.SelectedItem as EffectGraph);
            Remember();
        }

        top.Controls.AddRange([choose,Command("새로 작성",94,NewGraph),Command("효과 저장",102,SaveGraph,true),
            Command("실행 취소",92,()=>canvas.History(false)),Command("다시 실행",92,()=>canvas.History(true)),
            Command("전체 보기",92,canvas.Fit),Command("노드 목록",94,()=>{
                side.Visible=!side.Visible;
                canvas.Fit();
            }),Command("루아 코드",94,()=>{
                preview.Visible=previewBar.Visible=!preview.Visible;
                canvas.Fit();
            }),
            Command("임시본 버리기",126,DiscardDraft)]);
        win.KeyDown+=(_,e)=>{
            if(e.Control&&e.KeyCode==Keys.S){
                if(canvas.ContainsFocus)canvas.Focus();
                SaveGraph();
                e.SuppressKeyPress=true;
            }

            if(!canvas.Focused)return;

            if(e.KeyData==(Keys.Shift|Keys.A)){
                var at=canvas.PointToClient(Cursor.Position);
                if(!canvas.ClientRectangle.Contains(at))at=new(canvas.Width/2,canvas.Height/2);
                canvas.OpenPicker(at);
                e.SuppressKeyPress=true;
            }

            if(e.KeyCode==Keys.Delete)canvas.DeleteSelected();
            if(e.Control&&e.KeyCode is Keys.Z or Keys.Y)canvas.History(e.KeyCode==Keys.Y);
            if(e.KeyCode==Keys.F)canvas.Fit();
        };

        try{
            string readPath=File.Exists(viewPath)?viewPath:oldPath;
            if(File.Exists(readPath)){
                using var file=JsonDocument.Parse(File.ReadAllText(readPath));
                var session=file.RootElement.Deserialize<GraphSession>();
                if(session?.Effect!=null&&string.Equals(session.Game,traitGame,StringComparison.OrdinalIgnoreCase)){
                    // 이전 파일은 마지막 효과의 좌표를 최상위에 저장했다.
                    var stored=session.Views??
                        new(){[session.Effect]=file.RootElement.Deserialize<GraphCanvas.ViewState>()!};
                    for(int i=0;i<choose.Items.Count;i++){
                        string key=(choose.Items[i] as EffectGraph)?.Id??"";
                        if(key==session.Effect)selected=i;
                        if(session.Drafts?.TryGetValue(key,out var draft)==true&&
                            draft is {Units:not null,Wires:not null}){
                            draft.Validate();
                            drafts[key]=draft;
                        }

                        if(stored.TryGetValue(key,out var view)&&view is {Zoom:>0 and <=4}&&
                           float.IsFinite(view.X)&&float.IsFinite(view.Y))views[key]=view;
                    }

                    changing=true;
                    choose.SelectedIndex=selected;
                    changing=false;
                    side.Visible=!session.HideSide;
                    preview.Visible=previewBar.Visible=session.Preview;
                }
            }
        }catch(Exception error) when(error is IOException or UnauthorizedAccessException or JsonException
            or InvalidDataException){
            System.Diagnostics.Trace.WriteLine(error.Message);
        }

        win.FormClosing+=(_,e)=>{
            canvas.Focus();
            if(!Remember())e.Cancel=!Confirm("임시 저장에 실패했습니다. 저장되지 않은 작업을 버리고 닫을까요?");
        };

        win.Shown+=(_,_)=>{
            FitSide();
            FitFields();
            canvas.SetLayoutRatio(win.LayoutRatio);
            if(views.TryGetValue(selected==0?"":id,out var previous))canvas.RestoreView(previous);
            else canvas.Fit();
            canvas.Focus();
        };

        Load(choose.SelectedItem as EffectGraph);
        win.ShowDialog(this);
    }
}
