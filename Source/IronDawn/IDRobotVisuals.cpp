#include "IDRobotVisuals.h"

FTransform IDRobotVisuals::FitModel(const FBox& SourceBounds, int32 Frame, float FloorZ, float ExtraScale)
{
    const FRotator Rotation(0.f, -90.f, 0.f);
    const FBox Bounds = SourceBounds.TransformBy(FTransform(Rotation));
    const float Scale = (Frame == 3 ? 330.f : 260.f) * ExtraScale / FMath::Max(Bounds.GetSize().Z, 1.f);
    const FVector Center = Bounds.GetCenter();
    return FTransform(Rotation, FVector(-Center.X * Scale, -Center.Y * Scale, FloorZ - Bounds.Min.Z * Scale), FVector(Scale));
}

FVector IDRobotVisuals::HardpointOffset(int32 Index, int32 Count, int32 Frame)
{
    return FVector(62.f, (Index - (Count - 1) * .5f) * 65.f, Frame == 1 ? 20.f : 52.f);
}
