using S8.Scripting;

namespace S8.Soul;

internal sealed partial class FactionScreen
{
    private const int Endorse = 32, Neutral = 36, HeirLeft = PanelLeft+FullWidth-HalfWidth;
    private int lordName, backingLine, backing, competition, previousLord, neutralLabel;
    private bool canEndorse, confirmingHeir;

    private readonly (int Back,int Face,int Frame,int Active,int Lit,int Shadow,int Name,int Detail,
        int Support)[] heirs =
        new (int,int,int,int,int,int,int,int,int)[4];
    private ushort[] displayedHeirs = [];

    private void BuildSuccession()
    {
        Panel("navy",HeirLeft,RecentTop,HalfWidth,LowerBottom-RecentTop);
        Label("군주 후계 경쟁",HeirLeft,RecentTop,HalfWidth,Band,24,36);
        lordName=Label("",HeirLeft,621,HalfWidth/2,46,22);
        backingLine=Picture("divider",HeirLeft+HalfWidth/2-2,626,4,36);
        backing=Label("",HeirLeft+HalfWidth/2,621,HalfWidth/2,46,22);

        for (int i=0;i<heirs.Length;i++)
        {
            const int y=671, size=144;
            int x=HeirLeft+37+i*202;
            heirs[i]=(Picture("face",x+11,y+11,122,122),Picture("face",x+11,y+11,122,122),
                Picture("frame",x,y,size,size),View.Image(art["frame"],x,y,size,size,action:Endorse+i),
                View.Image(art["blueFrame"],x,y,size,size,action:Endorse+i),
                Picture("shadow",x+10,y+98,124,36),Label("",x+8,y+99,128,34,20,0),
                Label("",x-27,818,198,29,17),Label("",x-27,848,198,28,17,11));
        }

        competition=Label("",HeirLeft+10,710,HalfWidth-20,62,22);
        previousLord=Label("",HeirLeft+8,878,HalfWidth-196,50,18);
        Button(0x93,HeirLeft+HalfWidth-170,878,152,48,Neutral);
        neutralLabel=Label("중립 선언",HeirLeft+HalfWidth-170,878,152,48,20,0);
    }

    private void FocusHeirs(int action)
    {
        for (int i=0;i<heirs.Length;i++)
        {
            var h=heirs[i];
            bool visible=i<displayedHeirs.Length;
            View.SetVisible(h.Frame,visible && !canEndorse);
            View.SetVisible(h.Active,visible && canEndorse && action!=Endorse+i);
            View.SetVisible(h.Lit,visible && canEndorse && action==Endorse+i);
        }
    }

    private MarchBloc? CurrentBloc => Group.BoardVisible && Group.Leader != 0
        ? ledger().Blocs.FirstOrDefault(b => b.Force==force && b.Leader==Group.Leader) : null;

