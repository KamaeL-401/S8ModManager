using S8.Scripting;

namespace S8.Soul;

internal sealed partial class FactionScreen
{
    private const int Relations=42,Envoy=43;
    private int envoyLabel;
    private bool canTalk;
    private static readonly string[] Talks=
        ["연대 제안","연대 해소","관계 개선","출진 지지","징병 지지","기술 개발 지지","계략 지지","약속 파기",
            "흡수 제안","정보 유출","이간","자문위원 매수","연합 결성"];
    private static readonly string[] Outcomes=["교섭 전","공동 입장","의견 대립","연대 체결","연대 해소","교섭 결렬",
        "관계 개선","지지 약속","약속 이행","약속 파기","기한 만료","인재 포섭","공동 견제","밀고"];

    internal static string AccordText(Accord t)
    {
        string status=t.Allied ? "연대" : t.Trust switch { >0=>"우호",<0=>"적대",_=>"중립" };
        string detail=t.Promise is { } topic ? Talks[(int)topic]+" 약속" : Outcomes[(int)t.Result];
        return $"{status}  {t.Trust:+0;-0;0}    {detail}";
    }

    private void RefreshDiplomacy()
    {
        var book=ledger();
        canTalk=Group.Leader!=0 && Group.Leader!=hero && officers.Contains(Group.Leader) &&
            book.Blocs.Any(b=>b.Force==force && b.Leader==hero && b.Contest==null) &&
            book.Blocs.Any(b=>b.Force==force && b.Leader==Group.Leader && b.Contest==null);
        View.SetVisible(envoyLabel,canTalk);
        View.SetVisible(highlights[Envoy].Plain,canTalk);
        View.SetVisible(highlights[Envoy].Lit,false);
    }

    private void ShowRelations()
    {
        var book=ledger();
        var source=Group.BoardVisible && Group.Leader!=0 ? Group :
            groups.FirstOrDefault(g=>g.Leader==hero) ?? groups.FirstOrDefault(g=>g.BoardVisible && g.Leader!=0);
        if (source==null)
        {
            notify("소속 일파의 교섭 현황만 확인할 수 있습니다.");
            return;
        }

        var peers=groups.Where(g=>g.Leader!=0 && g.Leader!=source.Leader && officers.Contains(g.Leader)).ToArray();
        if (peers.Length==0)
        {
            notify("교섭할 다른 일파가 없습니다.");
            return;
        }

        var rows=peers.Select((g,i)=>
        {
            string text=AccordText(book.Relation(force,source.Leader,g.Leader));
            if (source.Leader==hero && book.Operations?.LastOrDefault(o=>o.Force==force &&
                (o.Actor==hero && o.Target==g.Leader || o.Target==hero && o.Actor==g.Leader && o.Detected)) is { } op)
            {
                string outcome=op.Actor==hero ? (!op.Success ? "발각" : op.Detected ? "성공 후 발각" : "성공") :
                    op.Traced ? "차단·역추적" : op.Success ? "피해 감지" : "차단";
                text+=$"    {(op.Date-1)%12+1}월 {Talks[(int)op.Action]} {outcome}";
            }

            if (source.Leader==hero && book.Insiders?.LastOrDefault(s=>s.Force==force &&
                (s.Source==hero && s.Contact==g.Leader && s.Result==Betrayal.Caught ||
                 s.Source==g.Leader && s.Contact==hero)) is { } spy)
            {
                string report=spy.Result switch
                {
                    Betrayal.Caught=>spy.Source==hero ? "내통 적발" : "내통 발각",
                    Betrayal.Escape=>"기밀 전달 후 이탈",
                    _=>"기밀 전달"
                };

                text+=$"    {(spy.Date-1)%12+1}월 {name(spy.Officer)} {report}";
            }

            return new UiRow(i,g.Name,text);
        }).ToArray();
        Show($"{source.Name}    일파 관계",rows,i=>
        {
            page=Array.IndexOf(groups,peers[i]);
            motion=0;
        },source.Leader==hero ? "상대 일파로 이동한 뒤 교섭 제안을 누르십시오." : "살펴볼 일파를 선택하십시오.");
    }

