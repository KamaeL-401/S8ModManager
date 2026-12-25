using System.Globalization;
using S8.Scripting;

namespace S8.ManagerMod;

// The "모드" tab on the title screen's options: one row per mod the manager found.
// A toggle takes effect at once; the manager then sends Configure, and the tab is
// rebuilt from the new state. This mod lists itself without a toggle, so the tab
// that switches mods back on cannot be switched off from the tab.
public sealed class ManagerMod : ScriptMod
{
    public const string SelfId = "s8.manager";
    private static readonly string[] Toggle = ["끔", "켬"];
    private static readonly string[] DeveloperLevels = ["끄기", "켜기", "자동화"];
    private static readonly string[] Required = ["필수"];
    private static readonly string[] External = ["외부"];
    private const string ExternalRuntime = "external";

    private ModCatalog catalog = null!;
    private string? catalogText;
    private (int Developer, bool Update, bool Cheat)? registeredOptions;

    private const int DeveloperRow = 0x7000;
    private const int UpdateRow = 0x7001;
    private const int CheatLinkRow = 0x7002;

    protected override void OnLoad() => Refresh();

    protected override void OnEvent(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.Configure)
            Refresh();
    }

    private void Refresh()
    {
        string text = ModCatalog.ReadText(catalogText);
        var options = (Developer: DeveloperMode.Level(Context.GameDirectory),
            Update: UpdateCheck.IsOn(Context.GameDirectory), Cheat: CheatLink.IsOn(Context.GameDirectory));
        if (!ReferenceEquals(text, catalogText))
            catalog = Ordered(ModCatalog.Parse(text));
        else if (registeredOptions == options)
            return;
        var rows = Rows(catalog);
        rows.Insert(0, new OptionRow(DeveloperRow, "개발 모드",
            "【개발 모드】\n켜기: 게임을 켠 채로 Lua 모드의 .lua 파일을 저장했을 때\n그 모드를 다음 사건 때 다시 불러옵니다.\n자동화: 켜기에 더해, 시험 도구가 게임을 움직입니다\n(scripts\\battle_cmd.txt 의 전투 부대 이동 명령 등).\n\n모드를 만들 때만 켜십시오. 끄면 파일을 살피지 않습니다.",
            DeveloperLevels, options.Developer));
        rows.Insert(1, new OptionRow(UpdateRow, "자동 업데이트",
            "【자동 업데이트】\n켜 두면 런처를 켤 때 설치된 우리 모드의 새 판을 확인해\n묻지 않고 받아 적용합니다. 받는 동안 진행 창이 뜹니다.\n\n끄면 확인하지 않습니다. 설치·제거는 런처의 모드 매니저 단추에서 합니다.",
            Toggle, options.Update ? 1 : 0));
        rows.Insert(2, new OptionRow(CheatLinkRow, "통합치트 연결",
            "【통합치트 연결】\n켜 두면 명령 팔레트(컨트롤+F)에서 통합치트의 설정도 찾아 바꿉니다.\n이를 위해 통합치트의 그리기 함수(평정 설정 창 포함)에 연결합니다.\n\n끊김이 느껴지면 꺼 보십시오. 바꾼 값은 게임을 다시 켤 때 적용됩니다.",
            Toggle, options.Cheat ? 1 : 0));
        SetOptionsTab("모드", rows, Changed);
        catalogText = text;
        registeredOptions = options;
    }

    // The manager lists skipped mods first, so a toggle reorders its list. Rows on
    // screen keep their index across a refresh, so the order must not depend on state.
    public static ModCatalog Ordered(ModCatalog catalog) => catalog with
    {
        Mods = catalog.Mods.OrderBy(mod => mod.Id, StringComparer.Ordinal)
            .ThenBy(mod => mod.Runtime, StringComparer.Ordinal)
            .ThenBy(mod => mod.Version, StringComparer.Ordinal)
            .ToList()
    };

    public static List<OptionRow> Rows(ModCatalog catalog) =>
        catalog.Mods.Select((mod, index) => mod.Id == SelfId
                ? new OptionRow(index, Label(mod), Describe(catalog, mod), Required)
                : mod.Runtime == ExternalRuntime
                    ? new OptionRow(index, Label(mod), Describe(catalog, mod), External)
                    : new OptionRow(index, Label(mod), Describe(catalog, mod), Toggle, mod.Enabled ? 1 : 0))
            .ToList();

    private void Changed(int action, int choice)
    {
        registeredOptions = null;
        if (action == DeveloperRow)
        {
            DeveloperMode.SetLevel(Context.GameDirectory, choice);
            return;
        }

        if (action == UpdateRow)
        {
            UpdateCheck.Set(Context.GameDirectory, choice == 1);
            return;
        }

        if (action == CheatLinkRow)
        {
            CheatLink.Set(Context.GameDirectory, choice == 1);
            return;
        }

        var mod = catalog.Mods[action];
        if (mod.Id != SelfId && mod.Runtime != ExternalRuntime)
            ModCatalog.SetEnabled(mod.Id, choice == 1);
    }

    // The options font has no middle dot: U+00B7 draws as two dots, and U+30FB and
    // the game's own tab glyph (U+E060) draw blank in rows and the description panel.
    private static string Label(ModInfo mod) => mod.Name.Replace('·', '/').Replace('・', '/');

    public static string Describe(ModCatalog catalog, ModInfo mod)
    {
        var lines = new List<string>
        {
            $"【{Label(mod)}】",
            $"{mod.Id} / 판 {mod.Version} / {(mod.Runtime == ExternalRuntime ? "외부" : mod.Runtime.ToUpperInvariant())}",
            "상태: " + mod.State switch
            {
                ModLoadState.Loaded => "적용 중",
                ModLoadState.Skipped => "건너뜀",
                _ => "불러오기 실패"
            }
        };

        if (mod.Author.Length != 0)
            lines.Add("작성자: " + mod.Author);
        if (mod.Reason.Length != 0)
            lines.Add("사유: " + mod.Reason);

        lines.Add(mod.ApiVersion == 0
            ? "요구 API: 제한 없음"
            : $"요구 API: {mod.ApiVersion} (매니저 {catalog.HostApiVersion}, {(mod.ApiVersion == catalog.HostApiVersion ? "일치" : "불일치")})");
        lines.Add(mod.GameBuild == 0
            ? "지원 게임 빌드: 제한 없음"
            : $"지원 게임 빌드: {Hex(mod.GameBuild)} (현재 {Hex(catalog.GameBuild)}, {(mod.GameBuild == catalog.GameBuild ? "일치" : "불일치")})");

        if (mod.Dependencies.Count != 0)
            lines.Add("필요 모드: " + string.Join(", ", mod.Dependencies));
        if (mod.Conflicts.Count != 0)
        {
            var active = mod.Conflicts.Where(id =>
                catalog.Mods.Any(other => other.Id == id && other.State == ModLoadState.Loaded)).ToList();
            lines.Add("충돌 모드: " + string.Join(", ", mod.Conflicts) +
                      (active.Count == 0 ? " (현재 충돌 없음)" : $" (적용 중: {string.Join(", ", active)})"));
        }
        else
        {
            lines.Add("충돌 모드: 없음");
        }

        lines.Add("");
        lines.Add(mod.Id == SelfId ? "이 탭을 표시하는 모드라 끌 수 없습니다."
            : mod.Runtime == ExternalRuntime
            ? "게임 폴더의 외부 DLL입니다. 게임이 직접 불러오므로 여기서 끌 수 없습니다."
            : mod.Runtime == "native" ? "네이티브 DLL 모드입니다. 켜고 끄면 게임을 다시 켤 때 적용됩니다."
            : mod.Runtime == "data" ? "다른 모드가 쓰는 자료 묶음입니다. 실행되는 코드는 없습니다."
            : "켜고 끄면 바로 적용됩니다.");
        return string.Join("\n", lines);
    }

    private static string Hex(uint value) => value.ToString("X8", CultureInfo.InvariantCulture);
}
