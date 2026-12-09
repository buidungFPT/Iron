#pragma once
#include "CoreMinimal.h"

/** Pure camera math shared by Hangar Slate input and the paused-world camera. */
struct IRONDAWN_API FIDHangarOrbit
{
    float Yaw=0.f;
    float Pitch=10.f;
    float Distance=1400.f;
};

struct IRONDAWN_API FIDHangarCamera
{
    static FTransform OrbitTransform(const FVector& Pivot, const FIDHangarOrbit& Orbit);
    static float ClampOverviewYaw(float Degrees);
    static float WrapYaw(float Degrees);
    static float ClampPitch(float Degrees);
    static float ClampDistance(float Centimeters);
    static FIDHangarOrbit ApplyDrag(const FIDHangarOrbit& Current, FVector2D Drag, float Sensitivity=1.f);
    static FIDHangarOrbit ApplyInertia(const FIDHangarOrbit& Current, FVector2D& Velocity, float DeltaSeconds, float Damping=7.f);
    static FIDHangarOrbit Zoom(const FIDHangarOrbit& Current, float WheelOrPinchDelta);
    static FTransform Blend(const FTransform& From, const FTransform& To, float Alpha);
};
