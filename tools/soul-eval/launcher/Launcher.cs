using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Net;
using System.Net.Http;
using System.Net.Sockets;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Web.Script.Serialization;

internal sealed class Launcher : Form
{
    private readonly ServerFiles files = new ServerFiles(Path.Combine(
        Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "Pungun", "SoulServer"));
    private readonly Label status = new Label { Dock = DockStyle.Fill, TextAlign = ContentAlignment.MiddleLeft };
    private readonly Button action = new Button { Dock = DockStyle.Bottom, Height = 52 };
    private CancellationTokenSource pending;
    private bool closing;
    private Process server;
    private string lastError;
    private const string Alias = "pungun-soul";
    private const string Idle = "내 PC의 CPU로 실행합니다.\n처음에는 서버와 모델(약 491 MB)을 인터넷에서 받습니다.";
    private readonly System.Windows.Forms.Timer monitor = new System.Windows.Forms.Timer { Interval = 1000 };

    internal Launcher()
    {
        Text = "풍운 모드 · 영혼 AI";
        Font = new Font("맑은 고딕", 12);
        AutoScaleMode = AutoScaleMode.Dpi;
        ClientSize = new Size(525, 225);
        MinimumSize = new Size(500, 240);
        Padding = new Padding(20);
        StartPosition = FormStartPosition.CenterScreen;
        status.Text = Idle;
        action.Text = "서버 시작";
        Controls.Add(status);
        Controls.Add(action);
        action.Click += async delegate { await Toggle(); };
        AcceptButton = action;

        monitor.Tick += delegate
        {
            if (pending == null && server != null && server.HasExited)
            {
                string message = ExitMessage();
                StopServer();
                status.Text = message;
                action.Text = "다시 시작";
            }
        };

        monitor.Start();
    }

    private static int PickPort()
    {
        foreach (int port in new[] { 8080, 18381, 18382 })
        {
            var listener = new TcpListener(IPAddress.Loopback, port);
            try
            {
                listener.ExclusiveAddressUse = true;
                listener.Start();
                return port;
            }
            catch (SocketException) { }
            finally { listener.Stop(); }
        }

        throw new IOException("연결 포트가 모두 사용 중입니다. 다른 로컬 AI 창을 닫고 다시 시도해 주세요.");
    }

    private async Task Toggle()
    {
        if (pending != null)
        {
            action.Enabled = false;
            pending.Cancel();
            return;
        }

        if (server != null)
        {
            StopServer();
            status.Text = "서버를 종료했습니다. 다음 실행에는 저장된 모델을 사용합니다.";
            action.Text = "다시 시작";

            return;
        }

        var operation = new CancellationTokenSource();
        pending = operation;
        var token = operation.Token;
        IProgress<string> progress = new Progress<string>(value =>
        {
            if (pending == operation && !token.IsCancellationRequested) status.Text = value;
        });
        action.Text = "취소";

        try
        {
            status.Text = "실행 파일을 준비하고 있습니다.";
            string exe = await Task.Run(() => files.Prepare(progress, token));
            token.ThrowIfCancellationRequested();
            int port = PickPort();
            lastError = null;

            var info = new ProcessStartInfo(exe, "-m \"" + files.Model + "\" --alias " + Alias +
                " --host 127.0.0.1 --port " + port + " -ngl 0 -t 1 -tb 1 -c 1024 -np 1")
            {
                UseShellExecute = false, CreateNoWindow = true, RedirectStandardError = true,
                WorkingDirectory = Path.GetDirectoryName(exe)
            };

            server = Process.Start(info);
            server.ErrorDataReceived += delegate(object sender, DataReceivedEventArgs e)
            {
                if (!String.IsNullOrWhiteSpace(e.Data)) Volatile.Write(ref lastError, e.Data);
            }

            ;
            server.BeginErrorReadLine();
            status.Text = "모델을 열고 첫 응답을 확인하고 있습니다.";
            await CheckServer(port, token);
            action.Text = "서버 종료";
            status.Text = "사용할 준비가 되었습니다. 이 창을 열어 두세요.\n\n내 PC 연결 주소   127.0.0.1:" + port;
        }
        catch (Exception error)
        {
            StopServer();
            status.Text = token.IsCancellationRequested ? "취소했습니다. 다시 시작할 수 있습니다." :
                "준비를 마치지 못했습니다. "
                + (error is WebException ? "인터넷 연결을 확인해 주세요.\n" : "\n") + error.Message;
            action.Text = "다시 시도";
        }
        finally
        {
            pending = null;
            operation.Dispose();
            action.Enabled = true;
            if (closing) Close();
        }
    }

