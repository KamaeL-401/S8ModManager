using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Titles;

public sealed record CampaignResult(bool Won, ushort Officer);

public sealed partial class TitleMod
{
    private delegate void ResultStep(nint view);
    private delegate void ResultSpeech(nint dialog, [MarshalAs(UnmanagedType.LPWStr)] string text);
    private delegate nint InputManager();
    private delegate byte RegisteredLayout(nint manager, nint layout);
    private delegate int LoadResultPack(nint manager, int pack, byte synchronous);
    private delegate void ReleaseResultPack(nint manager, int pack);

    private const int ResultPackManager = 0x2EA6838;
    private const int BattlePictures = 18;
    private const int BattleLetters = 19;
    private nint resultPacks;
    private nint resultView;
    private readonly Queue<CampaignResult> resultQueue = new();
    private enum ResultPhase { Create, Portrait, WaitForText, Fade, Hide, Release }
    private int resultWait;
    private ResultPhase resultPhase;

    private void PlayCampaignResults(CampaignResult[] results)
    {
        foreach (var result in results) resultQueue.Enqueue(result);
        resultPhase = ResultPhase.Create;
        World.HoldCityEventsFor(100);
    }

    private void AdvanceCampaignResult()
    {
        var result = resultQueue.Peek();
        var image = GameCode.ModuleBase;
        void Step(int offset) => Marshal.GetDelegateForFunctionPointer<ResultStep>(image + offset)(resultView);
        static void Layer(nint layout, int method) =>
            Marshal.GetDelegateForFunctionPointer<ResultStep>(Marshal.ReadIntPtr(Marshal.ReadIntPtr(layout),
                method))(layout);

        void Next(ResultPhase phase, int ms)
        {
            resultPhase = phase;
            World.HoldCityEventsFor(ms);
        }

        switch (resultPhase)
        {
            case ResultPhase.Create:
                // 원작은 창 생성 중 그림을 연결한다. 연속 재생 중에는 두 묶음을 유지한다.
                if (resultPacks == 0)
                {
                    resultPacks = ReadPointer(image + ResultPackManager);
                    if (resultPacks == 0)
                    {
                        CloseCampaignResult();
                        RequestCampaignNotices();
                        return;
                    }

                    var load = Marshal.GetDelegateForFunctionPointer<LoadResultPack>(image + 0x1EF4D40);
                    load(resultPacks, BattlePictures, 1);
                    load(resultPacks, BattleLetters, 1);
                }

                nint root = ReadPointer(image + GameRootPointer);
                resultView = Marshal.AllocHGlobal(0x60);
                Marshal.Copy(new byte[0x60], 0, resultView, 0x60);
                Marshal.WriteByte(resultView, (byte)(result.Won ? 1 : 0));
                Marshal.WriteIntPtr(resultView, 8, ReadPointer(root + OfficerTableOffset + result.Officer * 8));

                // 원작의 승리 또는 패배 창만 생성한다. 지도와 점령 창은 생성하지 않는다.
                Step(result.Won ? 0x1DF7B90 : 0x1DF7740);
                Next(ResultPhase.Portrait, 300);
                break;

            case ResultPhase.Portrait:
                var panel = Marshal.ReadIntPtr(resultView, result.Won ? 0x50 : 0x58);
                Step(result.Won ? 0x1DF7A70 : 0x1DF7650);
                var dialog = Marshal.ReadIntPtr(panel, result.Won ? 0x1E0 : 0x1E8);
                if (dialog != 0)
                    Marshal.GetDelegateForFunctionPointer<ResultSpeech>(image + 0x13F9540)(dialog,
                        result.Won ? "이번 전역은 우리 군의 승리다!" : "이번 전역은 우리 군의 패배다…");
                resultWait = 0;
                Next(ResultPhase.WaitForText, 1100);
                break;

            case ResultPhase.WaitForText:
                var portrait = Marshal.ReadIntPtr(resultView, result.Won ? 0x50 : 0x58);
                if (Marshal.ReadInt32(portrait, 0x1A8) is 1 or 2 && resultWait++ < 30)
                    Next(ResultPhase.WaitForText, 150);
                else
                    Next(ResultPhase.Fade, 2400);
                break;

            case ResultPhase.Fade:
                Step(result.Won ? 0x1DF78A0 : 0x1DF75E0);
                Next(ResultPhase.Hide, 900);
                break;
            case ResultPhase.Hide:
                var manager = Marshal.GetDelegateForFunctionPointer<InputManager>(image + 0xF410)();
                var registered = Marshal.GetDelegateForFunctionPointer<RegisteredLayout>(image + 0x1EC1F90);

                for (int offset = 0x58; offset >= 0x50; offset -= 8)
                {
                    var layout = Marshal.ReadIntPtr(resultView, offset);
                    if (layout != 0 && registered(manager, layout) != 0)
                        Layer(layout, 0x50);
                }

                Next(ResultPhase.Release, 400);
                break;

            case ResultPhase.Release:
                ReleaseResultView();
                resultQueue.Dequeue();
                if (resultQueue.Count != 0)
                    Next(ResultPhase.Create, 350);
                else
                {
                    CloseCampaignResult();
                    RequestCampaignNotices();
                }

                break;
        }
    }

    private void ReleaseResultView()
    {
        if (resultView == 0) return;

        Marshal.GetDelegateForFunctionPointer<ResultStep>(GameCode.ModuleBase + 0x1DF7360)(resultView);
        Marshal.FreeHGlobal(resultView);
        resultView = 0;
    }

    private void CloseCampaignResult()
    {
        if (resultQueue.Count == 0 && resultView == 0 && resultPacks == 0) return;

        ReleaseResultView();
        var image = GameCode.ModuleBase;
        if (resultPacks != 0 && resultPacks == ReadPointer(image + ResultPackManager))
        {
            var release = Marshal.GetDelegateForFunctionPointer<ReleaseResultPack>(image + 0x1EF4E30);
            release(resultPacks, BattleLetters);
            release(resultPacks, BattlePictures);
        }

        resultPacks = 0;
        resultQueue.Clear();
        World.HoldCityEvents(false);
    }
}
