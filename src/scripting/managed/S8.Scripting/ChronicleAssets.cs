namespace S8.Scripting;

/// <summary>Stock Korean PK event backgrounds. Open the background gallery to see the corresponding texture.</summary>
public sealed class ChronicleBackground
{
    private ChronicleBackground(ushort place, string name) => (Place, Name) = (place, name);
    internal ushort Place { get; }
    public string Name { get; }
    public string Texture => $"texture_stl_event_bg_{Place:D3}";

    public static ChronicleBackground ThroneHall { get; } = new(1, "옥좌 대전");
    public static ChronicleBackground RedHall { get; } = new(2, "붉은 대전");
    public static ChronicleBackground AudienceHall { get; } = new(3, "알현실");
    public static ChronicleBackground CurtainedHall { get; } = new(4, "휘장 대청");
    public static ChronicleBackground MoonWindow { get; } = new(5, "월창 방");
    public static ChronicleBackground Study { get; } = new(6, "서재");
    public static ChronicleBackground Bedchamber { get; } = new(7, "침실");
    public static ChronicleBackground Banquet { get; } = new(8, "연회장");
    public static ChronicleBackground WarCouncil { get; } = new(9, "군의");
    public static ChronicleBackground MountedTroops { get; } = new(10, "기마대");
    public static ChronicleBackground Tavern { get; } = new(11, "주점");
    public static ChronicleBackground Courtyard { get; } = new(12, "관청 뜰");
    public static ChronicleBackground Market { get; } = new(13, "장터");
    public static ChronicleBackground BambooGate { get; } = new(14, "대숲 문");
    public static ChronicleBackground PeachAltar { get; } = new(15, "복사꽃 제단");
    public static ChronicleBackground NightSky { get; } = new(16, "밤하늘");
    public static ChronicleBackground ForestPath { get; } = new(17, "숲길");
    public static ChronicleBackground Plain { get; } = new(18, "평원");
    public static ChronicleBackground MountainPass { get; } = new(19, "산길");
    public static ChronicleBackground Camp { get; } = new(20, "군영");
    public static ChronicleBackground CityGate { get; } = new(21, "성문");
    public static ChronicleBackground Siege { get; } = new(22, "공성전");
    public static ChronicleBackground BurningBattlefield { get; } = new(23, "불타는 전장");
    public static ChronicleBackground BattleStandards { get; } = new(24, "전장 군기");
    public static ChronicleBackground SpearRanks { get; } = new(25, "창병 대열");
    public static ChronicleBackground Fleet { get; } = new(26, "선단");
    public static ChronicleBackground Inferno { get; } = new(27, "화염");
    public static ChronicleBackground CommandTent { get; } = new(28, "지휘 막사");
    public static ChronicleBackground BluePavilion { get; } = new(29, "푸른 군막");
    public static ChronicleBackground CommandRoom { get; } = new(30, "작전실");
    public static ChronicleBackground Prison { get; } = new(31, "감옥");
    public static ChronicleBackground Farmland { get; } = new(32, "농경지");
    public static ChronicleBackground Cottage { get; } = new(33, "초가");
    public static ChronicleBackground TiledHouse { get; } = new(34, "기와집");
    public static ChronicleBackground GardenResidence { get; } = new(35, "정원 저택");
    public static ChronicleBackground WalledResidence { get; } = new(36, "담장 저택");
    public static ChronicleBackground Mansion { get; } = new(37, "대저택");
    public static ChronicleBackground RoyalPalace { get; } = new(38, "왕궁");
    public static ChronicleBackground ImperialPalace { get; } = new(39, "황궁");
    public static ChronicleBackground RedGate { get; } = new(40, "붉은 대문");
    public static ChronicleBackground LakesidePavilion { get; } = new(41, "연못 정자");
    public static ChronicleBackground RedCourtyard { get; } = new(42, "붉은 안뜰");
    public static ChronicleBackground MountainHut { get; } = new(43, "산촌 오두막");
    public static ChronicleBackground Stockade { get; } = new(44, "목책 마을");
    public static ChronicleBackground Watchtower { get; } = new(45, "망루");
    public static ChronicleBackground Warship { get; } = new(46, "전선");
    public static ChronicleBackground Ruins { get; } = new(47, "폐허");
    public static ChronicleBackground Caravan { get; } = new(48, "대상 야영지");
    public static ChronicleBackground Alley { get; } = new(49, "골목");
    public static ChronicleBackground LanternStreet { get; } = new(50, "등불 거리");
    public static ChronicleBackground Gathering { get; } = new(51, "회합");
    public static ChronicleBackground HallNight { get; } = new(52, "밤 대청");
    public static ChronicleBackground MoonlitRoom { get; } = new(53, "달빛 방");
    public static ChronicleBackground BedchamberNight { get; } = new(54, "밤 침실");
    public static ChronicleBackground CourtyardNight { get; } = new(55, "밤 관청");
    public static ChronicleBackground MarketDusk { get; } = new(56, "황혼 장터");
    public static ChronicleBackground ForestNight { get; } = new(57, "밤 숲길");
    public static ChronicleBackground PlainNight { get; } = new(58, "밤 평원");
    public static ChronicleBackground CampNight { get; } = new(59, "밤 군영");
    public static ChronicleBackground GateNight { get; } = new(60, "밤 성문");
    public static ChronicleBackground CottageNight { get; } = new(61, "밤 초가");
    public static ChronicleBackground Spring { get; } = new(62, "봄");
    public static ChronicleBackground Summer { get; } = new(63, "여름");
    public static ChronicleBackground Autumn { get; } = new(64, "가을");
    public static ChronicleBackground Winter { get; } = new(65, "겨울");
}

/// <summary>Music identified by the stock chronicle in which the cue is used.</summary>
public sealed class ChronicleMusic
{
    private ChronicleMusic(ushort cue, string source, uint streamKey) => (Cue, Source, StreamKey) = (cue, source, streamKey);
    internal ushort Cue { get; }
    public string Source { get; }
    /// <summary>Default Korean PK sound-bank entry, used by the offline preview.</summary>
    public uint StreamKey { get; }
    public static ChronicleMusic BorderBandits { get; } = new(20, "변두리의 도적 · XL 36", 0x23b36398);
    public static ChronicleMusic WaterMirror { get; } = new(21, "수경의 가르침 · XL 14", 0x17fcd4b7);
    public static ChronicleMusic BeautyScheme { get; } = new(22, "미녀연환계 · XL 359", 0x0c46c9f3);
    public static ChronicleMusic BanditHunt { get; } = new(23, "도적 토벌 · XL 39", 0x008fb6f5);
    public static ChronicleMusic JingConquest { get; } = new(24, "형초 제패 · XL 137", 0xf4d9ac31);
    public static ChronicleMusic MartialTraining { get; } = new(25, "무예를 더욱 연마하다 · XL 13", 0xe9231d50);
    public static ChronicleMusic Revenge { get; } = new(26, "복수 의뢰 · XL 85", 0xdd6c8e6f);
    public static ChronicleMusic WarriorFinale { get; } = new(33, "무예의 여인 · 결 · XL 318", 0x94d425f6);
}

public sealed class SceneActor
{
    private SceneActor(ushort id) => Id = id;
    internal ushort Id { get; }
    public static SceneActor Protagonist { get; } = new(EventTalk.Protagonist);
    public static SceneActor CivilOfficer { get; } = new(5014);
    public static SceneActor Soldier { get; } = new(5017);
    public static SceneActor SimaHui { get; } = new(5005);
    public static SceneActor FromOfficer(OfficerComponent officer) => new(officer.Id);
}
