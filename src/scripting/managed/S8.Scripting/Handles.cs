namespace S8.Scripting;

// Plain value handles over the same native requests the components use, so the
// common edits read as properties: `officer.Gold += 100`. A handle carries the
// session it was taken in; after a load or a new game the native side rejects it
// (EngineCallException with StaleSession) instead of touching another record.
public readonly struct Officer : IEquatable<Officer>
{
    internal Officer(ushort id, ulong session)
    {
        Id = id;
        Session = session;
    }

    public ushort Id { get; }

    public ulong Session { get; }

    public int Leadership { get => Stat(OfficerStat.Leadership); set => SetStat(OfficerStat.Leadership, value); }
    public int Strength { get => Stat(OfficerStat.Strength); set => SetStat(OfficerStat.Strength, value); }
    public int Intelligence { get => Stat(OfficerStat.Intelligence); set => SetStat(OfficerStat.Intelligence, value); }
    public int Politics { get => Stat(OfficerStat.Politics); set => SetStat(OfficerStat.Politics, value); }
    public int Charm { get => Stat(OfficerStat.Charm); set => SetStat(OfficerStat.Charm, value); }

    public long Gold
    {
        get => checked((uint)Read(EntityValueKind.Gold));
        set => Write(EntityValueKind.Gold, 0, Clamp(value, uint.MaxValue));
    }

    public int ActionPoints
    {
        get => checked((byte)Read(EntityValueKind.ActionPoints));
        set => Write(EntityValueKind.ActionPoints, 0, Clamp(value, byte.MaxValue));
    }

    // 전략P 0..15: the council commands this officer may still give this quarter. The game takes one per command.
    public int StrategyPoints
    {
        get => checked((byte)Read(EntityValueKind.StrategyPoints));
        set => Write(EntityValueKind.StrategyPoints, 0, Clamp(value, 15));
    }

    // 특권: the protagonist's privileges. Only the protagonist has them; any other officer is an invalid binding.
    public int Privileges => checked((byte)Read(EntityValueKind.Privileges));

    // 상주 0..4: the protagonist's petitions left this council. Only the protagonist has them. Setting it to 0
    // also leaves the 상주 tab.
    public int Petitions
    {
        get => checked((byte)Read(EntityValueKind.Petitions));
        set => Write(EntityValueKind.Petitions, 0, Clamp(value, 4));
    }

    // Whether the council's 상주 tab is on: the game then takes a petition per command instead of 전략P.
    public bool IsPetitioning => Read(EntityValueKind.Petitions, 1) != 0;

    // Spends one privilege the way the game does (count, usage counter and notices).
    public void SpendPrivilege() => Write(EntityValueKind.Privileges, 0, Privileges - 1);

    // 충성 0..100. Lords and unaffiliated officers read 0. Read only: the game recalculates
    // loyalty and overwrites any direct write; lower it with LoyaltyPenalty instead.
    public int Loyalty => checked((byte)Read(EntityValueKind.Loyalty));

    // Taken off the game's loyalty calculation until set back to 0. Not saved by the game and
    // cleared when another save loads: a mod restores its own penalties each session.
    public int LoyaltyPenalty
    {
        get => checked((byte)Read(EntityValueKind.LoyaltyPenalty));
        set => Write(EntityValueKind.LoyaltyPenalty, 0, Clamp(value, 100));
    }

    // Puts back a penalty the mod saved, after a save loads. Unlike the setter it leaves loyalty as it
    // is: the game saved loyalty with the penalty already taken off, so taking it off again would
    // lower loyalty once more on every load.
    public void RestoreLoyaltyPenalty(int value) => Write(EntityValueKind.LoyaltyPenalty, 1, Clamp(value, 100));

    public bool IsFemale => Read(EntityValueKind.Sex) != 0;

    // 친밀 -30..100 toward another officer. The game clamps a write to that range.
    public int Intimacy(Officer other) => checked((int)Read(EntityValueKind.Intimacy, other.Id)) - 30;

    public void SetIntimacy(Officer other, int value) =>
        Write(EntityValueKind.Intimacy, other.Id, Math.Clamp(value, -30, 100) + 30);

    public IntimacyStage Stage(Officer other) => Intimacy(other) switch
    {
        <= -30 => IntimacyStage.Hatred,
        < 0 => IntimacyStage.Disregard,
        0 => IntimacyStage.Unknown,
        < 15 => IntimacyStage.Acquainted,
        < 45 => IntimacyStage.Favor,
        < 100 => IntimacyStage.Trust,
        _ => IntimacyStage.Devotion
    };

    public OfficerRelation Relation(Officer other) =>
        (OfficerRelation)checked((byte)Read(EntityValueKind.Relation, other.Id));

    public int RelationCount(OfficerRelation kind) => checked((int)Read(EntityValueKind.RelationCount, (uint)kind));

    // Spouses a man may still take (3 in all) or a woman (1), and sworn siblings besides oneself (3).
    public int FreeRelationSlots(OfficerRelation kind) => kind switch
    {
        OfficerRelation.Spouse => (IsFemale ? 1 : 3) - RelationCount(kind),
        OfficerRelation.SwornSibling => 3 - RelationCount(kind),
        _ => throw new ArgumentOutOfRangeException(nameof(kind))
    };

    // Bonds the two as spouses or sworn siblings through the game's own routine. Without `presented` it only
    // changes the records; with it the game shows its own notice and scene, which waits, so only inside the
    // game's logic thread (a menu action or OnUiClosed).
    // Refused (false) when they already share a relation, a spouse pair is of one sex, a slot is full, or
    // both already belong to different sworn groups. A new sworn sibling joins the existing group's eldest.
    public bool Bond(Officer other, OfficerRelation kind, bool presented = false)
    {
        if (kind is not (OfficerRelation.Spouse or OfficerRelation.SwornSibling))
            throw new ArgumentOutOfRangeException(nameof(kind));
        Write(EntityValueKind.Relation, other.Id, (long)kind | (presented ? 0x100 : 0));
        return Relation(other) == kind;
    }

    public int InspectionCost(byte actionId) => checked((int)Read(EntityValueKind.InspectionCost, actionId));

    public int CivilFame { get => Fame(OfficerFame.Civil); set => SetFame(OfficerFame.Civil, value); }
    public int MartialFame { get => Fame(OfficerFame.Martial); set => SetFame(OfficerFame.Martial, value); }
    public int Infamy { get => Fame(OfficerFame.Infamy); set => SetFame(OfficerFame.Infamy, value); }

    private byte Stat(OfficerStat stat) => checked((byte)Read(EntityValueKind.Stat, (uint)stat));
    private void SetStat(OfficerStat stat, int value) =>
        Write(EntityValueKind.Stat, (uint)stat, Clamp(value, byte.MaxValue));
    private ushort Fame(OfficerFame kind) => checked((ushort)Read(EntityValueKind.Fame, (uint)kind));
    private void SetFame(OfficerFame kind, int value) =>
        Write(EntityValueKind.Fame, (uint)kind, Clamp(value, ushort.MaxValue));

    private static long Clamp(long value, long max) => ValueRange.Clamp(value, max);

    private long Read(EntityValueKind kind, uint index = 0) =>
        EntityData.Call(Operation.ReadEntityValue, Id, Session, kind, index);

    private void Write(EntityValueKind kind, uint index, long value) =>
        EntityData.Call(Operation.SetEntityValue, Id, Session, kind, index, value);

    public bool Equals(Officer other) => Id == other.Id && Session == other.Session;
    public override bool Equals(object? obj) => obj is Officer other && Equals(other);
    public override int GetHashCode() => HashCode.Combine(Id, Session);
    public static bool operator ==(Officer left, Officer right) => left.Equals(right);
    public static bool operator !=(Officer left, Officer right) => !left.Equals(right);
    public override string ToString() => $"Officer {Id}";
}

