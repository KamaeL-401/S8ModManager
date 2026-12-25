using S8.GameScripts;

namespace Wind;

sealed partial class Editor
{
    readonly Button traitTool=ActionButton("기재 편집",104,()=>{},true),
        graphTool=ActionButton("루아 효과 제작",134,()=>{},true);
    string traitGame="";

    internal static string? TraitRoot(string path){
        var dir=new DirectoryInfo(path);
        if(dir.Parent?.Name=="mods"&&dir.Parent.Parent?.Name=="scripts")dir=dir.Parent.Parent?.Parent??dir;
        else if(dir.Name=="mods"&&dir.Parent?.Name=="scripts")dir=dir.Parent.Parent??dir;
        return new[]{"s8.editors","s8.editors.aot",
            "s8.lua-effect"}.Any(id=>File.Exists(Path.Combine(dir.FullName,"scripts/mods",id,"mod.json")))
                ?dir.FullName:null;
    }

    void ShowTraitTools(string? root){
        traitGame=root??"";
        foreach(Control tool in traitTool.Parent!.Controls)
            if(tool.Text is "연의전 편집" or "이벤트 편집" or "병종 편집")
                tool.Visible=root==null||mod!="";
        traitTool.Visible=root!=null
            &&(File.Exists(Path.Combine(root,"scripts/mods/s8.editors/mod.json"))
                ||File.Exists(Path.Combine(root,"scripts/mods/s8.editors.aot/mod.json")));
        graphTool.Visible=root!=null&&File.Exists(Path.Combine(root,"scripts/mods/s8.lua-effect/main.lua"));
    }

    void OpenTraitTool(bool graph){
        try{
            if(graph)EditGraph(new ModText(Path.Combine(traitGame,"scripts/mods/s8.lua-effect/main.lua")));
            else EditTraits(new TraitBook(traitGame));
        }catch(Exception e){Error(e.Message);}
    }

    static ComboBox TraitPicker(IEnumerable<object> items){
        var box=new WindCombo{DropDownStyle=ComboBoxStyle.DropDownList,DropDownWidth=385,IntegralHeight=false,
            DropDownHeight=310};
        box.Items.AddRange(items.ToArray());
        box.SelectedIndex=0;

        return box;
    }

    sealed class ToolForm : WindWindow
    {
        protected override bool StartMaximized=>true;
        public bool CanvasMode;
        protected override Size LayoutSize=>CanvasMode?new(1250,810):new(1100,810);

        protected override bool FixedPalette=>CanvasMode;
    }

    ToolForm ToolWindow(string heading){
        var window=new ToolForm{
        CanvasMode=heading=="루아 효과 제작",
        Text="풍운 에디터   ·   "+heading,Font=Face(10),StartPosition=FormStartPosition.Manual,
        ClientSize=new Size(1100,810),MinimumSize=new Size(982,670),BackColor=Soft,ForeColor=Ink,
        AutoScaleDimensions=new SizeF(96,96),AutoScaleMode=AutoScaleMode.Dpi,Icon=Icon
        };

        var area=Screen.FromPoint(Cursor.Position).WorkingArea;
        CenterIn(window,area);
        window.Shown+=(_,_)=>CenterIn(window,area);

        return window;
    }