    private void ShowTalks()
    {
        var book=ledger();
        ushort target=Group.Leader;
        var pact=book.Relation(force,hero,target);
        var options=new List<(Embassy Action,string Effect)>();
        if (pact.Allied) options.Add((Embassy.Leave,"공동 건의 지원을 끊습니다. 남은 지지 약속도 파기됩니다."));
        if (pact.Promise!=null) options.Add((Embassy.Renounce,"신뢰가 2 하락하고 연대가 끝납니다."));

        if (pact.LastTalk!=book.Council && pact.Promise==null)
        {
            if (pact.Trust<=0) options.Add((Embassy.Conciliate,"두 일파의 신뢰를 1 높입니다."));
            if (!pact.Allied) options.Add((Embassy.Alliance,"공동 건의에서 같은 편이면 지지가 1 늘어납니다."));
            var own=book.Blocs.First(b=>b.Force==force && b.Leader==hero);
            var peer=book.Blocs.First(b=>b.Force==force && b.Leader==target);
            if (book.MergeObstacle(own,peer,false)==null)
                options.Add((Embassy.Unite,"우리 수장과 자문회를 유지하며 상대 전원을 받아들입니다."));
            if (book.MergeObstacle(own,peer,true)==null)
                options.Add((Embassy.Federate,"두 수장 중 대표를 선출하고 자문회를 함께 구성합니다."));
            foreach (var topic in new[]{Embassy.March,Embassy.Levy,Embassy.Develop,Embassy.Intrigue})
                options.Add((topic,"다음 정기평정 전까지 함께 찬성합니다. 반대하면 신뢰가 2 하락합니다."));
        }

        if (book.CanOperate(pact,hero))
        {
            var peer=book.Blocs.First(b=>b.Force==force && b.Leader==target);
            options.Add((Embassy.Leak,"상대 정책과 책사의 업무를 알아냅니다. 차단 시 신뢰가 2 하락합니다."));
            if (peer.AgentTarget(Embassy.Divide)!=0)
                options.Add((Embassy.Divide,"일파 장수 한 명의 신뢰를 1 낮춥니다. 차단 시 신뢰가 2 하락합니다."));
            if (peer.AgentTarget(Embassy.Bribe)!=0)
                options.Add((Embassy.Bribe,"자문위원 한 명의 신뢰를 2 낮춥니다. 차단 시 신뢰가 2 하락합니다."));
        }

        if (options.Count==0)
        {
            notify("다음 정기평정에 다시 교섭할 수 있습니다.");
            return;
        }

        Show($"{Group.Name}    {AccordText(pact)}",
            options.Select((o,i)=>new UiRow(i,Talks[(int)o.Action],o.Effect)).ToArray(),
            i=>
            {
                var action=options[i].Action;
                if (action is not (Embassy.Unite or Embassy.Federate))
                {
                    notify(negotiate(target,action));
                    groups=rebuild();
                    return;
                }

                string question=action==Embassy.Federate ?
                    "선출 점수가 높은 수장이 대표가 되고 다른 수장은 부대표가 됩니다.\n대표의 교섭 관계와 방침을 따릅니다. 연합하시겠습니까?" :
                    $"「{Group.Name}」의 직책과 교섭 관계가 사라집니다. 흡수를 제안하시겠습니까?";
                confirmingMembership=confirm(question,yes=>
                {
                    confirmingMembership=false;
                    if (!yes) return;

                    string result=negotiate(target,action);
                    groups=rebuild();
                    page=Math.Max(0,Array.FindIndex(groups,g=>g.Members.Contains(hero)));
                    motion=0;
                    Refresh();
                    notify(result);
                });
            },
            "교섭은 상대별 한 번, 비밀 공작은 모든 일파를 통틀어 한 계절에 한 번입니다.");
    }
}

