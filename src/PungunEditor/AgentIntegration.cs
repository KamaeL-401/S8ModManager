using Wind.Stories;

namespace Wind;

sealed partial class Editor
{
#if EDITOR_TESTS
    string? agentCapture;
#endif
    void AgentSettings(){
        var exe=Path.Combine(AppContext.BaseDirectory,"PungunAgent.exe");
#if !EDITOR_TESTS
        if(!File.Exists(exe)){
            Error("에디터와 같은 폴더에 PungunAgent.exe를 두세요.");
            return;
        }
#endif
        bool effectsOnly=string.IsNullOrEmpty(mod);
        if(effectsOnly&&!File.Exists(Path.Combine(traitGame,"scripts/mods/s8.lua-effect/main.lua"))){
            Error("풍운 또는 루아 기재 효과 모드가 있는 폴더를 선택하세요.");
            return;
        }

        using var dialog=
            new WindWindow{Text="에이전트 연결",Icon=Brand,Font=Font,StartPosition=FormStartPosition.CenterParent,
            Size=new Size(830,510),MinimumSize=new Size(650,425),Padding=new Padding(18),BackColor=Soft};

        var instructions=
            LabelOf("사용할 클라이언트에 아래 설정을 복사하세요. 실행 중인 에디터의 미저장 내용은 공유되지 않습니다.",
                10);
        instructions.Dock=DockStyle.Top;
        instructions.Height=54;
        var format=new WindCombo{Width=176,DropDownStyle=ComboBoxStyle.DropDownList};
        format.Items.AddRange(["Codex (TOML)","MCP (JSON)","CLI (PowerShell)"]);
        format.SelectedIndex=0;

        var saves=new CheckBox{Text="세이브 폴더 연결",Enabled=!effectsOnly,AutoSize=true,Margin=new Padding(16,6,6,6)};
        var edit=new CheckBox{Text="저장 허용",AutoSize=true,Margin=new Padding(16,6,6,6)};
        var choices=new FlowLayoutPanel{Dock=DockStyle.Top,Height=50};
        choices.Controls.AddRange([format,saves,edit]);

        var code=new TextBox{Multiline=true,ReadOnly=true,Dock=DockStyle.Fill,ScrollBars=ScrollBars.Vertical,
            WordWrap=true,Font=new Font("Consolas",11),BackColor=PanelColor,ForeColor=Ink};
        var notice=LabelOf("",10);
        notice.Dock=DockStyle.Bottom;
        notice.Height=65;

        var buttons=new FlowLayoutPanel{Dock=DockStyle.Bottom,Height=45};
        var copy=ActionButton("설정 복사",120,()=>{
            try{
                Clipboard.SetText(code.Text);
                notice.Text="클립보드에 복사했습니다.";
            }
            catch(Exception e){notice.Text=e.Message;}
        },true);
        buttons.Controls.AddRange([copy,ActionButton("다시 읽기",120,()=>{
            if(!Discard())return;
            dialog.Close();
            LoadFiles(mod,save,fix,current?.Group??"",current?.Title??"");
        }),ActionButton("닫기",90,dialog.Close)]);

        void RefreshConfig(){
            List<string> args=["--mod",effectsOnly?traitGame:mod];
            if(saves.Checked)args.AddRange(["--saves",save.Length==0?SaveFolder():Path.GetDirectoryName(save)!]);
            if(edit.Checked)args.Add("--allow-write");
            args.Add("mcp");

            var json=new JsonSerializerOptions{Encoder=
                System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping};
            string Quote(string value)=>"'"+value.Replace("'","''")+"'";

            code.Text=format.SelectedIndex switch{
                0=>$"[mcp_servers.pungun]\r\ncommand = {JsonSerializer.Serialize(exe,json)}\r\nargs = {JsonSerializer.Serialize(args,json)}",
                1=>JsonSerializer.Serialize(new{mcpServers=new{pungun=new{command=exe,args}}},
                    new JsonSerializerOptions(json){WriteIndented=true}).ReplaceLineEndings(),
                _=>"& "+Quote(exe)+" "+string.Join(" ",args.SkipLast(1).Select(Quote))+" status"
            };

            code.Select(0,0);
            code.ScrollToCaret();
            notice.Text=edit.Checked
                ?(effectsOnly?"기재 효과 저장 허용 · 저장 후 루아 효과 제작 창을 다시 여세요."
                    :"기재 효과·수치·장수 저장, 사용자 각본과 시나리오 편집·삭제 허용 · 게임을 종료하고 적용 후 편집 창을 다시 여세요.")
                                    :"읽기 전용 · 검색, 미리보기와 변경안 검증만 가능합니다.";
        }

        format.SelectedIndexChanged+=(_,_)=>RefreshConfig();
        saves.CheckedChanged+=(_,_)=>RefreshConfig();
        edit.CheckedChanged+=(_,_)=>RefreshConfig();
        dialog.Controls.AddRange([code,notice,buttons,choices,instructions]);
        RefreshConfig();
        dialog.ActiveControl=format;
#if EDITOR_TESTS
        if(agentCapture!=null)dialog.Shown+=(_,_)=>{
            Require(code.Text.StartsWith("[mcp_servers.pungun]")&&!code.Text.Contains("--allow-write")&&
                !code.Text.Contains("--saves"),"default read-only MCP");
            using var shot=new Bitmap(dialog.Width,dialog.Height);
            dialog.DrawToBitmap(shot,dialog.ClientRectangle);
            shot.Save(agentCapture,System.Drawing.Imaging.ImageFormat.Png);
            saves.Checked=edit.Checked=true;
            format.SelectedIndex=1;
            using var j=JsonDocument.Parse(code.Text);

            var parameters=j.RootElement.GetProperty("mcpServers").GetProperty("pungun").GetProperty("args");
            Require(parameters[1].GetString()==mod && parameters[2].GetString()=="--saves" &&
                parameters[4].GetString()=="--allow-write" && parameters[5].GetString()=="mcp","JSON MCP");
            format.SelectedIndex=2;
            Require(code.Text.EndsWith(" status") && code.Text.Contains("PungunAgent.exe"),"CLI command");
            dialog.BeginInvoke(dialog.Close);
        };
#endif
        dialog.ShowDialog(this);
    }

