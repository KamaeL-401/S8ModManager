using System.Drawing.Drawing2D;

namespace Wind;

sealed partial class GraphCanvas:Control
{
    public FlowGraph Graph=FlowGraph.From(null);
    public int Selected;

    public readonly Dictionary<UnitKind,IReadOnlyDictionary<int,string>> Options=new(){
        [UnitKind.Event]=FlowGraph.Events.Select((title,i)=>(title,i)).ToDictionary(p=>p.i,p=>p.title),
        [UnitKind.IsTerrain]=Workspace.TerrainNames.Select((title,i)=>(title,i)).ToDictionary(p=>p.i+1,p=>p.title),
        [UnitKind.IsWeather]=new Dictionary<int,string>{[0]="맑음",[1]="흐림",[2]="비",[3]="호우",[4]="눈"},
        [UnitKind.FacilityValue]=facilities,[UnitKind.SiteValue]=inspectionSites,
        [UnitKind.PositionValue]=officerPositions,
        [UnitKind.Toggle]=new Dictionary<int,string>{[1]="참",[0]="거짓"}
    };

    readonly Dictionary<int,string> troops=Editor.SoldierWindow.Types.Concat(new[]{"주가","몽충","누선","투함"})
            .Select((title,i)=>(title,i)).ToDictionary(p=>p.i+1,p=>p.title);
    readonly SortedDictionary<int,string> cities=new(S8.Titles.TravelCities.All
        .Where(p=>p.Key<=51).ToDictionary(p=>p.Key,p=>p.Key==44?"말릉·건업":p.Value.Name));

    static readonly Dictionary<int,string> facilities=new(){
        [2]="궁성",[3]="농촌",[4]="시장",[5]="둔영",[6]="공방",[7]="성문",
        [8]="주점",[9]="자택·여관",[10]="사당"
    };

    // 견문 명령 번호는 시설 민심의 시설 번호와 다르다.
    static readonly Dictionary<int,string> inspectionSites=new(){
        [2]="농촌",[12]="시장",[22]="성문",[32]="둔영",[42]="공방"
    };

    static readonly Dictionary<int,string> officerPositions=new(){[1]="대장",[2]="부장1",[3]="부장2"};
    public OfficerFaces Officers=new("");
    public readonly OfficerPicker OfficerMenu=new();

    public static bool PicksOfficer(UnitKind kind,int pin)=>pin==0&&
        kind is UnitKind.OfficerValue or UnitKind.LookupOfficer or UnitKind.InspectionCost;
    public void PickOfficer(int id,Point at)=>
        OfficerMenu.Open(this,at,Font,layoutRatio,Officers,Graph.Get(id).A,officer=>{
        Focus();
        Selected=id;
        Replace(Graph.Get(id).WithValue(0,officer));
    });

    public IReadOnlyDictionary<int,string>? InputOptions(UnitKind kind,int pin)=>kind switch{
        _ when PicksOfficer(kind,pin)=>Officers.Names.Count>0?Officers.Names:null,
        UnitKind.InspectionCost when pin==1=>inspectionSites,
        UnitKind.DistrictSentiment=>pin==0?cities:facilities,
        UnitKind.LookupCity when pin==0=>cities,
        UnitKind.OtherOfficer when pin==0=>officerPositions,
        _=>null
    };

