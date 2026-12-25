using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;

namespace S8.Scripting;

public static class ShaderBytecode
{
    public static byte[] Load(string sourcePath, string entryPoint, string profile, string cacheDirectory)
    {
        byte[] source = File.ReadAllBytes(sourcePath);
        using var hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
        hash.AppendData(Encoding.UTF8.GetBytes($"d3dcompiler_47:32768:{entryPoint}:{profile}\0"));
        hash.AppendData(source);

        string cachePath = Path.Combine(cacheDirectory, Convert.ToHexString(hash.GetHashAndReset()) + ".cso");
        if (File.Exists(cachePath))
            return File.ReadAllBytes(cachePath);

        int result = D3DCompile(source, (nuint)source.Length, sourcePath, 0, 0, entryPoint, profile, 32768, 0,
            out nint code, out nint errors);
        try
        {
            if (result < 0)
            {
                var diagnostics = errors == 0 ? null : Marshal.PtrToStringAnsi(Buffer(errors));
                throw new InvalidDataException(diagnostics ?? sourcePath);
            }

            byte[] bytecode = new byte[checked((int)BlobSize(code))];
            Marshal.Copy(Buffer(code), bytecode, 0, bytecode.Length);
            Directory.CreateDirectory(cacheDirectory);
            string temporaryPath = cachePath + "." + Guid.NewGuid().ToString("N");
            File.WriteAllBytes(temporaryPath, bytecode);
            File.Move(temporaryPath, cachePath, overwrite: true);

            return bytecode;
        }
        finally
        {
            if (code != 0)
                Marshal.Release(code);
            if (errors != 0)
                Marshal.Release(errors);
        }
    }

    private static unsafe nint Buffer(nint blob) =>
        ((delegate* unmanaged[Stdcall]<nint, nint>)(*(nint**)blob)[3])(blob);

    private static unsafe nuint BlobSize(nint blob) =>
        ((delegate* unmanaged[Stdcall]<nint, nuint>)(*(nint**)blob)[4])(blob);

    [DllImport("d3dcompiler_47.dll", ExactSpelling = true, CharSet = CharSet.Ansi)]
    private static extern int D3DCompile(byte[] source, nuint size, string name, nint defines, nint include,
        string entryPoint, string profile, uint flags, uint effectFlags, out nint code, out nint errors);
}
