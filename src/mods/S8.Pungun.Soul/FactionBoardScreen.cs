using S8.Scripting;

namespace S8.Soul;

internal sealed partial class FactionScreen
{
    internal static readonly string[] Offices = ["책사","군사 담당","내정 담당","교섭 담당"];
    private const int SeatAction = 20, Dismiss = 24, Replace = 25, CancelSeat = 26;
    private readonly (int Face,int Frame,int Name,int Detail,int Vacant,int Active,int Lit)[] offices =
        new (int,int,int,int,int,int,int)[4];
    private readonly (int Band,int Title)[] officeTitles = new (int,int)[4];
    private readonly (int Plate,int Text)[] trustMarks = new (int,int)[4];
    private readonly (int Band,int Light,int Dark,int Rule,int Detail)[] duties = new (int,int,int,int,int)[4];

    private int boardTitle, selectedSeat = -1;

    internal static string TrustLabel(int score) => score switch { >0=>"만족", <0=>"불만", _=>"보통" };

    internal static string TrustDetail(MarchBloc? bloc,ushort id)
    {
        if (bloc is null) return "비공개";
        if (id==bloc.Leader) return "해당 없음";

        int score=bloc.Regard(id);
        return $"{TrustLabel(score)}  {score:+0;-0;0}";
    }

    private bool Editable => Group.Leader == hero;
    private bool CanRecruit => Editable && Group.Candidates.Length > 0;
    private const int BoardLeft = PanelLeft+PanelWidth+18;

    private static int SeatX(int i) => BoardLeft+6+i%2*308;
    private static int SeatY(int i) => Top+Band+23+i/2*177;

    private void BuildBoard()
    {
        Panel("navy",BoardLeft,Top,PanelWidth,VoteTop+VoteHeight-Top);
        boardTitle=Label("파벌 자문회",BoardLeft,Top,PanelWidth,Band,24,36);

        for (int i=0;i<offices.Length;i++)
        {
            int x=SeatX(i), y=SeatY(i);
            View.NativeImage(0x452,x-4,y-13,300,174);
            Picture("face",x+10,y+10,100,100);
            int picture=Picture("face",x+10,y+10,100,100);
            int vacant=Picture("vacant",x+10,y+10,100,100);
            int frame=Picture("frame",x,y,120,120);
            int active=View.Image(art["frame"],x,y,120,120,action:SeatAction+i);
            int lit=View.Image(art["redFrame"],x,y,120,120,action:SeatAction+i);
            trustMarks[i]=(Picture("보통",x+57,y-10,72,36),Label("",x+64,y-7,58,30,20,0));
            officeTitles[i]=(Picture($"office-{i}",x+127,y+6,162,31),
                Label(Offices[i],x+157,y+5,120,31,19));
            offices[i]=(picture,frame,Label("",x+132,y+46,152,36,21),
                Label("",x+130,y+83,156,36,15),vacant,active,lit);

            int row=y+123;
            duties[i]=(Picture("duty-waiting",x+4,row,72,36),
                Label("",x+8,row,64,36,18,0),Label("",x+8,row,64,36,18,1),
                Picture("divider",x+84,row+4,3,28),Label("",x+90,row,200,36,17));
        }
    }

    private void ShowOfficeDetails(int seat,bool visible)
    {
        View.SetVisible(officeTitles[seat].Band,visible);
        View.SetVisible(officeTitles[seat].Title,visible);
        View.SetVisible(offices[seat].Name,visible);
        View.SetVisible(offices[seat].Detail,visible);
        ShowDuty(seat,visible);
    }

    private readonly int[] officeSkills = new int[4];

    private void ShowDuty(int seat,bool visible)
    {
        var nodes=duties[seat];
        ushort id=Group.Advisors[seat];
        var bloc=CurrentBloc;
        bool show=visible && id!=0 && bloc!=null;
        View.SetVisible(nodes.Band,show);
        View.SetVisible(nodes.Rule,show);
        View.SetVisible(nodes.Detail,show);
        View.SetVisible(nodes.Light,false);
        View.SetVisible(nodes.Dark,false);
        if (!show) return;

        var strip=DutyStrip.For(bloc!,seat,id,officeSkills[seat],ledger().Council);
        var (text,band)=strip.Style;
        View.SetImage(nodes.Band,art[band]);
        int label=strip.State==DutyState.Ready ? nodes.Dark : nodes.Light;
        View.SetText(label,strip.State==DutyState.Ready && bloc!.Board?.Jobs?[seat]!=null ? "수행" : text);
        View.SetVisible(label,true);
        View.SetText(nodes.Detail,strip.Detail);
    }

