using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.SortiePreview;

public sealed unsafe class SortiePreviewMod : ScriptMod
{
    private const int SelectionType = 0x257E008, DepartType = 0x25BFBF0;
    private static readonly int[] StatKinds = [7, 8, 2, 3];
    internal static readonly string[] Tactics =
    [
        "강격", "난격", "교란", "맹돌", "창금", "연격", "돌격", "급습", "기사", "차현",
        "제사", "난사", "화시", "원사", "시람", "화전", "난전", "연환", "돌관", "폭선",
        "열화", "격류", "낙석", "요격", "동토", "분기", "고무", "매성", "치료", "천계",
        "풍변", "천변", "요술", "환술", "낙뢰"
    ];
    internal static readonly string[] Skills =
        ["보장", "기장", "궁장", "수군", "조기", "신산", "귀모", "원호", "파성", "행군", "", "", "위풍"];

    private nint game;
    private NativePreview? window;
    private Selection last;

    protected override void OnLoad()
    {
        game = GameCode.ModuleBase;
        bool compatible = Matches(0x1E3CE30, "48895C2408574883")
            && Matches(0x1E3CAB0, "4C89442418555657")
            && Matches(0x14303A0, "4055415441554156")
            && Matches(0x142F700, "4055415441554156")
            && Matches(0xF0D0, "488D0539A1E802")
            && Matches(0x189D280, "48895C2408")
            && Matches(0x189CE10, "4885D2")
            && Matches(0x1A1A160, "488BC45541544155");
        if (compatible)
            window = new NativePreview(Refresh);
    }

    protected override void OnUnload()
    {
        window?.Dispose();
        window = null;
    }

    private bool Matches(int offset, string bytes)
    {
        byte[] expected = Convert.FromHexString(bytes);
        return GameCode.Read(game + offset, expected.Length).AsSpan().SequenceEqual(expected);
    }

    private static nint Ptr(nint address, int offset = 0) => *(nint*)(address + offset);
    private static int Int(nint address, int offset) => *(int*)(address + offset);
    private static ushort Id(nint person) => *(ushort*)(person + 8);

    private readonly record struct Selection(nint State, nint Dialog, nint Detail, int UnitIndex, int Mode,
        nint Candidate,
        nint Leader, nint First, nint Second, nint Troop, nint Ship, nint Weapon, int Count, int Side);

    private Selection ReadSelection(nint dialog)
    {
        nint manager = game + 0x2E99210;
        long count = *(long*)(manager + 0x10);
        if (count < 2)
            return default;

        nint state = Ptr(Ptr(manager, 0x20) + (nint)((count - 1) * 8));
        if (Ptr(state) != game + SelectionType)
            return default;

        nint parent = Ptr(state, 0x18);
        if (parent == 0 || Ptr(parent) != game + DepartType)
            return default;

        nint config = Ptr(dialog, 0x290);
        nint list = Ptr(dialog, 0x250);
        if (config == 0 || list == 0 || Ptr(list) != game + 0x25826D0)
            return default;

        int mode = Int(config, 0x20);
        if (mode is not (1 or 2))
            return default;

        nint core = Ptr(list, 0x140);
        if (core == 0 || Ptr(core) != game + 0x2586AA8)
            return default;

        nint scroll = Ptr(core, 0x148);
        nint scrollLayout = scroll == 0 ? 0 : Ptr(scroll, 0x20);
        nint cursor = scrollLayout == 0 ? 0 : Ptr(scrollLayout, 0x20);
        if (cursor == 0)
            return default;

        int relative = Int(list, 0x32C);
        if (mode == 2 && relative < 0)
            relative = 0;
        int row = relative + Int(cursor, 0x5C);
        int rows = Int(core, 0x1D8);
        if (relative < 0 || row < 0 || row >= rows)
            return default;

        nint array = Ptr(core, 0x1D0);
        nint candidate = Ptr(array + row * 8);
        nint detail = Ptr(parent, 0x488);
        if (candidate == 0 || detail == 0 || Ptr(candidate) != game + 0x2688548)
            return default;

        int index = Int(detail, 0x250);
        if ((uint)index >= 10)
            return default;

        nint unit = detail + 0x288 + index * 0x48;
        nint leader = Ptr(unit);
        nint first = Ptr(unit, 8), second = Ptr(unit, 16);

        if (mode == 2)
        {
            nint handle = Ptr(core, 0x168);
            nint heads = Ptr(game, 0x3B94AC0);
            nint firstSelected = 0, secondSelected = 0;
            if (handle != 0 && heads != 0)
            {
                for (nint node = Ptr(heads + Int(handle, 0) * 8); node != 0; node = Ptr(node, 8))
                {
                    int selected = Int(node, 0);
                    if ((uint)selected >= (uint)rows)
                        continue;
                    if (firstSelected == 0)
                        firstSelected = Ptr(array + selected * 8);
                    else
                    {
                        secondSelected = Ptr(array + selected * 8);
                        break;
                    }
                }
            }

            // Keep the existing first deputy first when the checked rows contain it.
            if (secondSelected != 0 && secondSelected == first)
                (firstSelected, secondSelected) = (secondSelected, firstSelected);
            first = firstSelected;
            second = secondSelected;
        }

        return new Selection(state, dialog, detail, index, mode, candidate, leader, first, second,
            Ptr(unit, 0x18), Ptr(unit, 0x20), Ptr(unit, 0x30), Int(unit, 0x28), Int(unit, 0x38));
    }

