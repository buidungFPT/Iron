#pragma once
#include "IDInventoryTypes.h"

struct FIDSupportDefinition
{
    EIDInventoryKind Kind;
    int32 Id;
    const TCHAR* Name;
    const TCHAR* Effect;
};
namespace IDInventoryCatalog
{
    // Original IronDawn content; not a reproduction of live WR balance.
    inline const TArray<FIDSupportDefinition>& Supports()
    {
        static const TArray<FIDSupportDefinition> Items = {
            {EIDInventoryKind::Pilot, 0, TEXT("Tân binh"), TEXT("Tăng sát thương, bền bỉ hoặc tốc độ")},
            {EIDInventoryKind::Pilot, 1, TEXT("Cựu binh"), TEXT("Tăng sát thương, bền bỉ hoặc tốc độ")},
            {EIDInventoryKind::Drone, 0, TEXT("Hồi phục"), TEXT("Tỷ lệ sửa chữa mỗi giây")},
            {EIDInventoryKind::Drone, 1, TEXT("Đột kích"), TEXT("Thưởng sát thương vũ khí")},
            {EIDInventoryKind::Mothership, 0, TEXT("Cảng trú"), TEXT("Sửa chữa quỹ đạo")},
            {EIDInventoryKind::Mothership, 1, TEXT("Thánh địa"), TEXT("Sửa chữa quỹ đạo")},
            {EIDInventoryKind::Turret, 0, TEXT("Cụm sửa chữa"), TEXT("Tăng sửa chữa quỹ đạo")},
            {EIDInventoryKind::Turret, 1, TEXT("Cụm tái tạo"), TEXT("Tăng sửa chữa quỹ đạo")}
        };
        return Items;
    }
}