    // Render through the same WinForms control, without opening the editor or changing any chapter.
    internal static (byte[] Png,string Source) Render(Workspace data,UserBook book,int stage,int line,string mode,
        int season,bool night){
        Require(stage>=1 && stage<=book.Stages.Count,"단계 번호를 확인하세요.");
        var c=book.Stages[stage-1];
        var lines=c.Lines().ToArray();
        Require(line>=1 && line<=lines.Length,"대사 번호를 확인하세요.");
        Require(c.Branch || mode is "dialogue" or "resultA","선택지가 없는 사건입니다.");
        var (speaker,text)=lines[mode=="dialogue"?line-1:lines.Length-1];

        var assets=new SceneAssets(data.Root);
        var picture=assets.Background(UserBook.Places[c.Place],season,night,c.City);
        int left=c.Hero==0?952:c.Hero,right=c.Actor==0?440:c.Actor;
        var hero=c.Hero==0?"주인공":data.OfficerLabel(left);
        var guest=c.Actor==0?"문관":data.OfficerLabel(right);
        var cast=UserChapter.Visible(c.Cast,lines.Select(l=>l.Speaker));
        bool centered=UserChapter.Centered(c.Cast,speaker),speaking=UserChapter.IsHero(speaker);
        using var bg=assets.Load(picture.Key);
        Require(bg!=null,"배경을 불러올 수 없습니다.");
        using var a=assets.Load($"face{data.FaceId(left):D4}");
        using var b=assets.Load($"face{data.FaceId(right):D4}");

        using var view=new SceneView{Size=new Size(1280,720),Backdrop=bg,Hero=a,Guest=b,EventName=c.Title,
            Caption=StoryColors.Paint(text,150,hero,guest),Speaker=speaking?hero:guest,LeftSpeaking=speaking,
            Narrating=speaker=="내레이션",Centered=centered,Reverse=UserChapter.Reversed(c.Cast),
            ShowHero=centered?speaking:cast.Hero,ShowOther=centered?!speaking:cast.Other,Windows=assets.LoadWindows()};

        try{
            if(mode=="choice")view.Overlay=new OutcomeOverlay(c.Question,c.ChoiceA,c.ChoiceB,_=>{});
            if(mode is "resultA" or "resultB"){
                bool second=mode=="resultB";
                view.Overlay=new OutcomeOverlay(book.Title,c.Title,second?c.ResultB:c.ResultA,
                    second?c.EffectsB:c.EffectsA,second?c.FameB:c.FameA,hero,guest);
            }

            using var frame=new Bitmap(view.Width,view.Height);
            view.DrawToBitmap(frame,view.ClientRectangle);
            using var stream=new MemoryStream();
            frame.Save(stream,System.Drawing.Imaging.ImageFormat.Png);

            return (stream.ToArray(),picture.Description);
        }finally{foreach(var part in view.Windows.Values)part.Dispose();}
    }
}
