using System;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Net;
using System.Security.Cryptography;
using System.Threading;
using System.Threading.Tasks;

internal sealed class ServerFiles
{
    internal const string Build = "b11311";
    internal const string ArchiveUrl =
        "https://github.com/ggml-org/llama.cpp/releases/download/" + Build + "/llama-" + Build + "-bin-win-cpu-x64.zip";
    internal const string ArchiveHash = "5a898a4c820bf5e72e1ed11a0c78b2e4fa8af2c2496cd66572caebb9c456642e";
    internal const string ModelUrl =
        "https://huggingface.co/Qwen/Qwen2.5-0.5B-Instruct-GGUF/resolve/6dd44a1fb35d11b5d1b28902876ce3cc9e882d0e/qwen2.5-0.5b-instruct-q4_k_m.gguf";
    internal const string ModelHash = "74a4da8c9fdbcd15bd1f6d01d621410d31c6fc00986f5eb687824e7b93d7a9db";

    internal readonly string Root;
    internal string Model { get { return Path.Combine(Root, "qwen2.5-0.5b-instruct-q4_k_m.gguf"); } }
    internal ServerFiles(string root) { Root = root; }

    private static bool Matches(string path, string expected)
    {
        using (var stream = File.OpenRead(path))
        using (var sha = SHA256.Create())
            return BitConverter.ToString(sha.ComputeHash(stream)).Replace("-", "")
                .Equals(expected, StringComparison.OrdinalIgnoreCase);
    }

    private static async Task Download(string name, string url, string hash, string target,
        IProgress<string> progress, CancellationToken token)
    {
        string staged = target + ".part";
        try
        {
            using (var client = new WebClient())
            {
                long lastMiB = -1;
                client.Headers[HttpRequestHeader.UserAgent] = "PungunSoulServer/1.0";

                client.DownloadProgressChanged += delegate(object sender, DownloadProgressChangedEventArgs e)
                {
                    long mib = e.BytesReceived >> 20;
                    if (mib == lastMiB) return;

                    lastMiB = mib;
                    progress.Report(name + " 받는 중 · " + mib + " MiB");
                }

                ;
                token.ThrowIfCancellationRequested();
                var download = client.DownloadFileTaskAsync(new Uri(url), staged);
                using (token.Register(client.CancelAsync))
                    await download.ConfigureAwait(false);
            }

            token.ThrowIfCancellationRequested();
            progress.Report(name + " 파일을 확인하고 있습니다.");
            if (!Matches(staged, hash))
                throw new InvalidDataException(name + " 파일이 손상되었습니다. 다시 시도해 주세요.");

            if (File.Exists(target)) File.Replace(staged, target, null);
            else File.Move(staged, target);
        }
        finally { if (File.Exists(staged)) File.Delete(staged); }
    }

    internal async Task<string> Prepare(IProgress<string> progress, CancellationToken token)
    {
        Directory.CreateDirectory(Root);
        var runtime = Path.Combine(Root, Build);
        if (!Directory.Exists(runtime))
        {
            var zip = Path.Combine(Root, Build + ".zip");
            var staging = Path.Combine(Root, Build + ".unpacking");
            if (Directory.Exists(staging)) Directory.Delete(staging, true);

            try
            {
                if (!File.Exists(zip) || !Matches(zip, ArchiveHash))
                    await Download("서버", ArchiveUrl, ArchiveHash, zip, progress, token);
                token.ThrowIfCancellationRequested();
                progress.Report("서버 압축을 풀고 있습니다.");
                ZipFile.ExtractToDirectory(zip, staging);
                Locate(staging);
                Directory.Move(staging, runtime);
            }
            finally { if (Directory.Exists(staging)) Directory.Delete(staging, true); }

            File.Delete(zip);
        }

        string executable = Locate(runtime);
        token.ThrowIfCancellationRequested();
        progress.Report("모델 파일을 확인하고 있습니다.");
        if (!File.Exists(Model) || !Matches(Model, ModelHash))
            await Download("영혼 모델", ModelUrl, ModelHash, Model, progress, token);

        return executable;
    }

    private static string Locate(string directory)
    {
        string exe = Directory.GetFiles(directory, "llama-server.exe", SearchOption.AllDirectories).SingleOrDefault();
        if (exe == null) throw new InvalidDataException("서버 실행 파일이 없습니다. 설치 폴더: " + directory);
        return exe;
    }
}
