namespace Wind;

sealed partial class Editor
{
    // 시나리오 창의 첫 화면. 지도에서 고른 도시와 그 도시에 있는 장수를 함께 고친다.
    internal sealed partial class ScenarioWindow
    {
        readonly ScenarioMapArt? art;
        readonly ScenarioMap? map;

        readonly ListBox residents=
            new(){Dock=DockStyle.Fill,IntegralHeight=false,DrawMode=DrawMode.OwnerDrawFixed,
                SelectionMode=SelectionMode.MultiExtended,AccessibleName="이 도시의 장수"};

        readonly Panel stationed=new(){Dock=DockStyle.Fill};
        readonly ContextMenuStrip statusMenu=new();
        readonly Label guide=SoldierWindow.Note("");
        bool showMap;
        int city=1;
        Point grabbed;

        int[] Residents=>[..residents.SelectedItems.Cast<int>()];

        void BuildResidents()
        {
            Button bring=null!,status=null!;
            bring=ActionButton("장수 데려오기",0,()=>PickOfficer(bring,0,id=>MoveOfficers([id],city,true)),true);
            status=ActionButton("신분",0,()=>statusMenu.Show(status,new Point(0,status.Height)));
            foreach(int value in new[]{1,2,3,4,5,6,7,10,11})
                statusMenu.Items.Add(source.Statuses[value],null,(_,_)=>EditResidents(id=>{
                    if(value>=10)book!.SetForce(id,0);
                    book!.Set(ScenarioTable.Officer,id,ScenarioBook.Status,value);
                }));

            var details=ActionButton("자세히",0,ShowResident);
            var bar=Line(bring,status,details);
            bar.Dock=DockStyle.Bottom;
            bar.Height=42;
            stationed.Controls.AddRange([residents,bar]);
            residents.DrawItem+=DrawResident;
            residents.DoubleClick+=(_,_)=>ShowResident();
            residents.MouseDown+=(_,e)=>grabbed=e.Location;

            residents.MouseMove+=(_,e)=>{
                if(e.Button!=MouseButtons.Left || residents.SelectedItems.Count==0
                    || Math.Abs(e.X-grabbed.X)+Math.Abs(e.Y-grabbed.Y)<SystemInformation.DragSize.Width*2)return;
                residents.DoDragDrop(Residents,DragDropEffects.Move);
            };
        }

        void DrawResident(object? sender,DrawItemEventArgs e)
        {
            if(e.Index<0 || book==null)return;

            int id=(int)residents.Items[e.Index]!;
            using(var fill=
                new SolidBrush(e.State.HasFlag(DrawItemState.Selected)?Selected:book.Changed(ScenarioTable.Officer,id)
                    ?Warm:e.Index%2==0?PanelColor:Shade(0x252527,0xEFF4F8)))e.Graphics.FillRectangle(fill,e.Bounds);
            int side=e.Bounds.Height-4;
            if(faces.Portrait(id) is {} face)e.Graphics.DrawImage(face,e.Bounds.X+4,e.Bounds.Y+2,side,side);

            int left=e.Bounds.X+side+14,width=e.Bounds.Width-side-18;
            const TextFormatFlags flags=
                TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPrefix|TextFormatFlags.EndEllipsis;
            int force=book.Get(ScenarioTable.Officer,id,ScenarioBook.Force);
            string state=source.Statuses[book.Get(ScenarioTable.Officer,id,ScenarioBook.Status)]+(force==0?""
                :force==book.Get(ScenarioTable.City,city,ScenarioBook.Owner)
                ?$"   충성 {book.Get(ScenarioTable.Officer,id,Loyalty)}":"   "+book.ForceName(force));
            TextRenderer.DrawText(e.Graphics,source.PersonName(id),e.Font,
                new Rectangle(left,e.Bounds.Y,width*2/5,e.Bounds.Height),Ink,flags);
            TextRenderer.DrawText(e.Graphics,state,e.Font,
                new Rectangle(left+width*2/5,e.Bounds.Y,width*3/5,e.Bounds.Height),Gray,flags);
        }

        static ScenarioField Loyalty=>ScenarioBook.Fields[ScenarioTable.Officer][3];

        void OpenMap()
        {
            table=ScenarioTable.City;
            showInfo=false;
            showMap=true;
            Present();
        }

