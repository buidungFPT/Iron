#include "IDWeaponCatalog.h"

namespace
{
struct FFamily
{
    const TCHAR* Name;
    EIDWeaponDelivery Delivery;
    EIDWeaponEffect Effect;
    float Damage, Range, Interval, Reload, Spread, Speed, Splash, Duration;
    int32 Magazine, Pellets;
};
const FFamily Families[] =
{
    {TEXT("Bastion"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::None, 105.f, 6500.f, 0.9f, 3.f, 1.f, 9500.f, 140.f, 0.f, 6, 1},
    {TEXT("Sunthread"), EIDWeaponDelivery::Beam, EIDWeaponEffect::None, 24.f, 8500.f, 0.18f, 2.4f, 0.2f, 0.f, 0.f, 0.f, 32, 1},
    {TEXT("Gravel Choir"), EIDWeaponDelivery::Hitscan, EIDWeaponEffect::None, 19.f, 2400.f, 0.85f, 2.8f, 8.f, 0.f, 0.f, 0.f, 7, 7},
    {TEXT("Copperstorm"), EIDWeaponDelivery::Hitscan, EIDWeaponEffect::None, 13.f, 4500.f, 0.075f, 4.f, 3.5f, 0.f, 0.f, 0.f, 90, 1},
    {TEXT("Iron Finch"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::None, 39.f, 6200.f, 0.25f, 3.2f, 1.5f, 12000.f, 60.f, 0.f, 24, 1},
    {TEXT("Linebreaker"), EIDWeaponDelivery::Hitscan, EIDWeaponEffect::ShieldBreak, 230.f, 10500.f, 2.4f, 3.8f, 0.15f, 0.f, 0.f, 1.5f, 3, 1},
    {TEXT("Stillwatch"), EIDWeaponDelivery::Hitscan, EIDWeaponEffect::None, 290.f, 12000.f, 3.2f, 4.f, 0.05f, 0.f, 0.f, 0.f, 2, 1},
    {TEXT("Dawnbeat"), EIDWeaponDelivery::Hitscan, EIDWeaponEffect::Disrupt, 38.f, 7000.f, 0.3f, 2.6f, 0.6f, 0.f, 0.f, 0.8f, 18, 1},
    {TEXT("Violet Anvil"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::None, 148.f, 5200.f, 1.2f, 3.6f, 1.4f, 4200.f, 280.f, 0.f, 5, 1},
    {TEXT("Storm Reed"), EIDWeaponDelivery::Beam, EIDWeaponEffect::EMP, 22.f, 3300.f, 0.22f, 3.f, 0.4f, 0.f, 0.f, 1.1f, 24, 1},
    {TEXT("Forklight"), EIDWeaponDelivery::Chain, EIDWeaponEffect::None, 48.f, 3800.f, 0.6f, 3.f, 1.f, 0.f, 0.f, 0.f, 12, 1},
    {TEXT("Cinder Loom"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::Burn, 14.f, 2000.f, 0.14f, 3.f, 5.f, 2400.f, 170.f, 2.5f, 40, 1},
    {TEXT("Winterglass"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::Freeze, 37.f, 4500.f, 0.45f, 3.2f, 2.f, 5000.f, 160.f, 2.f, 14, 1},
    {TEXT("Verdigris"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::Corrosion, 31.f, 5100.f, 0.4f, 3.5f, 1.8f, 5200.f, 140.f, 3.f, 16, 1},
    {TEXT("Red Comet"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::None, 76.f, 7400.f, 0.5f, 4.f, 2.8f, 6000.f, 260.f, 0.f, 10, 1},
    {TEXT("Wayfinder"), EIDWeaponDelivery::Guided, EIDWeaponEffect::None, 112.f, 8500.f, 1.1f, 4.4f, 1.f, 3800.f, 190.f, 0.f, 6, 1},
    {TEXT("Highwater"), EIDWeaponDelivery::Artillery, EIDWeaponEffect::None, 185.f, 10000.f, 2.2f, 4.5f, 3.f, 5000.f, 480.f, 0.f, 4, 1},
    {TEXT("Starbur"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::None, 22.f, 4200.f, 1.f, 3.4f, 6.f, 8000.f, 200.f, 0.f, 8, 6},
    {TEXT("Hollow Bell"), EIDWeaponDelivery::Hitscan, EIDWeaponEffect::Disrupt, 34.f, 2900.f, 0.95f, 3.f, 5.f, 0.f, 0.f, 1.4f, 8, 4},
    {TEXT("Quietus Coil"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::EMP, 65.f, 5500.f, 1.4f, 3.7f, 1.f, 6500.f, 300.f, 2.f, 6, 1},
    {TEXT("Dusk Mantle"), EIDWeaponDelivery::Beam, EIDWeaponEffect::Suppression, 28.f, 6500.f, 0.35f, 3.1f, 0.5f, 0.f, 0.f, 2.f, 18, 1},
    {TEXT("Briar Net"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::Root, 58.f, 4800.f, 1.6f, 3.8f, 2.f, 4400.f, 210.f, 1.2f, 5, 1},
    {TEXT("Aegis Needle"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::ShieldBreak, 87.f, 7800.f, 0.85f, 3.3f, 0.4f, 14000.f, 0.f, 2.4f, 8, 1},
    {TEXT("Blood Amber"), EIDWeaponDelivery::Beam, EIDWeaponEffect::Drain, 27.f, 3100.f, 0.3f, 3.6f, 0.7f, 0.f, 0.f, 1.f, 20, 1},
    {TEXT("Anchor Thorn"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::Root, 166.f, 3600.f, 2.3f, 4.2f, 0.8f, 11000.f, 0.f, 0.8f, 3, 1},
    {TEXT("Kiln Lance"), EIDWeaponDelivery::Beam, EIDWeaponEffect::Burn, 62.f, 5700.f, 0.7f, 3.8f, 0.3f, 0.f, 0.f, 3.5f, 10, 1},
    {TEXT("Deepwell"), EIDWeaponDelivery::Artillery, EIDWeaponEffect::Gravity, 96.f, 6800.f, 1.7f, 4.f, 2.f, 3800.f, 420.f, 2.3f, 5, 1},
    {TEXT("Rivet Bloom"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::Corrosion, 24.f, 3400.f, 1.05f, 3.4f, 7.f, 9000.f, 75.f, 1.3f, 7, 5},
    {TEXT("Null Petal"), EIDWeaponDelivery::Guided, EIDWeaponEffect::Disrupt, 70.f, 7200.f, 1.f, 3.9f, 1.6f, 4600.f, 240.f, 2.5f, 7, 1},
    {TEXT("Quickforge"), EIDWeaponDelivery::Projectile, EIDWeaponEffect::None, 49.f, 8200.f, 0.32f, 4.3f, 0.7f, 15000.f, 0.f, 0.f, 22, 1},
};
static_assert(UE_ARRAY_COUNT(Families) == IDWeaponCatalog::FamilyCount, "Family table must match stable IDs");
}

const TArray<FIDWeaponDefinition>& IDWeaponCatalog::All()
{
    static const TArray<FIDWeaponDefinition> Definitions = []
    {
        TArray<FIDWeaponDefinition> Result;
        Result.Reserve(300);
        const TCHAR* MountNames[] = {TEXT("Light"), TEXT("Medium"), TEXT("Heavy"), TEXT("Beta"), TEXT("Alpha")};
        const float DamageScale[] = {.72f, 1.f, 1.32f, 1.65f, 2.15f};
        const float RangeScale[] = {.85f, 1.f, 1.08f, 1.12f, 1.2f};
        for (int32 Tier = 0; Tier < 2; ++Tier)
        {
            for (int32 Mount = 0; Mount < 5; ++Mount)
            {
                for (int32 Family = 0; Family < FamilyCount; ++Family)
                {
                    const FFamily& Base = Families[Family];
                    FIDWeaponDefinition D;
                    D.Id = Tier * 150 + Mount * FamilyCount + Family;
                    D.Family = Family;
                    D.Mount = static_cast<EIDWeaponMount>(Mount);
                    D.bOverdrive = Tier != 0;
                    D.Name = FString::Printf(TEXT("%s %s%s"), MountNames[Mount], Base.Name, Tier ? TEXT(" Overdrive") : TEXT(""));
                    D.Delivery = Base.Delivery;
                    D.Effect = Base.Effect;
                    D.DamageKind = Base.Splash > 0.f ? EIDCombatDamageKind::Explosive :
                        Base.Delivery == EIDWeaponDelivery::Beam ? EIDCombatDamageKind::Energy : EIDCombatDamageKind::Kinetic;
                    // Overdrive trades reach, accuracy and reload downtime for burst damage.
                    D.Damage = Base.Damage * DamageScale[Mount] * (Tier ? 1.2f : 1.f);
                    D.Range = Base.Range * RangeScale[Mount] * (Tier ? .92f : 1.f);
                    D.Interval = Base.Interval * (Tier ? .9f : 1.f);
                    D.Reload = Base.Reload * (Tier ? 1.4f : 1.f);
                    D.SpreadDegrees = Base.Spread * (Tier ? 1.2f : 1.f);
                    D.ProjectileSpeed = Base.Speed;
                    D.SplashRadius = Base.Splash;
                    D.EffectDuration = Base.Duration;
                    if (D.Effect == EIDWeaponEffect::Freeze || D.Effect == EIDWeaponEffect::EMP ||
                        D.Effect == EIDWeaponEffect::Root || D.Effect == EIDWeaponEffect::Suppression) D.EffectBuildup = 25.f;
                    D.Magazine = Base.Magazine;
                    D.Pellets = Base.Pellets;
                    D.Color = FLinearColor::MakeFromHSV8(static_cast<uint8>((Family * 41) % 256), Tier ? 150 : 220, 255);
                    D.MeshPath = FString::Printf(TEXT("/Game/Weapons/Original/SM_W%03d.SM_W%03d"), D.Id, D.Id);
                    Result.Add(MoveTemp(D));
                }
            }
        }
        return Result;
    }();
    return Definitions;
}

bool IDWeaponCatalog::IsValid(int32 Id) { return Id >= 0 && Id < 300; }
int32 IDWeaponCatalog::Default(bool bTitan) { return bTitan ? 90 : 30; }
const FIDWeaponDefinition& IDWeaponCatalog::Get(int32 Id)
{
    return All()[IsValid(Id) ? Id : Default(false)];
}
bool IDWeaponCatalog::CanEquip(int32 Id, bool bTitan)
{
    return IsValid(Id) && ((static_cast<uint8>(Get(Id).Mount) >= 3) == bTitan);
}
int32 IDWeaponCatalog::Next(int32 Id, bool bTitan)
{
    if (!CanEquip(Id, bTitan)) return Default(bTitan);
    for (int32 Offset = 1; Offset <= 300; ++Offset)
    {
        const int32 Candidate = (Id + Offset) % 300;
        if (CanEquip(Candidate, bTitan)) return Candidate;
    }
    return Default(bTitan);
}

FString IDWeaponCatalog::DisplayName(int32 WeaponId)
{
    static const TCHAR* VN[] = { TEXT("Thành Lũy"), TEXT("Tơ Nắng"), TEXT("Dàn Đá"), TEXT("Bão Đồng"), TEXT("Sẻ Sắt"), TEXT("Phá Tuyến"), TEXT("Canh Lặng"), TEXT("Nhịp Bình Minh"), TEXT("Đe Tím"), TEXT("Sậy Giông"), TEXT("Đèn Chĩa"), TEXT("Khung Than"), TEXT("Kính Đông"), TEXT("Đồng Xanh"), TEXT("Sao Đỏ"), TEXT("Dẫn Lộ"), TEXT("Nước Cao"), TEXT("Sao Nổ"), TEXT("Chuông Rỗng"), TEXT("Cuộn Tịch Diệt"), TEXT("Áo Choàng Chạng Vạng"), TEXT("Lưới Gai"), TEXT("Kim Hộ Vệ"), TEXT("Hổ Phách Máu"), TEXT("Gai Neo"), TEXT("Giáo Lò"), TEXT("Giếng Sâu"), TEXT("Nở Đinh Tán"), TEXT("Cánh Hoa Rỗng"), TEXT("Lò Nhanh") };
    if (!IsValid(WeaponId)) return FString();
    const FIDWeaponDefinition& D = Get(WeaponId);
    const TCHAR* Mount = D.Mount == EIDWeaponMount::Light ? TEXT("Nhẹ") : D.Mount == EIDWeaponMount::Medium ? TEXT("Trung") : D.Mount == EIDWeaponMount::Heavy ? TEXT("Nặng") : D.Mount == EIDWeaponMount::Beta ? TEXT("Phụ") : TEXT("Chính");
    return FString::Printf(TEXT("%s %s%s"), VN[D.Family], Mount, D.bOverdrive ? TEXT(" Cường Kích") : TEXT(""));
}
