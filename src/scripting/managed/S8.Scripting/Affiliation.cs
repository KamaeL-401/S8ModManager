using System.Runtime.InteropServices;

namespace S8.Scripting;

// RoleId is the native role-data ID, not a byte extracted from its address.
// RankId comes from the separate rank-data reference. Current mission is unbound.
// TitleGrade is a lord's court title (1 emperor, 2 king); null for everyone else.
public readonly record struct OfficerAffiliation(
    byte RoleId, byte? RankId, byte? ForceId, ushort? LordId, byte? CityId, byte? TitleGrade = null);

// DistrictLeaderId: the commander of the corps (군단) this city belongs to.
public readonly record struct CityAffiliation(
    byte? ForceId, ushort? LordId, ushort? GovernorId, ulong? DistrictNumber, ushort? DistrictLeaderId = null)
{
    // Four-field shape from SDK 0.0.2/0.0.3, kept so mods built against it still bind at run time.
    public CityAffiliation(byte? ForceId, ushort? LordId, ushort? GovernorId, ulong? DistrictNumber)
        : this(ForceId, LordId, GovernorId, DistrictNumber, null) { }

    public void Deconstruct(out byte? ForceId, out ushort? LordId, out ushort? GovernorId, out ulong? DistrictNumber) =>
        (ForceId, LordId, GovernorId, DistrictNumber) =
        (this.ForceId, this.LordId, this.GovernorId, this.DistrictNumber);
}

[StructLayout(LayoutKind.Sequential)]
internal struct AffiliationRecord
{
    public ushort Entity, Lord, Governor;
    public byte Rank, Reserved;
    public byte Role, Force, City, Flags;
    public uint Padding;
    public ulong DistrictNumber;
}

public sealed unsafe class OfficerAffiliationComponent : OfficerDataComponent
{
    public OfficerAffiliation Read()
    {
        AffiliationRecord record;
        Native.Call(Operation.ReadOfficerAffiliation, Officer.Id, checked((long)Officer.Memory.Session),
            &record, (uint)sizeof(AffiliationRecord));

        return new(record.Role,
            (record.Flags & 32) != 0 ? record.Rank : null,
            (record.Flags & 1) != 0 ? record.Force : null,
            (record.Flags & 4) != 0 ? record.Lord : null,
            (record.Flags & 2) != 0 ? record.City : null,
            (record.Flags & 64) != 0 ? record.Reserved : null);
    }
}

public sealed unsafe class CityAffiliationComponent : Component
{
    private CityComponent city = null!;

    public override void OnEnable() => city = GameObject.GetComponent<CityComponent>()
        ?? throw new InvalidOperationException("This component requires a city GameObject.");

    public CityAffiliation Read() => Read(city.Id, city.Memory.Session);

    internal static CityAffiliation Read(ushort cityId, ulong sessionId)
    {
        AffiliationRecord record;
        Native.Call(Operation.ReadCityAffiliation, cityId, checked((long)sessionId),
            &record, (uint)sizeof(AffiliationRecord));

        return new(
            (record.Flags & 1) != 0 ? record.Force : null,
            (record.Flags & 4) != 0 ? record.Lord : null,
            (record.Flags & 8) != 0 ? record.Governor : null,
            (record.Flags & 16) != 0 ? record.DistrictNumber : null,
            (record.Flags & 128) != 0 ? (ushort)record.Padding : null);
    }
}
