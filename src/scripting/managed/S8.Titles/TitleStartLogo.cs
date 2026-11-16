using S8.Scripting;

namespace S8.Titles;

// 시작 화면 오른쪽 아래의 풍운 로고. 시작 화면이 보일 때마다 입력을 받지 않는 덧그림으로 연다.
// 로고 텍스처는 tools/pungun-logo/build_logo.py 가 docs/design/pungun-logo.png 로 만든다.
public sealed partial class TitleMod
{
    // 512x256 텍스처를 1920x1080 화면에서 이 크기로 그린다.
    private const int StartLogoWidth = 372, StartLogoHeight = 186;
    private const int StartLogoRightMargin = 36, StartLogoBottomMargin = 28;

    private GameCanvas? startLogoCanvas;

    private void ShowStartLogo()
    {
        if (startLogoCanvas is not null)
            return;
        var view = new GameCanvas();
        try
        {
            view.OpenPassive();
            int logo = view.LoadImage(File.ReadAllBytes(Asset("title-start-logo.g1t")));
            view.Image(logo, 1920 - StartLogoRightMargin - StartLogoWidth, 1080 - StartLogoBottomMargin - StartLogoHeight,
                StartLogoWidth, StartLogoHeight);
            startLogoCanvas = view;
        }
        catch (Exception error) when (error is IOException or EngineCallException)
        {
            // 로고는 꾸밈일 뿐이라 실패해도 시작 화면은 그대로 쓸 수 있어야 한다.
            File.WriteAllText(Path.Combine(Context.ModDirectory, "start-logo-error.log"), error.ToString());
            view.Close();
        }
    }

    private bool HandleStartLogoEvent(ScriptEvent kind, int owner)
    {
        if (kind == ScriptEvent.TitleScreenShown)
        {
            ShowStartLogo();
            return true;
        }
        if (startLogoCanvas?.Owner != owner)
            return false;
        if (kind == ScriptEvent.Closing)
            startLogoCanvas = null;
        return true;
    }
}
