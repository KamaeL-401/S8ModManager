using System.Runtime.InteropServices;

namespace Wind;

// 도시 모듈의 city_codec.h와 동일한 파일 형식. 기존 저장 편집 시에는 기존 형식을 유지한다.
static class CityCodec
{
    const int Header = 16, Limit = 64 * 1024 * 1024;
    const uint Lzms = 5;
    public static ReadOnlySpan<byte> Magic => "S8CITY02"u8;

    [DllImport("cabinet.dll")] static extern bool CreateCompressor(uint algorithm, nint allocator, out nint handle);
    [DllImport("cabinet.dll")] static extern bool CloseCompressor(nint handle);
    [DllImport("cabinet.dll")] static extern bool Compress(nint handle, byte[] src, nuint length,
        [Out] byte[] dst, nuint capacity, out nuint written);
    [DllImport("cabinet.dll")] static extern bool CreateDecompressor(uint algorithm, nint allocator, out nint handle);
    [DllImport("cabinet.dll")] static extern bool CloseDecompressor(nint handle);
    [DllImport("cabinet.dll")] static extern bool Decompress(nint handle, byte[] src, nuint length,
        [Out] byte[] dst, nuint capacity, out nuint written);

    static int Checksum(byte[] bytes)
    {
        uint a=1, b=0;
        foreach(byte value in bytes)
        {
            a=(a+value)%65521;
            b=(b+a)%65521;
        }

        return unchecked((int)((b<<16)|a));
    }

    public static byte[] Unpack(byte[] file)
    {
        Require(file.Length>Header,"압축된 도시 저장 파일이 잘렸습니다.");
        int size=I(file,8);
        Require(size>file.Length && size<=Limit,"도시 저장 파일의 복원 크기가 잘못되었습니다.");
        byte[] raw=new byte[size], body=file[Header..];
        Require(CreateDecompressor(Lzms,0,out var handle),"도시 저장 압축 해제를 준비할 수 없습니다.");

        bool ok=Decompress(handle,body,(nuint)body.Length,raw,(nuint)size,out var written);
        CloseDecompressor(handle);
        Require(ok && written==(nuint)size && Checksum(raw)==I(file,12),"압축된 도시 저장 파일이 손상되었습니다.");

        return raw;
    }

    public static byte[] Pack(byte[] raw)
    {
        byte[] body=new byte[raw.Length-Header];
        if(!CreateCompressor(Lzms,0,out var handle))return raw;

        bool ok=Compress(handle,raw,(nuint)raw.Length,body,(nuint)body.Length,out var written);
        CloseCompressor(handle);
        if(!ok || written>=(nuint)body.Length)return raw;

        byte[] file=new byte[Header+(int)written];
        Magic.CopyTo(file);
        Put(file,8,raw.Length);
        Put(file,12,Checksum(raw));
        body.AsSpan(0,(int)written).CopyTo(file.AsSpan(Header));

        return file;
    }
}