    public void LoadTroops(string game){
        Officers.Dispose();
        Officers=new(game);
        if(File.Exists(Path.Combine(game,"hid.dll"))){
            troops[17]="근위병";
            troops[18]="친위대";
            troops[19]="금위궁";
            troops[20]="호표기";
        }

        string mods=Path.Combine(game,"scripts/mods");
        foreach(var folder in Directory.EnumerateDirectories(mods,"s8.pungun*").OrderByDescending(p=>p.Length)){
            string map=Path.Combine(folder,"map","cities-map.json");
            if(File.Exists(map)&&
                System.Text.Json.Nodes.JsonNode.Parse(
                    File.ReadAllText(map))?["cities"] is System.Text.Json.Nodes.JsonObject entries){
                foreach(var (key,city) in entries)
                    if(int.TryParse(key,out int number)&&number>0&&
                        city?["name"]?.GetValue<string>() is {Length:>0} name)
                        cities[number]=name;
            }

            string file=Path.Combine(folder,"assets/data/technique-balance.json");
            if(!File.Exists(file))continue;

            var data=System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(file));
            if(data?["soldierTypes"] is not System.Text.Json.Nodes.JsonArray rows)continue;

            foreach(var row in rows){
                int id=row!["id"]!.GetValue<int>();
                if(id is >=21 and <=29)troops[id]=row["name"]!.GetValue<string>();
            }
        }
    }

    public Action<bool> Updated=delegate{};
    public Action<string> Notice=delegate{};
    public NodeMenu NodePicker=null!;

    public void OpenPicker(Point at)=>NodePicker.OpenAt(World(at),at);
    public Action<int> Edit=delegate{};
    readonly Stack<FlowGraph> undo=[],redo=[];

    static int NodeWidth(UnitKind kind)=>kind switch{
        UnitKind.InspectionCost=>228,
        UnitKind.DistrictSentiment or UnitKind.LookupCity or UnitKind.LookupOfficer or UnitKind.OtherOfficer=>212,
        UnitKind.Return or UnitKind.ReturnBool or UnitKind.Event or UnitKind.Number or UnitKind.TextLiteral=>162,
        _=>FlowGraph.Library[kind].Inputs.Contains('n')?186:162
    };

    float scale=1,ox,oy;
    float layoutRatio=1;
    bool autoFit=true;
    Size previousSize;

    public void SetLayoutRatio(float ratio){
        float change=ratio/layoutRatio;
        layoutRatio=ratio;
        if(autoFit)Fit();
        else Zoom(change,new(Width/2,Height/2));
    }

    protected override void OnResize(EventArgs e){
        base.OnResize(e);
        if(Width<=0||Height<=0)return;

        if(autoFit)Fit();
        else{
            ox+=(Width-previousSize.Width)/2f;
            oy+=(Height-previousSize.Height)/2f;
        }

        previousSize=ClientSize;
    }

    Point last,mouse;
    bool panning,moving,saved;
    record struct Socket(int Id,bool Out,int Index);

    Socket? drag;
    static readonly Color Flow=Color.FromArgb(232,239,251),Number=Color.FromArgb(88,191,241),
        Bool=Color.FromArgb(196,141,246);
    static readonly Color StringColor=Color.FromArgb(255,143,187);

    static Color Tint(char c)=>c=='s'?StringColor:c=='f'?Flow:c=='n'?Number:Bool;
    int expanded;
    int[] Rows(FlowUnit n)=>Enumerable.Range(0,n.Choices!.Length)
        .Where(i=>n.Checked(i)||expanded==n.Id&&Graph.Available(n.Choices![i])).ToArray();
    static int QueryTop(FlowUnit n)=>n.Y+66+28*(n.Changes?1:n.Spec.Inputs.Length);
    int HeightOf(FlowUnit n)=>n.Kind is UnitKind.Return or UnitKind.ReturnBool?
        150-(HiddenReturn(n,1)?28:0)-(HiddenReturn(n,2)?28:0):n.Choices==null
        ?66+28*Math.Max(n.Spec.Inputs.Length,n.Spec.Outputs.Length):
        QueryTop(n)-n.Y+28*(1+Rows(n).Length);
    Point SocketAt(FlowUnit u,bool output,int i)=>!output&&i==2&&HiddenReturn(u,1)?
        new(u.X-10,u.Y+94):u.Changes&&!output&&i>0?
        new(u.X-10,QueryTop(u)+28*(1+Array.IndexOf(Rows(u),i-1))):output&&!u.Changes&&u.Choices!=null?
        new(u.X+NodeWidth(u.Kind)+10,QueryTop(u)+28*(1+Array.IndexOf(Rows(u),i)))
        :new(u.X+(output?NodeWidth(u.Kind)+10:-10),u.Y+66+i*28);
    Point World(Point screen)=>new((int)Math.Round((screen.X-ox)/scale),(int)Math.Round((screen.Y-oy)/scale));
    public Point Center=>World(new(Width/2,Height/2));

    public GraphCanvas(){
        Disposed+=(_,_)=>{
            optionsMenu.Dispose();
            OfficerMenu.Dispose();
            Officers.Dispose();
        };

        Options[UnitKind.CityValue]=cities;
        Options[UnitKind.IsTroop]=Options[UnitKind.TroopValue]=troops;
        Options[UnitKind.TerrainValue]=Options[UnitKind.IsTerrain];
        Options[UnitKind.WeatherValue]=Options[UnitKind.IsWeather];
        Dock=DockStyle.Fill;
        DoubleBuffered=true;
        ResizeRedraw=true;
        TabStop=true;
        BackColor=Color.FromArgb(27,27,29);
        SetStyle(ControlStyles.Selectable,true);
    }

    public void LoadGraph(FlowGraph graph){
        expanded=0;
        Graph=graph;
        undo.Clear();
        redo.Clear();
        Selected=graph.Units[0].Id;
        Fit();
        Updated(false);
    }

    public sealed record EditHistory(FlowGraph[] Undo,FlowGraph[] Redo);
    public EditHistory CaptureHistory()=>new(undo.Reverse().ToArray(),redo.Reverse().ToArray());

    public void RestoreHistory(EditHistory history){
        foreach(var state in history.Undo)undo.Push(state);
        foreach(var state in history.Redo)redo.Push(state);
    }

    public sealed record ViewState(float X,float Y,float Zoom,int Selection,int Expanded);
    public ViewState CaptureView()=>
        new((Width/2f-ox)/scale,(Height/2f-oy)/scale,scale/layoutRatio,Selected,expanded);

    public void RestoreView(ViewState view){
        autoFit=false;
        scale=Math.Clamp(view.Zoom*layoutRatio,.22f,3f*layoutRatio);
        ox=Width/2f-view.X*scale;
        oy=Height/2f-view.Y*scale;
        Selected=Graph.Units.Any(n=>n.Id==view.Selection)?view.Selection:0;
        expanded=Graph.Units.Any(n=>n.Id==view.Expanded&&n.Choices!=null)?view.Expanded:0;
        Invalidate();
        Updated(false);
    }

    public void Fit(){
        autoFit=true;
        int x=Graph.Units.Min(n=>n.X),y=Graph.Units.Min(n=>n.Y);
        int w=Graph.Units.Max(n=>n.X+NodeWidth(n.Kind))-x,h=Graph.Units.Max(n=>n.Y+HeightOf(n))-y;
        scale=Math.Clamp(Math.Min((Width-70f)/w,(Height-54f)/h),.25f,1.32f*layoutRatio);
        ox=(Width-w*scale)/2-x*scale;
        oy=(Height-h*scale)/2-y*scale;
        Invalidate();
    }

    public void Zoom(float ratio,Point pivot){
        autoFit=false;
        var p=World(pivot);
        scale=Math.Clamp(scale*ratio,.22f,3f*layoutRatio);
        ox=pivot.X-p.X*scale;
        oy=pivot.Y-p.Y*scale;
        Invalidate();
    }

    protected override void OnMouseWheel(MouseEventArgs e)=>Zoom(e.Delta>0?1.12f:1/1.12f,e.Location);

    void Remember(){
        undo.Push(Graph.Copy());
        redo.Clear();
    }

    public void History(bool forward){
        Focus();
        if(!(forward?redo:undo).TryPop(out var state))return;

        (forward?undo:redo).Push(Graph);
        expanded=0;
        Graph=state;
        Selected=0;
        drag=null;
        Updated(true);
        Invalidate();
    }

    public void Insert(UnitKind kind,Point at,bool exact=false){
        Focus();
        if(Graph.Units.Count>=128){
            Notice("한 효과에 최대 128개까지 추가할 수 있습니다.");
            return;
        }

        Remember();
        while(!exact&&
            Graph.Units.Any(n=>
                Math.Abs(n.X-at.X)<Math.Max(NodeWidth(n.Kind),NodeWidth(kind))&&Math.Abs(n.Y-at.Y)<122))at.Y+=132;
        int first=Options.TryGetValue(kind,out var choices)?choices.Keys.First():InputOptions(kind,0)?.Keys.First()??0;
        Selected=Graph.Add(kind,at.X,at.Y,first,
            kind==UnitKind.DistrictSentiment?3:InputOptions(kind,1)?.Keys.First()??0);

        var added=Graph.Get(Selected);
        expanded=added.Choices!=null?Selected:0;
        if(at.Y*scale+oy+HeightOf(added)*scale>Height||at.X*scale+ox+NodeWidth(kind)*scale>Width)Fit();
        Updated(true);
        Invalidate();
        Focus();
    }

    public void Replace(FlowUnit node){
        int i=Graph.Units.FindIndex(u=>u.Id==node.Id);
        if(i<0||node==Graph.Units[i])return;

        Remember();
        Graph.Units[i]=node;
        Invalidate();
        Updated(true);
    }

    public void DeleteSelected(){
        Focus();
        if(Selected==0||Graph.Get(Selected).Kind==UnitKind.Event)return;

        Remember();
        Graph.Units.RemoveAll(n=>n.Id==Selected);
        Graph.Wires.RemoveAll(w=>w.From==Selected||w.To==Selected);
        Selected=0;
        Updated(true);
        Invalidate();
    }

    bool HiddenReturn(FlowUnit n,int i)=>n.Kind is (UnitKind.Return or UnitKind.ReturnBool)&&
        (i==1&&Graph.LineOnly&&n.B==0||i==2&&!Graph.Speech)&&!Graph.Wires.Any(w=>w.To==n.Id&&w.Input==i);

    Socket? Hit(Point p){
        foreach(var n in Graph.Units.AsEnumerable().Reverse())
            foreach(bool output in new[]{false,true})
                for(int i=0;i<(output?n.Spec.Outputs:n.Spec.Inputs).Length;i++){
                    if(HiddenReturn(n,i)||!n.HasPin(output,i))continue;
                    var a=SocketAt(n,output,i);
                    if(Math.Abs(p.X-a.X)<=12&&Math.Abs(p.Y-a.Y)<=12)return new(n.Id,output,i);
                }

        return null;
    }

    protected override void OnMouseDown(MouseEventArgs e){
        Focus();
        last=mouse=e.Location;
        saved=false;
        var p=World(last);
        var pin=Hit(p);
        var node=Graph.Units.LastOrDefault(n=>new Rectangle(n.X,n.Y,NodeWidth(n.Kind),HeightOf(n)).Contains(p));

        if(e.Button==MouseButtons.Right){
            if(pin is {} a){
                Remember();
                Graph.Wires.RemoveAll(w=>a.Out?w.From==a.Id&&w.Output==a.Index:w.To==a.Id&&w.Input==a.Index);
                Invalidate();
                Updated(true);
            }else if(node==null){
                Capture=false;
                OpenPicker(e.Location);
            }

            return;
        }

        if(e.Button==MouseButtons.Middle){
            panning=true;
            return;
        }

        if(node!=null&&pin==null&&Inline(node,p))return;

        if(node?.Choices!=null&&pin==null&&p.Y>=QueryTop(node)-14){
            Selected=node.Id;
            int row=(p.Y-QueryTop(node)+14)/28-1;
            if(row<0){
                expanded=expanded==Selected?0:Selected;
                if((node.Y+HeightOf(node))*scale+oy>Height)Fit();
                Updated(false);
                Invalidate();

                return;
            }

            var rows=Rows(node);
            if(row>=rows.Length)return;

            int index=rows[row];
            if(Graph.Wires.Any(w=>node.Changes?w.To==node.Id&&w.Input==index+1:w.From==node.Id&&w.Output==index)){
                Updated(false);
                Notice(node.FieldName(index)+" 단자를 우클릭해 연결을 먼저 해제하세요.");
                return;
            }

            Replace(node with{Mask=node.Mask^(1<<index)});
            return;
        }

        if(pin!=null){
            drag=pin;
            Capture=true;
            return;
        }

        Selected=node?.Id??0;
        moving=node!=null;
        panning=!moving;
        Invalidate();
        Updated(false);
    }

    protected override void OnMouseDoubleClick(MouseEventArgs e){
        if(e.Button!=MouseButtons.Left||Controls.Count!=0)return;

        moving=panning=false;
        if(Selected!=0&&Graph.Get(Selected).Choices!=null)return;

        if(Selected==0)OpenPicker(e.Location);
        else Edit(Selected);
    }

    protected override void OnMouseMove(MouseEventArgs e){
        mouse=e.Location;
        if(e.Button==MouseButtons.None){
            Invalidate();
            moving=panning=false;
            Cursor=Hit(World(mouse))!=null?Cursors.Cross:Cursors.Default;

            return;
        }

        if(panning){
            autoFit=false;
            ox+=e.X-last.X;
            oy+=e.Y-last.Y;
        }

        if(moving&&Selected!=0){
            autoFit=false;
            if(!saved){
                Remember();
                saved=true;
            }

            int i=Graph.Units.FindIndex(n=>n.Id==Selected);
            var n=Graph.Units[i];
            var p=World(mouse);
            var q=World(last);
            Graph.Units[i]=n with{X=n.X+p.X-q.X,Y=n.Y+p.Y-q.Y};
        }

        last=mouse;
        Invalidate();
    }

    protected override void OnMouseUp(MouseEventArgs e){
        moving=panning=false;
        Capture=false;
        if(saved){
            saved=false;
            Updated(true);
        }

        if(drag is not {} start)return;

        drag=null;
        Invalidate();
        if(Hit(World(e.Location)) is not {} end||start.Out==end.Out){
            Notice("출력에서 입력으로 끌어 연결하세요.");
            return;
        }

        if(!start.Out)(start,end)=(end,start);
        var before=Graph.Copy();

        try{Graph.Connect(new(start.Id,start.Index,end.Id,end.Index));}
        catch(InvalidDataException ex){
            Notice(ex.Message);
            return;
        }

        undo.Push(before);
        redo.Clear();
        Selected=end.Id;
        Updated(true);
    }
}