    private void HideCommands()
    {
        if (selectedSeat>=0) ShowOfficeDetails(selectedSeat,true);
        selectedSeat=-1;
    }

    private void RefreshBoard()
    {
        var g=Group;
        var bloc=CurrentBloc;
        var unhappy=bloc?.Internal?.Opinions.Where(p=>p.Value.Trust<0)
            .OrderBy(p=>p.Value.Trust).Select(p=>name(p.Key)).ToArray() ?? [];
        View.SetText(boardTitle,unhappy.Length switch
        {
            0=>"파벌 자문회", 1=>$"파벌 자문회    {unhappy[0]} 불만",
            _=>$"파벌 자문회    {unhappy[0]} 외 {unhappy.Length-1}명 불만"
        });

        bool available=CanRecruit;
        for (int i=0;i<4;i++)
        {
            var slot=offices[i];
            ushort id=g.Advisors[i];
            Portrait(slot.Face,id,true);
            var mark=trustMarks[i];
            bool show=id!=0 && bloc!=null;
            View.SetVisible(mark.Plate,show);
            View.SetVisible(mark.Text,show);

            if (show)
            {
                string mood=TrustLabel(bloc!.Regard(id));
                View.SetImage(mark.Plate,art[mood]);
                View.SetText(mark.Text,mood);
            }

            View.SetVisible(slot.Vacant,id==0 && g.BoardVisible && g.Leader!=0);
            View.SetText(slot.Name,id!=0 ? name(id) : g.Leader==0 ? "추대 중" :
                !g.BoardVisible ? "비공개" : "공석");
            string line="";
            if (id!=0)
            {
                var score=stats(id);
                int loss=ledger().PersuasionLoss(force,g.Leader,id);
                officeSkills[i]=Math.Max(0,score.Score(i)-loss);
                line=loss>0 ? $"설득 {officeSkills[i]}  방관 -{loss}" : score.Detail(i);
            }
            else if (Editable) line=available ? "배정 가능" : "후보 없음";

            View.SetText(slot.Detail,line);
            ShowDuty(i,true);
        }

        FocusBoard(-1);
    }

    private void FocusBoard(int action)
    {
        bool available=CanRecruit;
        for (int i=0;i<4;i++)
        {
            var slot=offices[i];
            bool enabled=Editable && (Group.Advisors[i]!=0 || available);
            bool lit=selectedSeat>=0 ? selectedSeat==i : action==SeatAction+i;
            View.SetVisible(slot.Frame,!enabled);
            View.SetVisible(slot.Active,enabled && !lit);
            View.SetVisible(slot.Lit,enabled && lit);
        }
    }

    private bool BoardClick(int action)
    {
        if (selectedSeat>=0)
        {
            int index=selectedSeat;
            HideCommands();
            FocusBoard(-1);
            if (action==Dismiss) Change(index,0);
            else if (action==Replace && CanRecruit) Pick(index);
            else if (action==SetDuty) Orders(index);

            return true;
        }

        if (action is < SeatAction or >= Dismiss) return false;
        if (!Editable) return true;

        int seat=action-SeatAction;
        if (Group.Advisors[seat]==0)
        {
            if (CanRecruit) Pick(seat);
            return true;
        }

        if (View.ShowSocialCommands(SeatX(seat)+130,SeatY(seat),CanRecruit,Dismiss,Replace,CancelSeat,SetDuty))
        {
            selectedSeat=seat;
            ShowOfficeDetails(seat,false);
            FocusBoard(-1);
        }

        return true;
    }

    // 원작 장수 일람(교류 무장 선택과 같은 창: 얼굴·탭·친밀·관계)으로 고른다.
    private void Pick(int index)
    {
        List = new UiScene();
        var dialog = List.Create("FactionAdvisorPick");

        dialog.Closing = (_,id) =>
        {
            List?.Dispose();
            List = null;
            if (id > 0) Change(index,(ushort)id);
        };

        string office = Offices[index];
        int last = office[^1]-0xAC00;
        string particle = last < 0 || last%28 is 0 or 8 ? "로" : "으로"; // 받침 없음·ㄹ 받침은 「로」

        try
        {
            dialog.ShowOfficers(Group.Candidates,hero,$"{office}{particle} 임명할 무장을 선택해주십시오",
                abilityTabOnly:true);
        }
        catch (InvalidOperationException)
        {
            List?.Dispose();
            List = null;
        }
    }

    private void Change(int index,ushort id)
    {
        if (!assign(index,id)) return;
        groups=rebuild();
        Refresh();
    }
}
