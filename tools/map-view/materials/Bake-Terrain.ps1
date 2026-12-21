param([string]$Texconv = "$PSScriptRoot\..\..\..\out\issue42-bc7\texconv.exe")
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot\..\..\..").Path
$work = (New-Item -ItemType Directory -Path "$root\out\terrain-bake" -Force).FullName
$maps = @('seasons','surfaces','habitats')
foreach ($name in $maps) {
    & ffmpeg -loglevel error -y -i "$PSScriptRoot\$name.png" -vf scale=1254:1254 -pix_fmt rgb24 -f rawvideo "$work\$name.rgb"
    if ($LASTEXITCODE) { throw "$name 원화 읽기 실패" }
}

Add-Type -TypeDefinition @'
using System;
using System.IO;

public static class TerrainSheets {
    const int Size = 512;
    // 가로 세로로 95화소씩 겹쳐서 반대편으로 부드럽게 이어지도록 한다.
    static double Blend(int x) {
        double t = Math.Min(1, x/95.0);
        return t*t*(3-2*t);
    }
    static byte Pack(double v) => (byte)Math.Max(0, Math.Min(255, Math.Round(v)));
    static byte[] Tile(byte[] rgb, int q) {
        var tile = new byte[Size*Size*4];
        int start = 3*((10 + (q>>1)*627)*1254 + 10 + (q&1)*627);
        for (int y=0;y<Size;++y) for (int x=0;x<Size;++x) {
            double a=Blend(x), b=Blend(y);
            int i=start+3*(y*1254+x), j=i+(y<95 ? 3*Size*1254 : 0), dx=x<95 ? 3*Size : 0;
            int p=(y*Size+x)*4;
            for (int c=0;c<3;c++,i++,j++)
                tile[p+c]=Pack(b*(a*rgb[i]+(1-a)*rgb[i+dx])+(1-b)*(a*rgb[j]+(1-a)*rgb[j+dx]));
            tile[p+3]=255;
        }
        return tile;
    }
    static byte[] Reduce(byte[] a, int n) {
        byte[] b=new byte[n*n];
        for (int y=0;y<n/2;y++) for (int x=0;x<n/2;x++) for (int c=0;c<4;c++) {
            int i=(y*n+x)*8+c;
            b[(y*(n/2)+x)*4+c]=(byte)((a[i]+a[i+4]+a[i+4*n]+a[i+4*n+4]+2)/4);
        }
        return b;
    }
    // 각 축소 단계에서 다시 미분한다. 풀은 잎의 녹색, 돌과 흙은 명암의 비중이 높다.
    static byte[] Normals(byte[] a, int n, int layer) {
        var h=new double[n*n];
        var result=new byte[a.Length];
        double strength = new double[]{1.25,1.4,1.2,.95,1.9,1.55,2.4,1.15,1.15,1.45,1.2,2.0}[layer];
        bool leaf = layer<3 || (layer>=8 && layer<=10);
        for(int i=0;i<h.Length;i++) {
            double r=a[i*4],g=a[i*4+1],b=a[i*4+2];
            h[i]=(leaf ? .9*g+.10*r : .36*r+.47*g+.17*b)/255;
        }
        int m=n-1;
        for(int y=0;y<n;y++) for(int x=0;x<n;x++) {
            double u=0,v=0;
            for(int d=1;d<=4;d*=2) {
                u+=(h[y*n+((x-d)&m)]-h[y*n+((x+d)&m)])*strength/d;
                v+=(h[((y-d)&m)*n+x]-h[((y+d)&m)*n+x])*strength/d;
            }
            int p=(y*n+x)*4;
            double z=127.5/Math.Sqrt(1+u*u+v*v);
            result[p]=Pack(127.5+u*z);
            result[p+1]=Pack(127.5+v*z);
            result[p+2]=Pack(127.5+z);
            result[p+3]=255;
        }
        return result;
    }
    public static void Bake(string work, string[] maps) {
        int count=4*maps.Length;
        using (var stream=File.Create(Path.Combine(work,"terrain.dds")))
        using (var w=new BinaryWriter(stream)) {
            // DDS DX10, RGBA8 2차원 배열, 바탕색 다음에 같은 순서의 법선.
            foreach (int v in new int[]{0x20534444,124,0x2100f,Size,Size,Size*4,0,10}) w.Write(v);
            w.Write(new byte[44]);
            w.Write(32); w.Write(4); w.Write(0x30315844); w.Write(new byte[20]);
            w.Write(0x401008); w.Write(new byte[16]);
            w.Write(28); w.Write(3); w.Write(0); w.Write(count*2); w.Write(0);
            long first=w.BaseStream.Position;
            int bytes=4*(Size*Size*4-1)/3;
            for(int k=0;k<maps.Length;k++) {
                byte[] data=File.ReadAllBytes(Path.Combine(work,maps[k]+".rgb"));
                for(int q=0;q<4;q++) {
                    int layer=k*4+q, offset=0;
                    byte[] color=Tile(data,q);
                    for(int n=Size;n>=1;n/=2) {
                        var normal=Normals(color,n,layer);
                        if(n==Size) {
                            File.WriteAllBytes(Path.Combine(work,layer+".rgba"),color);
                            File.WriteAllBytes(Path.Combine(work,(count+layer)+".rgba"),normal);
                        }
                        stream.Position=first+layer*bytes+offset;
                        w.Write(color);
                        stream.Position+=count*bytes-color.Length;
                        w.Write(normal);
                        offset+=color.Length;
                        if(n>1) color=Reduce(color,n);
                    }
                }
            }
        }
    }
}
'@
[TerrainSheets]::Bake($work,$maps)
& $Texconv -y -f BC7_UNORM -dx10 -o "$root\src\scripting\managed\S8.Titles\assets" "$work\terrain.dds"
if ($LASTEXITCODE) { throw '지형 압축 실패' }
& ffmpeg -loglevel error -y -f image2 -pixel_format rgba -video_size 512x512 -vcodec rawvideo -i "$work\%d.rgba" -vf "scale=360:360,tile=4x6" -frames:v 1 "$work\materials.png"
if ($LASTEXITCODE) { throw '미리보기 실패' }