        void ShowResident()
        {
            int[] picked=Residents;
            if(picked.Length==0)return;

            search.Text="";
            Open(ScenarioTable.Officer);
            Fill(picked);
        }

        void BindMap()
        {
            var towns=source.Towns;
            int[] owners=[0,..towns.Select(t=>book!.Get(ScenarioTable.City,t.Id,ScenarioBook.Owner))],
                count=new int[towns.Length+1];

            // 죽었거나 아직 나오지 않은 장수도 도시 번호를 갖고 있어 빼고 센다.
            foreach(int id in book!.Ids(ScenarioTable.Officer))
                if(book.Get(ScenarioTable.Officer,id,ScenarioBook.Status) is >=1
                    and <=7 && book.Get(ScenarioTable.Officer,id,ScenarioBook.Place) is >0
                    and int place && place<count.Length)count[place]++;
            ScenarioMap.Owner[] legend=[new(0,"빈 땅",Color.LightGray,owners.Skip(1).Count(o=>o==0)),
                ..book.Ids(ScenarioTable.Force)
                .Select(f=>new ScenarioMap.Owner(f,book.ForceName(f),ScenarioMapArt.ColorOf(source.Forces[f].Color),
                    owners.Count(o=>o==f))).OrderByDescending(o=>o.Cities)];
            map!.Bind(["",..towns.Select(t=>t.Name)],owners,count,legend,city);

            // 풍운이 더한 도시에만 쓰는 단추를 숨겨 장수 목록을 넓힌다.
            var town=forms[ScenarioTable.City];
            var reset=inputs[(ScenarioTable.City,Reset)];
            reset.Visible=city>ScenarioSource.NativeCities;
            town.Height=town.Controls.Cast<Control>()
                .Sum(c=>c.Height)-(city>ScenarioSource.NativeCities?0:reset.Height);
            int[] kept=Residents;
            residents.ItemHeight=Math.Min(255,residents.Font.Height*2+4);
            residents.BeginUpdate();
            residents.Items.Clear();
            foreach(int id in book.Ids(ScenarioTable.Officer)
                .Where(id=>book.Get(ScenarioTable.Officer,id,ScenarioBook.Place)==city
                    && book.Get(ScenarioTable.Officer,id,ScenarioBook.Status) is >=1 and <=11)
                .OrderBy(id=>book.Get(ScenarioTable.Officer,id,ScenarioBook.Status)))residents.Items.Add(id);
            foreach(int id in kept)if(residents.Items.IndexOf(id) is >=0 and int row)residents.SetSelected(row,true);
            residents.EndUpdate();
        }

        void PickCity(int id)
        {
            city=id;
            residents.ClearSelected();
            RefreshView();
        }

        void PaintCity(int id)
        {
            city=id;
            Try(()=>book!.Edit(()=>book.SetOwner(id,map!.Brush,withOfficers.Checked)));
            RefreshView();
        }

        void EditResidents(Action<int> action)
        {
            int[] picked=Residents;
            if(picked.Length==0)return;

            Try(()=>book!.Edit(()=>{foreach(int id in picked)action(id);}));
            RefreshView();
        }

        void MoveOfficers(int[] people,int to,bool join)
        {
            if(Try(()=>book!.Edit(()=>{foreach(int id in people)book.Move(id,to,join);})))city=to;
            RefreshView();
        }

        // 지도에서는 장수나 도시 이름을 치면 그 도시로 간다.
        void Locate()
        {
            string text=search.Text.Trim();
            if(text.Length==0)return;

            int found=source.Towns.FirstOrDefault(t=>t.Name==text)?.Id??0;
            int person=found>0?0
                :book!.Ids(ScenarioTable.Officer)
                .FirstOrDefault(id=>source.PersonName(id)==text
                    && book.Get(ScenarioTable.Officer,id,ScenarioBook.Status) is >=1 and <=11);
            if(person>0)found=book!.Get(ScenarioTable.Officer,person,ScenarioBook.Place);
            if(found==0 || found>source.Towns.Length)return;

            PickCity(found);
            if(residents.Items.IndexOf(person) is >=0 and int row)
            {
                residents.SetSelected(row,true);
                residents.TopIndex=row;
            }
        }
    }
}