    private async Task CheckServer(int port, CancellationToken token)
    {
        using (var http = new HttpClient(new HttpClientHandler { UseProxy = false }))
        using (var deadline = CancellationTokenSource.CreateLinkedTokenSource(token))
        {
            http.BaseAddress = new Uri("http://127.0.0.1:" + port);
            http.Timeout = Timeout.InfiniteTimeSpan;
            deadline.CancelAfter(TimeSpan.FromMinutes(3));

            try
            {
                while (true)
                {
                    if (server.HasExited) throw new IOException(ExitMessage());
                    try
                    {
                        using (var health = await http.GetAsync("/health", deadline.Token))
                            if (health.IsSuccessStatusCode) break;
                    }
                    catch (HttpRequestException) { }

                    await Task.Delay(350, deadline.Token);
                }

                string json = new JavaScriptSerializer().Serialize(new {
                    model = Alias, max_tokens = 8, temperature = 0,
                    messages = new[] { new { role = "user", content = "Reply with OK." } }
                });
                using (var body = new StringContent(json, Encoding.UTF8, "application/json"))
                using (var reply = await http.PostAsync("/v1/chat/completions", body, deadline.Token))
                {
                    reply.EnsureSuccessStatusCode();
                    var result = new JavaScriptSerializer()
                        .Deserialize<Completion>(await reply.Content.ReadAsStringAsync());
                    if (result == null || result.choices == null || !result.choices.Any(
                        c => c != null && c.message != null && !String.IsNullOrWhiteSpace(c.message.content)))
                        throw new InvalidDataException("모델이 빈 응답을 보냈습니다.");
                    if (server.HasExited) throw new IOException(ExitMessage());
                }
            }
            catch (OperationCanceledException)
            {
                token.ThrowIfCancellationRequested();
                throw new TimeoutException("3분 동안 응답이 없었습니다. 다른 프로그램을 닫고 다시 시도해 주세요.");
            }
        }
    }

    public sealed class Completion { public Choice[] choices { get; set; } }
    public sealed class Choice { public MessageBody message { get; set; } }
    public sealed class MessageBody { public string content { get; set; } }

    private string ExitMessage()
    {
        return "서버가 종료되었습니다 (" + server.ExitCode + "). " + Volatile.Read(ref lastError);
    }

    private void StopServer()
    {
        if (server == null) return;
        try {
            if (!server.HasExited)
        {
            server.Kill();
            server.WaitForExit(3000);
        } }
        catch (InvalidOperationException) { }
        finally
        {
            server.Dispose();
            server = null;
        }
    }

    protected override void OnFormClosing(FormClosingEventArgs e)
    {
        if (pending != null)
        {
            e.Cancel = true;
            closing = true;
            pending.Cancel();
        }
        else
        {
            monitor.Stop();
            StopServer();
        }

        base.OnFormClosing(e);
    }

    [STAThread]
    private static void Main()
    {
        ServicePointManager.SecurityProtocol = SecurityProtocolType.Tls12;
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        bool first;

        using (var guard = new Mutex(true, @"Local\PungunSoulServer_Launcher", out first))
        {
            if (first) Application.Run(new Launcher());
            else MessageBox.Show("이미 실행 중입니다. 작업 표시줄에서 영혼 AI 창을 선택하세요.", "풍운 모드");
        }
    }
}