public readonly struct City : IEquatable<City>
{
    internal City(ushort id, ulong session)
    {
        Id = id;
        Session = session;
    }

    public ushort Id { get; }

    public ulong Session { get; }

    public string Name => Native.ReadString(Operation.ReadCityName, Id, checked((long)Session));

    public long Gold { get => Get(CityValue.Gold); set => Set(CityValue.Gold, value); }
    public long Grain { get => Get(CityValue.Grain); set => Set(CityValue.Grain, value); }
    public long Troops { get => Get(CityValue.Troops); set => Set(CityValue.Troops, value); }
    public long Development { get => Get(CityValue.Development); set => Set(CityValue.Development, value); }
    public long Commerce { get => Get(CityValue.Commerce); set => Set(CityValue.Commerce, value); }
    public long Defense { get => Get(CityValue.Defense); set => Set(CityValue.Defense, value); }
    public long Technology { get => Get(CityValue.Technology); set => Set(CityValue.Technology, value); }
    public long Revolt { get => Get(CityValue.Revolt); set => Set(CityValue.Revolt, value); }
    // 치안, 0..100.
    public long PublicOrder { get => Get(CityValue.PublicOrder); set => Set(CityValue.PublicOrder, value); }
    // 풍작 (bumper harvest) this year: 1 or 0. The game rolls it in July.
    public long Harvest { get => Get(CityValue.Harvest); set => Set(CityValue.Harvest, value); }
    public long DevelopmentLimit { get => Get(CityValue.DevelopmentLimit);
        set => Set(CityValue.DevelopmentLimit, value); }
    public long CommerceLimit { get => Get(CityValue.CommerceLimit); set => Set(CityValue.CommerceLimit, value); }
    public long DefenseLimit { get => Get(CityValue.DefenseLimit); set => Set(CityValue.DefenseLimit, value); }
    public long TroopLimit { get => Get(CityValue.TroopLimit); set => Set(CityValue.TroopLimit, value); }
    public long Conscripts { get => Get(CityValue.Conscripts); set => Set(CityValue.Conscripts, value); }

    // No setter: the game's technology-limit setter has not been established.
    public long TechnologyLimit => Get(CityValue.TechnologyLimit);

    // The game's map links from this city (up to six), whoever owns them.
    public IReadOnlyList<ushort> AdjacentCityIds
    {
        get
        {
            var ids = new List<ushort>(6);
            for (uint link = 0; link < 6; ++link)
                if (EntityData.Call(Operation.ReadEntityValue, Id, Session, EntityValueKind.AdjacentCity,
                    link) is > 0 and var id)
                    ids.Add(checked((ushort)id));
            return ids;
        }
    }

    // 0..100: how friendly the force owning this city is toward another force (the 우호 column). 0 without an owner.
    public int ForceFriendship(byte forceId) => checked((int)EntityData.Call(Operation.ReadEntityValue,
        Id, Session, EntityValueKind.ForceFriendship, forceId));

    // 이 도시의 주인 세력이 도시 otherCityId 의 주인 세력과 한편인가(같은 세력·동맹·연합). 주인이 없으면 false.
    public bool AlliedWith(ushort otherCityId) => EntityData.Call(Operation.ReadEntityValue,
        Id, Session, EntityValueKind.Allied, otherCityId) == 1;

    // 이 도시의 시설 9 가 주인공의 자택이면 true, 여관이면 false(게임의 0x17ABB60).
    public bool IsProtagonistHome =>
        EntityData.Call(Operation.ReadEntityValue, Id, Session, EntityValueKind.IsHome, 0) == 1;

    public int DistrictSentiment(byte districtId) => checked((int)EntityData.Call(Operation.ReadEntityValue,
        Id, Session, EntityValueKind.DistrictSentiment, districtId));

    public void SetDistrictSentiment(byte districtId, int value) => EntityData.Call(Operation.SetEntityValue,
        Id, Session, EntityValueKind.DistrictSentiment, districtId, ValueRange.Clamp(value, 100));

    private uint Get(CityValue field) => checked((uint)EntityData.Call(Operation.ReadEntityValue,
        Id, Session, EntityValueKind.City, (uint)field));

    private void Set(CityValue field, long value) => EntityData.Call(Operation.SetEntityValue,
        Id, Session, EntityValueKind.City, (uint)field, ValueRange.Clamp(value, uint.MaxValue));

    public bool Equals(City other) => Id == other.Id && Session == other.Session;
    public override bool Equals(object? obj) => obj is City other && Equals(other);
    public override int GetHashCode() => HashCode.Combine(Id, Session);
    public static bool operator ==(City left, City right) => left.Equals(right);
    public static bool operator !=(City left, City right) => !left.Equals(right);
    public override string ToString() => $"City {Id}";
}

// Handle setters take a wider type so `officer.Strength += 10` reaches us as 260
// instead of wrapping to 4 in the caller; we clamp to the game field's width.
internal static class ValueRange
{
    public static long Clamp(long value, long max)
    {
        long clamped = Math.Clamp(value, 0, max);
        if (clamped != value)
            System.Diagnostics.Trace.WriteLine($"S8: value {value} clamped to {clamped} (field range 0~{max}).");
        return clamped;
    }
}

public sealed partial class GameWorld
{
    // Resolves the officer in the current session; throws if it does not exist.
    public Officer Officer(ushort id) =>
        new(GetOfficer(id).GetComponent<OfficerComponent>()!.Id, SessionId);

    public City City(ushort id) =>
        new(GetCity(id).GetComponent<CityComponent>()!.Id, SessionId);

    // The officer the player controls now.
    public Officer PlayerOfficer
    {
        get
        {
            var character = GetPlayer().Character.GetComponent<OfficerComponent>()!;
            return new(character.Id, SessionId);
        }
    }
}