    private void RefreshSuccession()
    {
        var bloc=CurrentBloc;
        var camp=bloc?.Camp;
        canEndorse=camp != null && camp.Leader==hero && camp.Lord!=hero && camp.Candidates.Length>0;
        View.SetVisible(highlights[Neutral].Plain,canEndorse);
        View.SetVisible(highlights[Neutral].Lit,false);
        View.SetVisible(neutralLabel,canEndorse);

        string position = camp == null ? (Group.BoardVisible ? "다음 평정에서 확인" : "비공개") :
            camp.Support != 0 ? $"{name(camp.Support)} 지지" :
            camp.Leader == hero && !camp.Declared && camp.Lord!=hero ? "지지 미정" : "중립";
        View.SetText(lordName,camp==null ? "" : $"군주 {name(camp.Lord)}");
        View.SetVisible(backingLine,camp!=null);
        View.SetText(backing,camp==null ? "" : position);
        View.SetText(previousLord,"");

        var candidates=camp?.Candidates ?? [];
        displayedHeirs=candidates.Select(c=>c.Id).ToArray();
        View.SetText(competition,camp==null ? position : candidates.Length==0 ? "후계 후보 없음" : "");
        var book=ledger();

        for (int i=0;i<heirs.Length;i++)
        {
            var h=heirs[i];
            bool shown=i<candidates.Length;
            View.SetVisible(h.Back,shown);
            View.SetVisible(h.Shadow,shown);
            View.SetVisible(h.Name,shown);
            View.SetVisible(h.Detail,shown);
            View.SetVisible(h.Support,shown);
            Portrait(h.Face,displayedHeirs.ElementAtOrDefault(i),true);
            if (!shown) continue;

            var candidate=candidates[i];
            int votes=book.Blocs.Count(b=>b.Force==force && b.Camp is { } c &&
                c.Lord==camp!.Lord && c.Support==candidate.Id);
            View.SetText(h.Name,name(candidate.Id));
            View.SetText(h.Detail,$"{(candidate.Child ? "군주의 자녀" : "세력 무장")}  {candidate.MeritScore}점");
            View.SetText(h.Support,candidate.Disgraced ? "실각 · 지지 불가" :
                candidate.Courted ? $"회유 · {votes}개 파벌 지지" : $"{votes}개 파벌 지지");
        }

        FocusHeirs(-1);
        if (camp == null) return;

        var split = book.LordChanges?.LastOrDefault(c => c.Force == force && c.Cause == SuccessionCause.Split &&
            c.Former == camp.Lord && c.Date >= (bloc!.LastChange?.Date ?? 0));
        if (split != null)
            View.SetText(previousLord,$"후계 분열로 {name(split.Successor)} 독립");
        else if (bloc!.LastChange is { } last && book.Council-last.Date<6)
        {
            string effect = bloc.SuccessionEffect(book.Council) switch
                { 1 => "만족도 +1", -1 => "만족도 -1", -2=>"만족도 -2", _ => "" };
            View.SetText(previousLord,
                $"{last.Reason}  {name(last.Former)} → {name(last.Successor)}  {last.Position}  {effect}");
        }
        else if (camp.Candidates is [{ Expected: true } expected, ..])
            View.SetText(previousLord,$"{name(expected.Id)} 자동 선출 예정");
    }

    private void ChooseHeir(int index)
    {
        if (!canEndorse || CurrentBloc?.Camp is not { } camp || index>=displayedHeirs.Length) return;

        ushort id=index<0 ? (ushort)0 : displayedHeirs[index];
        if (id!=0)
        {
            var candidate=camp.Candidates.First(c=>c.Id==id);
            if (candidate.Disgraced)
            {
                notify("실각한 후보는 여섯 달 동안 지지를 받을 수 없습니다.");
                return;
            }

            if (ledger().HeirOption(CurrentBloc!,candidate) is { } action)
            {
                bool court=action==HeirAction.Court;
                string title=court ? "후보 회유" : "경쟁자 실각";
                string effect=court ? "여섯 달간 다른 일파의 지지를 얻기 쉬워지고 후보 안건에 지지가 늘어납니다." :
                    "여섯 달간 파벌 지지를 차단합니다. 상대 지지파와의 연대가 깨집니다.";
                Show($"{name(id)}    후계 경쟁",[new UiRow(0,"지지 선언","이 후보를 차기 군주로 지지합니다."),
                    new UiRow(1,title,effect)],i=>
                {
                    if (i==0)
                    {
                        ConfirmPledge(camp,id);
                        return;
                    }

                    confirmingHeir=confirm($"「{name(id)}」 {title} 시도를 진행하시겠습니까?\n{effect}",yes=>
                    {
                        confirmingHeir=false;
                        if (!yes || CurrentBloc?.Camp!=camp) return;

                        string result=influenceHeir(camp.Lord,id,action);
                        groups=rebuild();
                        Refresh();
                        notify(result);
                    });
                },"회유와 실각 시도는 합쳐서 석 달에 한 번 가능합니다. 원작의 자동 선출 순서는 유지됩니다.");

                return;
            }
        }

        ConfirmPledge(camp,id);
    }

    private void ConfirmPledge(SuccessionCamp camp,ushort id)
    {
        string question=id==0 ? "후계 경쟁에서 중립을 선언하시겠습니까?" :
            $"「{name(id)}」 후보를 차기 군주로 지지하시겠습니까?";
        confirmingHeir=confirm(question,yes =>
        {
            confirmingHeir=false;
            if (yes && CurrentBloc?.Camp==camp) pledge(id);
            RefreshSuccession();
        });
    }
}
