namespace Wind;

sealed partial class Workspace
{
    internal static readonly string[] TerrainNames=
        ["가도","평지","황무지","초원","삼림","습지","산","고산","단애","여울","강","호수","성","요새","다리",
            "도하구","암석"];
    static readonly string[] Places=["농촌","시장","성문","둔영","공방"];
    static readonly string[] Abilities=["통솔","무력","지력","정치","매력"];
    static readonly int[] Sizes=
        [65,104,10,8,10,29,25,29,13,14,29,5,10,21,36,52,24,4,8,68,7,24,2,20,22,6,9,32,73,43,10,32,7,20,6,25,9,55,30,46,
            14,5,8,16,133,11,45,32,18,50,6,17,6,51,15,44,6];

    // Korean data_msg, ZP1 chunks. Use the local dictionary only for display.
    internal static string[] Names(string root){
        var b=File.ReadAllBytes(Path.Combine(root,"0001_PK_KR","data_msg.bin"));
        int total=I(b,4),chunk=I(b,8),count=I(b,12);
        Require(I(b,0)==0x31707a && total is >0
            and <=134217728 && chunk>0 && count==(total-1)/chunk+1 && count<=(b.Length-16)/4,"ZP1 헤더 오류");
        var raw=new byte[total];
        int pos=(16+4*count+2047)&~2047;

        for(int k=0;k<count;k++){
            int n=I(b,pos);
            Require(n==I(b,16+k*4)-4,"ZP1 블록 길이 오류");
            Inflate(b.AsSpan(pos+4,n),Math.Min(chunk,total-k*chunk)).CopyTo(raw,k*chunk);
            pos=(pos+4+n+127)&~127;
        }

        int parent=I(raw,4),group=parent+I(raw,parent+4),table=group+I(raw,group+16);
        var names=new string[U(raw,group+8)];

        for(int i=0;i<names.Length;i++){
            int start=table+I(raw,table+4*i);
            int end=i+1==names.Length?group+I(raw,parent+8):table+I(raw,table+4*(i+1));
            names[i]=Encoding.Unicode.GetString(raw,start,end-start).Split('\0')[0];
        }

        return names;
    }

    internal static int[] FixedOffsets(byte[] b){
        var offsets=new int[58];
        int pos=0;

        for(int i=1;i<=57;i++){
            int count=I(b,pos+4);
            Require(I(b,pos)==Math.Max(0,i-2) && count>=0 && count<=(b.Length-pos-8)/Sizes[i-1],
                "PK 고정 표 경계 오류 · "+i);
            offsets[i]=pos+8;
            pos+=8+count*Sizes[i-1];
        }

        Require(pos==b.Length-4 && I(b,pos)==56,"원작 데이터 버전이 다릅니다.");
        return offsets;
    }

