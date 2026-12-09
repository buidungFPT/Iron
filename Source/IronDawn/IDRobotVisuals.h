#pragma once
#include "CoreMinimal.h"

// Shared visual placement for combat robots and the hangar showroom.
namespace IDRobotVisuals
{
    constexpr float CapsuleHalfHeight = 140.f;
    // Fits source geometry upright (yaw -90), centred on XY with its lowest point at FloorZ.
    IRONDAWN_API FTransform FitModel(const FBox& SourceBounds, int32 Frame, float FloorZ, float ExtraScale = 1.f);
    // Weapon offset relative to the capsule centre.
    IRONDAWN_API FVector HardpointOffset(int32 Index, int32 Count, int32 Frame);
}
