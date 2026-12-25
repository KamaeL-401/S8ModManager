using S8.Scripting;

namespace S8.Soul;

internal sealed partial class FactionScreen
{
    private const int SetPolicy=27, SetDuty=28;
    private int leaderBorder,policyHit,policyBand,policyText;
    private static readonly (string Name,string Effect)[] Directions =
    [
        ("자율 판단","장수마다 자신의 판단에 따릅니다."),
        ("진출 우선","출진과 기법 습득을 지지합니다."),
        ("수비 우선","출진을 견제하고 징병을 지지합니다."),
        ("군비 확충","징병과 세력의 기술 개발을 지지합니다."),
        ("계략 우선","계략과 비책 사용을 지지합니다."),
        ("인재 확보","무소속 영입과 다른 일파 장수 포섭을 돕습니다.")
    ];
    internal static readonly (string Name,string Effect)[] Tasks =
    [
        ("자동 설득","전담 업무를 해제하고 기존 안건 설득만 맡깁니다."),
        ("결속 강화","세 차례 연속 반대 시 이탈합니다. 적의 공작을 막고 내통자를 색출합니다."),
        ("반대파 공작","공동 건의에서 반대 진영의 지지를 한 점 낮춥니다."),
        ("정책 연구","수장이 정한 정책의 찬반 효과를 두 배로 높입니다."),
        ("출진 지지","출진에 찬성하도록 일파 장수들을 독려합니다."),
        ("군사 설득","징병과 기술 개발, 기법 습득을 지지합니다."),
        ("무장 포섭","다른 일파의 장수를 포섭할 때 힘을 보탭니다."),
        ("인사 추천","한 계절 이상 빈 자리에 역량 70 이상의 인재를 추천합니다."),
        ("불만 해소","정기평정마다 불만이 가장 큰 동료 한 명의 신뢰를 1 회복합니다."),
        ("내정 협력","자발적 협력을 판단할 때 만족도를 한 단계 높여 봅니다."),
        ("파벌 교섭","공동 건의 교섭에 필요한 역량을 80에서 70으로 낮춥니다."),
        ("연대 결성","다른 일파와 함께 건의하면 같은 편의 지지가 한 점 늘어납니다."),
        ("인재 영입","무소속 장수를 영입할 때 힘을 보탭니다.")
    ];

    internal static string OrderName(Direction policy,Duty work,int slot) =>
        slot<0 ? Directions[(int)policy].Name : Tasks[(int)work].Name;

    internal static string OrderCell(string description,bool selected,bool active) =>
        (selected && active ? "○" : "")+"\t"+(selected && !active ? "수행 불가   " : "")+description;

    private void Orders(int slot)
    {
        if (!Editable || CurrentBloc is not { } bloc) return;

        if (bloc.Contest!=null)
        {
            notify("수장 경합이 끝난 뒤 지시할 수 있습니다.");
            return;
        }

        bool policy=slot<0;
        ushort officer=policy ? hero : Group.Advisors[slot];
        if (officer==0) return;

        var board=bloc.Board;
        int selected=policy ? (int)(board?.Policy ?? Direction.Free) : (int)(board?.Jobs?[slot]?.Work ?? Duty.Auto);
        int[] options=policy ? [0,1,2,3,4,5] : [0,slot*3+1,slot*3+2,slot*3+3];
        var descriptions=policy ? Directions : Tasks;
        var rows=options.Select((id,i)=>new UiRow(i,descriptions[id].Name,
            OrderCell(descriptions[id].Effect,id==selected,
                policy || selected==0 || bloc.Working((Duty)selected)))).ToArray();
        Show(policy ? $"{Group.Name}    정책 지시" : $"{Offices[slot]}  {name(officer)}    업무 지정",rows,i=>
        {
            int id=options[i];
            if (id==selected) return;

            if (!direct(officer,policy ? (Direction)id : Direction.Free,policy ? Duty.Auto : (Duty)id,slot))
            {
                notify("수장이나 담당자가 바뀌어 지시하지 못했습니다.");
                return;
            }

            groups=rebuild();
        },policy ? "일파의 정책을 선택하십시오." : "역량 70 이상, 신뢰도 -1 이상이면 자동 설득과 함께 수행합니다.",
        orders:true);
    }
}