    void ReadFixed(string path){
        var doc=Add(path);
        var b=Payload(doc,false);
        var offsets=FixedOffsets(b);
        Root=Path.GetFullPath(Path.Combine(Path.GetDirectoryName(doc.Path)!,".."));
        string[] names=[];
        try{names=Names(Root);}catch(Exception e){Notes.Add("한국어 이름 대신 번호 사용 · "+e.Message);}

        string Name(int id)=>id>=0 && id<names.Length?names[id]:"";
        int Count(int t)=>I(b,offsets[t]-4);
        int At(int t,int row)=>offsets[t]+row*Sizes[t-1];

        for(int i=1;i<Count(1);i++){
            int a=At(1,i);
            officers[U(b,a)]=Name(U(b,a+2))+Name(U(b,a+4));
            if(U(b,a)>0)faces[U(b,a)]=U(b,a+8);
        }

        for(int i=1;i<Count(6);i++){
            int a=At(6,i);
            cityNames.TryAdd(b[a],Name(9026+U(b,a+1)));
        }

        void Rows(int table,string title,Action<int,Action<string,int,int,int,int>> action){
            var sheet=doc.Add(title,"원작 밸런스");
            for(int i=1;i<Count(table);i++){
                int p=At(table,i);
                string label=table switch{
                    1=>Officer(U(b,p)),
                    22=>$"{i:D3}  "+Name(9253+U(b,p+2)),
                    39=>$"{i:D2}  "+Name(19276+b[p+1]),
                    54=>$"{i:D3}  "+(U(b,p+2)<=300?Name(21761+U(b,p+2)):"보주"),
                    7=>$"도시 특성 {i:D2}",
                    55=>$"{i:D3}  "+Name(21004+b[p+1]),
                    8=>$"{i:D2}  "+(i<=50?Places[(i-1)/10]+" · ":"")+Name(18871+b[p+1]),
                    2=>$"{i:D2}  "+Name(10856+U(b,p+1)),
                    38=>$"{i:D2}  "+Name(12694+U(b,p+1)),
                    _=>$"{title} {i:D2}"};

                action(p,(name,delta,width,max,min)=>Number(sheet,b,label,name,p+delta,width,max,min,table==8?5:0));
            }
        }

        Rows(39,"병종·이동 비용",(p,add)=>{
            if(b[p+11]==0 || b[p+12]==0)return;

            add("편제금 (100명당)",7,1,100,0);
            add("공격",11,1,200,1);
            add("방어",12,1,200,1);
            var terrain=TerrainNames;
            for(int j=0;j<terrain.Length;j++)
                if(b[p+13+j] is >0 and <255)
                    add(terrain[j]+" 이동 비용",13+j,1,100,1);
        });
        Rows(7,"도시 내정 상한",(p,add)=>{
            string[] sizes=["소도시","중도시","대도시"],stats=["개발","상업","방어"];
            if(U(b,p+1)==0)return;
            for(int k=0;k<3;k++)for(int n=0;n<3;n++)
                add(sizes[n]+" "+stats[k],1+6*k+2*n,2,9999,1);
        });
        Rows(16,"세력 시작 기술",(p,add)=>{
            string[] lines=["보병","기병","궁병","병기","수군"];
            int[] limits=[3,3,3,4,3];
            for(int k=0;k<5;k++)add(lines[k]+" 기술",3+k,1,limits[k],0);
        });
        Rows(1,"무장 기본값",(p,add)=>{
            if(U(b,p)==0 || b.AsSpan(p+18,5).IndexOfAnyExcept((byte)0)<0)return;
            for(int j=0;j<5;j++)add(Abilities[j],18+j,1,100,1);
            add("상성",34,1,149,0);
        });
        Rows(55,"관직",(p,add)=>{
            if(b[p+1]==0)return;
            for(int j=0;j<4;j++)add(Abilities[j]+" 보정",6+j,1,20,0);
            add("지휘 병사수",4,2,20000,0);
        });

        // 게임은 행동력을 두 칸(+5, +10) 중 하나에서 읽으며 원본은 두 값이 모두 같다.
        Rows(8,"행동력",(p,add)=>{
            // 72번과 83번은 이름이 없는 예비 행동이다.
            if(b[p+5]>0 && b[p] is not (72 or 83))add("행동력",5,1,200,1);
        });
        Rows(2,"전법",(p,add)=>{
            if(b[p] is 0 or >35)return;

            add("필요 전의",7,1,100,1);
            (string name,int max,int min)=b[p] switch{
                26 or 27=>("전의 상승",100,1),
                28=>("전의 저하",-1,-100),
                29=>("병사 회복",20000,1),
                30=>("책략 게이지 상승",9999,1),
                31 or 32=>("지속 일수",10,1),
                _=>("위력",999,1)};

            for(int k=0;k<3;k++)add($"{k+1}단계 {name}",15+29*k,2,max,min);
        });
        Rows(38,"특기",(p,add)=>{
            if(U(b,p+6)==0)return;
            // 허보와 공작은 성공률과 효과량을 함께 올린다.
            bool pair=b[p] is 8 or 9;

            for(int k=0;k<3;k++){
                add($"{k+1}단계 {(pair?"성공률":b[p]==24?"병사수":"효과량")}",8+16*k,2,b[p]==24?20000:200,0);
                if(pair)add($"{k+1}단계 효과량",10+16*k,2,200,0);
            }
        });
        Rows(22,"명품 보정",(p,add)=>{
            if(b[p+10] is >0 and <=3)add("특기 레벨 보정",10,1,3,0);
            if(b[p+13] is >0 and <=10)add("능력 보정값",13,1,20,0);
        });
        Rows(54,"보주 해방 비용",(p,add)=>{
            if(U(b,p+30) is >=100 and <=1500 && U(b,p+2)<=300)
                add("해방 비용",30,2,9999,1);
        });
    }
}
