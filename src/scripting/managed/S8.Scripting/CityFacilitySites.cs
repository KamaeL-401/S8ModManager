using System.Runtime.InteropServices;
using System.Text;

namespace S8.Scripting;

// 도시 화면 시설 한 자리의 명령 목록. Original 은 게임 그대로, Construction 은 원래 명령을 숨기고 「건설」 하나
// (Reason 이 있으면 흐리게 두고 마우스를 올리면 그 까닭), None 은 명령 없음.
public enum CityFacilityMenu : byte { Original, Construction, ConstructionDisabled, None, Operate, OperateDisabled }

// 시설 아이콘 한 벌(g1t 여덟 조각): 글자 보통·강조·흐림, 원판 보통·강조·흐림, 마우스 올림 빛 테두리 금빛·흰빛.
public sealed record CityFacilityIcon(string Key, IReadOnlyList<byte[]> Pieces);

// Facility 1 은 빈 판(도시 고유·새 시설 자리)이고, 자리가 있을 때만 도시 화면에 보인다. Icon 이 null 이면 게임 그림이다.
public readonly record struct CityFacilitySite(string? Icon, CityFacilityMenu Menu, string? Reason = null);

public sealed unsafe partial class GameWorld
{
    public const int CityFacilityIconPieces = 8;

    [StructLayout(LayoutKind.Sequential)]
    private struct NativeCityFacilityIcon
    {
        public byte* Key;
        public fixed ulong Pieces[CityFacilityIconPieces];
        public fixed uint Sizes[CityFacilityIconPieces];
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct NativeCityFacilitySite
    {
        public byte* Icon;
        public char* Reason;
        public byte Menu;
    }

    // 아이콘 한 벌을 등록한다(같은 열쇠는 처음 것이 남는다). 자리에서 열쇠로 쓴다.
    public bool SetCityFacilityIcon(CityFacilityIcon icon)
    {
        if (icon.Pieces.Count != CityFacilityIconPieces)
            throw new ArgumentException("pieces", nameof(icon));
        var handles = icon.Pieces.Select(piece => GCHandle.Alloc(piece, GCHandleType.Pinned)).ToArray();

        try
        {
            fixed (byte* key = Encoding.UTF8.GetBytes(icon.Key + '\0'))
            {
                var native = new NativeCityFacilityIcon { Key = key };
                for (int piece = 0; piece < CityFacilityIconPieces; ++piece)
                {
                    native.Pieces[piece] = (ulong)handles[piece].AddrOfPinnedObject();
                    native.Sizes[piece] = (uint)icon.Pieces[piece].Length;
                }

                return Native.Call(Operation.SetCityFacilityIcon, 0, 0, &native,
                    (uint)sizeof(NativeCityFacilityIcon)) == 1;
            }
        }
        finally
        {
            foreach (var handle in handles)
                handle.Free();
        }
    }

    // 도시 화면 시설 한 자리(facility 1 빈 판, 2~10 게임 시설). null 이면 그 자리를 지운다.
    // city 0 은 모든 도시의 기본 아이콘이다(Icon 만 쓰고 명령은 게임 그대로). 이때 facility 11 은 시설 9 가 여관인
    // 도시(자택이 아닌 도시)의 그림이다. 도시마다 놓은 자리가 앞선다.
    public bool SetCityFacilitySite(ushort city, byte facility, CityFacilitySite? site)
    {
        ulong target = (ulong)city << 8 | facility;
        if (site is not { } value)
            return Native.Call(Operation.SetCityFacilitySite, target, 0, null, 0) == 1;

        fixed (byte* icon = value.Icon is null ? null : Encoding.UTF8.GetBytes(value.Icon + '\0'))
        fixed (char* reason = value.Reason)
        {
            var native = new NativeCityFacilitySite { Icon = icon, Reason = reason, Menu = (byte)value.Menu };
            return Native.Call(Operation.SetCityFacilitySite, target, 0, &native,
                (uint)sizeof(NativeCityFacilitySite)) == 1;
        }
    }

    // 모든 자리를 지운다.
    public void ClearCityFacilitySites() => Native.Call(Operation.SetCityFacilitySite, 0, 0, null, 0);

    // 도시 시설의 내정 가산: 그 도시에서 value(개발·상업·치안·방어·기술)를 올리는 내정 실행의 오른 양에 percent% 를 더한다
    // (가산분은 내림, 값은 ceiling 을 넘지 않는다). 플레이어·AI 장수의 실행과 실행 창 예측이 같이 바뀐다. percent 0 은 끈다.
    public bool SetCityDomesticBonus(ushort city, CityValue value, int percent, long ceiling)
    {
        long kind = value switch
        {
            CityValue.Development => 3, CityValue.Commerce => 4, CityValue.PublicOrder => 5, CityValue.Technology => 6,
            CityValue.Defense => 7, _ => throw new ArgumentOutOfRangeException(nameof(value)),
        };

        return Native.Call(Operation.SetCityDomesticBonus, city,
            kind | (long)Math.Clamp(percent, 0, 100) << 8 | Math.Clamp(ceiling, 0, uint.MaxValue) << 16) == 0;
    }

    public void ClearCityDomesticBonuses() => Native.Call(Operation.SetCityDomesticBonus, 0, 0);

    // 도시 시설의 군사 가산. Recruit: 그 도시 장수의 징병으로 들어온 병사에 percent% 를 더한다(사병 배분 전, 도시 병사
    // 상한까지). CavalryCost·ShipCost: 부대장이 그 도시에 있는 부대의 원래 기병(5~8) 병종 몫·함선 몫 편제금을
    // percent% 깎는다. SiegeCost: 같은 부대의 공성 병기 몫을 깎는다. 표시와 실제 차감이 같이 바뀐다. percent 0 은 끈다.
    // DiplomacyGift: 그 도시가 수도인 세력이 외교 예물로 내는 금을 깎는다(받는 금·성사 판정은 그대로).
    // TavernReward: 그 도시에서 끝낸 게임 주점 의뢰의 금 보수를 늘린다.
    public bool SetCityMilitaryBonus(ushort city, CityMilitary kind, int percent) =>
        Native.Call(Operation.SetCityMilitaryBonus, city, (long)kind | (long)Math.Clamp(percent, 0, 100) << 8) == 0;

    public void ClearCityMilitaryBonuses() => Native.Call(Operation.SetCityMilitaryBonus, 0, 0);
}

public enum CityMilitary { Recruit, CavalryCost, ShipCost, SiegeCost, DiplomacyGift, TavernReward }