    private (bool Changed, PreviewFrame? Frame) Refresh(nint dialog, bool force)
    {
        Selection selection = ReadSelection(dialog);
        if (selection == last && !force)
            return (false, null);

        last = selection;
        if (selection.State == 0)
            return (true, null);

        nint unit = selection.Detail + 0x288 + selection.UnitIndex * 0x48;
        nint context = Ptr(selection.Detail, 0x558);
        var current = Calculate(unit, context, selection.Detail);
        string name = PersonName(selection.Candidate);
        var options = new List<PreviewOption>(2);

        byte* formation = stackalloc byte[0x300];
        nint draft = (nint)formation + 0x30 + selection.UnitIndex * 0x48;
        if (selection.Mode == 1)
        {
            Buffer.MemoryCopy((void*)(selection.Detail + 0x258), formation, 0x300, 0x300);
            if (selection.Candidate != selection.Leader)
            {
                ((delegate* unmanaged<nint, nint, int, void>)(game + 0x189CE10))(
                    (nint)formation, selection.Candidate, selection.UnitIndex);
                ((delegate* unmanaged<nint, nint, void>)(game + 0x189D280))(draft, selection.Candidate);
            }

            options.Add(new PreviewOption("부대장", Calculate(draft, context, selection.Detail)));
        }
        else
        {
            Buffer.MemoryCopy((void*)unit, (void*)draft, 0x48, 0x48);
            nint first = selection.First, second = selection.Second, candidate = selection.Candidate;
            if (candidate == first || candidate == second)
            {
                *(nint*)(draft + 8) = first;
                *(nint*)(draft + 16) = second;
                options.Add(new PreviewOption("현재 선택", Calculate(draft, context, selection.Detail)));
            }
            else if (first == 0 || second == 0)
            {
                *(nint*)(draft + 8) = first == 0 ? candidate : first;
                *(nint*)(draft + 16) = first == 0 ? second : candidate;
                options.Add(new PreviewOption("부장 추가", Calculate(draft, context, selection.Detail)));
            }
            else
            {
                *(nint*)(draft + 8) = candidate;
                *(nint*)(draft + 16) = second;
                options.Add(new PreviewOption(PersonName(first) + " 교체",
                    Calculate(draft, context, selection.Detail)));
                *(nint*)(draft + 8) = first;
                *(nint*)(draft + 16) = candidate;
                options.Add(new PreviewOption(PersonName(second) + " 교체",
                    Calculate(draft, context, selection.Detail)));
            }
        }

        return (true,
            new PreviewFrame(name, current, options) { Dialog = selection.Dialog, Detail = selection.Detail });
    }

    private FormationResult Calculate(nint unit, nint context, nint detail)
    {
        var stats = new int[4];
        var tactics = new byte[Tactics.Length];
        var skills = new byte[Skills.Length];
        var traits = new Dictionary<ushort, string>();
        var descriptions = new Dictionary<ushort, string>();
        var grades = new Dictionary<ushort, ushort>();
        int troops = Int(unit, 0x28);
        var stat = (delegate* unmanaged<int, nint, nint, int>)(game + 0x1E3CE30);
        var skill = (delegate* unmanaged<nint, nint, nint, nint, uint>)(game + 0x1790DB0);
        var traitName = (delegate* unmanaged<nint, char*>)(game + 0x170E2D0);
        if (Ptr(unit) != 0 && Ptr(unit, 0x18) != 0 && troops > 0)
            for (int index = 0; index < stats.Length; index++)
                stats[index] = stat(StatKinds[index], unit, context);

        for (int slot = 0; slot < 3; slot++)
        {
            nint person = Ptr(unit, slot * 8);
            if (person == 0)
                continue;

            for (int index = 0; index < tactics.Length; index++)
            {
                nint tactic = Ptr(detail, 0x760 + index * 8);
                if (tactic != 0 && *(byte*)(tactic + 8) is var id && id < 0x97)
                    tactics[index] = Math.Max(tactics[index], *(byte*)(person + 0x138 + id));
            }

            for (int index = 0; index < skills.Length; index++)
            {
                nint data = Ptr(detail, 0x878 + index * 8);
                if (data != 0)
                    skills[index] = Math.Max(skills[index], (byte)skill(person, data, 0, 0));
            }

            for (int index = 0; index < 3; index++)
            {
                nint trait = Ptr(person, 0x88 + index * 8);
                if (trait != 0 && Id(trait) is > 0 and <= 300)
                {
                    char* name = traitName(trait);
                    if (traits.TryAdd(Id(trait), name == null || *name == 0 ? $"기재 {Id(trait)}" : new string(name)))
                    {
                        ushort grade = *(ushort*)(trait + 0x2E);
                        grades.Add(Id(trait), grade is >= 1 and <= 3 ? grade : (ushort)2);
                        char* description = ((delegate* unmanaged<nint, char*>)(game + 0x170ABB0))(trait);
                        descriptions.Add(Id(trait),
                            description == null || *description == 0 ? "등록된 설명이 없습니다."
                            : new string(description));
                    }
                }
            }
        }

        return new FormationResult(stats, troops, tactics, skills, traits)
        {
            Descriptions = descriptions,
            TraitGrades = grades,
            Draft = new ReadOnlySpan<byte>((void*)unit, 0x48).ToArray()
        };
    }

    private string PersonName(nint person)
    {
        char* name = ((delegate* unmanaged<nint, char*>)(game + 0x1713DB0))(person);
        return name == null ? $"장수 {Id(person)}" : new string(name);
    }
}