    void EditTraits(TraitBook book){
        using var win=ToolWindow("기재 편집");
        win.SuspendLayout();
        var left=new Panel{Dock=DockStyle.Left,Width=307,Padding=new Padding(12)};
        var search=new NodeSearchBox{AccessibleName="기재 번호 또는 이름 검색",BackColor=Soft,ForeColor=Ink};
        var list=new ListBox{Dock=DockStyle.Fill,IntegralHeight=false,BorderStyle=BorderStyle.None,ItemHeight=26};
        left.Controls.AddRange([list,search.Framed(DockStyle.Top)]);

        bool preset=book.PresetPath!=null;
        string presetFolder=Path.Combine(traitGame,"z_preset_traits");
        var page=new Panel{Dock=DockStyle.Fill,AutoScroll=true};
        left.BackColor=PanelColor;
        list.BackColor=PanelColor;
        list.ForeColor=Ink;
        win.Controls.AddRange([page,left]);

        var layout=new TableLayoutPanel{ColumnCount=3,RowCount=17,Padding=new Padding(18,8,18,6)};
        layout.SuspendLayout();
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,70));
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,15));
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,15));
        foreach(int weight in new[]{7,6,13,5,6,4,6,4,6,4,6,4,6,4,6,4,9})
            layout.RowStyles.Add(new RowStyle(SizeType.Percent,weight));
        page.Controls.Add(layout);

        void Arrange(){
            int minimumHeight=(int)(725*win.LayoutRatio);
            layout.Size=new Size(Math.Max((int)(590*win.LayoutRatio),page.ClientSize.Width),
                Math.Max(minimumHeight,page.ClientSize.Height));
        }

        void Put(Control c,int column,int row,int span=1){
            c.Dock=DockStyle.Fill;
            layout.Controls.Add(c,column,row);
            if(span>1)layout.SetColumnSpan(c,span);
        }

        var title=LabelOf("",15,true);
        Put(title,0,0);
        var voiceIds=new List<int>{-1};
        voiceIds.AddRange(TraitVoices.Options.Select(v=>(int)v.Id));

        var voice=TraitPicker(
            new[]{"발동 음성 · 원래 음성"}.Concat(TraitVoices.Options.Select(v=>"발동 음성 · "+v.Label)));
        voice.Name="traitVoice";
        voice.AccessibleName="발동 음성";
        Put(voice,1,0,2);

        if(preset){
            voice.Enabled=false;
            voice.Items[0]="발동 음성 · 프리셋 제외";
        }

        var name=new TextBox{PlaceholderText="기재 이름",Name="traitName"};
        var grade=TraitPicker(new[]{"금색","녹색","적색"});
        var desc=new TextBox{Multiline=true,PlaceholderText="기재 설명",ScrollBars=ScrollBars.Vertical};
        Put(name,0,1);
        Put(grade,1,1,2);
        Put(desc,0,2,3);
        Put(LabelOf("효과",10,true),0,3);
        Put(LabelOf("값",10,true),1,3);
        Put(LabelOf("매개변수",10,true),2,3);
        page.Resize+=(_,_)=>Arrange();
        win.ScaleChanged+=Arrange;

        var fields=new List<(ComboBox Box,NumericUpDown Value,TextBox Param,Action Explain)>();
        using var tips=new ToolTip{AutoPopDelay=12000};
        bool loadingRow=false,dirty=false;
        int current=0;
        void Changed(object? sender,EventArgs e){if(!loadingRow)dirty=true;}
        name.TextChanged+=Changed;
        grade.SelectedIndexChanged+=Changed;
        desc.TextChanged+=Changed;

        for(int i=0;i<6;i++){
            int row=4+i*2;
            var choice=TraitPicker(book.Choices);
            choice.Name="effect"+i;
            choice.DropDownWidth=600;
            choice.AutoCompleteSource=AutoCompleteSource.ListItems;
            choice.AutoCompleteMode=AutoCompleteMode.SuggestAppend;

            var value=new NumericUpDown{Minimum=book.Shared?0:int.MinValue,Maximum=book.Shared?65535:int.MaxValue};
            var param=new TextBox{PlaceholderText="기본"};
            var explanation=LabelOf("",9);
            explanation.Name="effectDescription"+i;
            explanation.TextAlign=ContentAlignment.TopLeft;
            explanation.Margin=new Padding(5,0,3,0);
            Put(choice,0,row);
            Put(value,1,row);
            Put(param,2,row);
            Put(explanation,0,row+1,3);

            void Explain(){
                var effect=choice.SelectedItem as TraitChoice;
                explanation.Text=effect?.Describe((int)value.Value,param.Text)??"";
                tips.SetToolTip(choice,explanation.Text);
                tips.SetToolTip(explanation,explanation.Text);
            }

            fields.Add((choice,value,param,Explain));
            choice.SelectedIndexChanged+=(_,_)=>{
                if(loadingRow)return;

                dirty=true;
                param.Clear();
                if(choice.SelectedItem is TraitChoice {Script:string key}){
                    param.Text=key switch{
                        "s8.lua-effect.natural-recovery" or "s8.lua-effect.nearby-allied-attack" or
                        "s8.lua-effect.nearby-allied-defense" or "s8.lua-effect.nearby-enemy-attack" or
                        "s8.lua-effect.nearby-enemy-defense"=>"70","s8.lua-effect.last-stand-defense"=>"50",
                        "s8.lua-effect.high-morale-attack"=>"90","s8.lua-effect.prey-on-weak"=>"85",_=>""};
                }

                Explain();
            };

            void AmountChanged(object? sender,EventArgs e){
                if(loadingRow)return;
                dirty=true;
                Explain();
            }

            value.ValueChanged+=AmountChanged;
            param.TextChanged+=AmountChanged;
        }

        var hint=LabelOf(book.Shared?"첫 칸에 효과를 넣으세요. 저장한 뒤 통합치트에서 목록을 다시 불러오세요."
            :"루아 효과를 사용하려면 게임에서 기재 편집기와 루아 효과 모드를 켜세요.",9);
        Put(hint,0,16,2);
        int Voice()=>voiceIds[voice.SelectedIndex];
        string SourceHint()=>
            preset?$"프리셋만 저장 · {Path.GetFileName(book.PresetPath)}":current>=1001
            ?"확장 기재의 발동 음성은 별도 저장만 됩니다. 게임 내 재생은 지원하지 않습니다."
            :$"{book.Source}   /   {book.FileFor(current)}";

        voice.SelectedIndexChanged+=(_,_)=>{
            if(!loadingRow)
                hint.Text=current>=1001?SourceHint():book.Shared?"발동 음성은 기재 모드 폴더에 따로 저장합니다."
                :SourceHint();
        };

        bool Modified()=>dirty||current!=0&&Voice()!=book.VoiceOf(current);
        bool DiscardRow()=>!Modified()||Confirm("저장하지 않은 기재 변경을 버릴까요?");
        List<int> shown=[];
        Dictionary<int,string> details=[];

        void Populate(){
            loadingRow=true;
            list.BeginUpdate();
            list.Items.Clear();
            shown.Clear();

            string query=search.Text.Trim();
            foreach(int id in book.Ids){
                string text=book.NameOf(id);
                if(string.IsNullOrWhiteSpace(text))
                    text=id<=70?"기본 기재":book.Slots(id).Any(s=>s.Effect.Type!=0||s.Effect.Script!=null)
                    ?"창작 기재":"빈 칸";
                string label=$"{id,4}    {text}    ·    {book.Source}";
                if(!label.Contains(query,StringComparison.OrdinalIgnoreCase)){
                    if(!details.TryGetValue(id,out var detail)){
                        var slots=book.Slots(id);
                        detail=book.DescriptionOf(id)+"\n"+string.Join("\n",slots.Select(s=>
                            s.Effect.Label+"\n"+s.Effect.Describe(s.Value,s.Parameter?.ToString()??"")));
                        details.Add(id,detail);
                    }

                    if(!detail.Contains(query,StringComparison.OrdinalIgnoreCase))continue;
                }

                list.Items.Add(label);
                shown.Add(id);
            }

            list.SelectedIndex=shown.IndexOf(current);
            list.EndUpdate();
            loadingRow=false;
        }

        list.SelectedIndexChanged+=(_,_)=>{
            if(loadingRow||list.SelectedIndex<0)return;

            if(!DiscardRow()){
                loadingRow=true;
                list.SelectedIndex=shown.IndexOf(current);
                loadingRow=false;

                return;
            }

            page.Enabled=true;
            loadingRow=true;
            layout.SuspendLayout();
            current=shown[list.SelectedIndex];
            hint.Text=SourceHint();
            if(!preset)voice.Items[0]=
                current<=70||current is 201 or 202?"발동 음성 · 원래 음성":"발동 음성 · 미지정 (무음)";

            int selectedVoice=book.VoiceOf(current);
            if(!voiceIds.Contains(selectedVoice)){
                voiceIds.Add(selectedVoice);
                voice.Items.Add("발동 음성 · "+selectedVoice);
            }

            voice.SelectedIndex=voiceIds.IndexOf(selectedVoice);
            title.Text=preset?$"기재 {current}    /    {Path.GetFileName(book.PresetPath)}"
                :$"{book.Source}    /    {(current>=1001?"확장 기재":"기재")}  {current}";
            var meta=book.Meta(current);
            name.Text=book.NameOf(current);
            desc.Text=book.DescriptionOf(current);

            int g=meta?["grade"]?.GetValue<int>()??2;
            grade.SelectedIndex=g is >=1 and <=3?g-1:1;
            var slots=book.Slots(current);

            for(int i=0;i<6;i++){
                var f=fields[i];
                var slot=slots[i];
                if(!f.Box.Items.Contains(slot.Effect))f.Box.Items.Add(slot.Effect);
                f.Box.SelectedItem=slot.Effect;
                f.Value.Value=slot.Value;
                f.Param.Text=slot.Parameter?.ToString()??"";
                f.Explain();
            }

            layout.ResumeLayout(true);
            dirty=false;
            loadingRow=false;
        };

        void Filter(){
            Populate();
            if(list.SelectedIndex<0&&!Modified()&&shown.Count>0)list.SelectedIndex=0;
            page.Enabled=shown.Count!=0&&list.SelectedIndex>=0;
        }

        search.TextChanged+=(_,_)=>Filter();
        win.FormClosing+=(_,e)=>e.Cancel=!DiscardRow();

        void SaveRow(string? copyTo){
            try{
                if(book.Shared&&!dirty&&copyTo==null){
                    if(Voice()==book.VoiceOf(current)){
                        hint.Text=SourceHint();
                        return;
                    }

                    book.SaveVoice(current,Voice());
                    hint.Text=current>=1001?"저장 완료 · "+SourceHint()
                        :"발동 음성 저장 완료 · 통합치트 기재 파일은 그대로 유지했습니다.";
                    return;
                }

                if(copyTo!=null&&!dirty)book.SavePresetCopy(copyTo);
                else book.SaveEdited(current,name.Text,desc.Text,grade.SelectedIndex+1,fields.Select(f=>
                    new TraitSlot((TraitChoice)f.Box.SelectedItem!,(int)f.Value.Value,
                        f.Param.Text==""?null:book.Shared?ushort.Parse(f.Param.Text):int.Parse(f.Param.Text)))
                        .ToArray(),Voice(),copyTo);
                if(copyTo!=null)title.Text=$"기재 {current}    /    {Path.GetFileName(book.PresetPath)}";
                details.Remove(current);
                dirty=false;
                Populate();
                hint.Text=$"{current}번 저장 완료. "
                    +(preset||current>=1001?SourceHint():book.Shared?"통합치트에서 목록을 다시 불러오세요."
                        :"게임에서 기재를 다시 불러오세요.");
            }catch(Exception e){Error(e.Message);}
        }

        Put(ActionButton(preset?"프리셋 저장":"기재 저장",130,()=>SaveRow(null),true),2,16);
        var presetButton=ActionButton(preset?"다른 이름으로 저장":"프리셋 열기",265,()=>{
            if(preset){
                using var save=
                    new SaveFileDialog{Title="새 프리셋으로 저장 후 계속 편집",
                        InitialDirectory=Path.GetDirectoryName(book.PresetPath),
                    Filter="기재 프리셋 (*.json)|*.json",DefaultExt="json",OverwritePrompt=false};

                if(save.ShowDialog(win)==DialogResult.OK)SaveRow(save.FileName);
                return;
            }

            using var open=
                new OpenFileDialog{Title="기재 프리셋 열기",
                    InitialDirectory=Directory.Exists(presetFolder)?presetFolder:traitGame,
                Filter="기재 프리셋 (*.json)|*.json"};

            if(open.ShowDialog(win)!=DialogResult.OK)return;

            try{EditTraits(new TraitBook(traitGame,open.FileName));}
            catch(Exception e){Error(e.Message);}
        });
        presetButton.Dock=DockStyle.Top;
        left.Controls.Add(presetButton);
        if(preset)win.Text="풍운 에디터   ·   기재 프리셋 편집";
        Populate();
        list.SelectedIndex=0;
        layout.ResumeLayout(false);
        win.ResumeLayout(true);
        Arrange();
        win.ShowDialog(this);
    }
}
