#include "IDHangarCamera.h"

float FIDHangarCamera::WrapYaw(float Degrees){ return FMath::Fmod(Degrees+180.f,360.f)<0.f?FMath::Fmod(Degrees+180.f,360.f)+360.f-180.f:FMath::Fmod(Degrees+180.f,360.f)-180.f; }
float FIDHangarCamera::ClampPitch(float Degrees){ return FMath::Clamp(Degrees,-10.f,35.f); }
float FIDHangarCamera::ClampDistance(float Centimeters){ return FMath::Clamp(Centimeters,900.f,2200.f); }
FIDHangarOrbit FIDHangarCamera::ApplyDrag(const FIDHangarOrbit& Current,FVector2D Drag,float Sensitivity){ FIDHangarOrbit O=Current; O.Yaw=WrapYaw(O.Yaw+Drag.X*Sensitivity); O.Pitch=ClampPitch(O.Pitch+Drag.Y*Sensitivity); return O; }
FIDHangarOrbit FIDHangarCamera::ApplyInertia(const FIDHangarOrbit& Current,FVector2D& Velocity,float DeltaSeconds,float Damping){ FIDHangarOrbit O=ApplyDrag(Current,Velocity*DeltaSeconds); Velocity*=FMath::Exp(-FMath::Max(0.f,Damping)*DeltaSeconds); if(Velocity.SizeSquared()<.01f) Velocity=FVector2D::ZeroVector; return O; }
FIDHangarOrbit FIDHangarCamera::Zoom(const FIDHangarOrbit& Current,float WheelOrPinchDelta){ FIDHangarOrbit O=Current; O.Distance=ClampDistance(Current.Distance-WheelOrPinchDelta*80.f); return O; }
FTransform FIDHangarCamera::Blend(const FTransform& From,const FTransform& To,float Alpha){ const float T=FMath::InterpEaseInOut(0.f,1.f,FMath::Clamp(Alpha,0.f,1.f),2.f); return FTransform(FQuat::Slerp(From.GetRotation(),To.GetRotation(),T),FMath::Lerp(From.GetLocation(),To.GetLocation(),T),FMath::Lerp(From.GetScale3D(),To.GetScale3D(),T)); }

FTransform FIDHangarCamera::OrbitTransform(const FVector& Pivot,const FIDHangarOrbit& Orbit)
{
    const FVector Offset=FRotator(ClampPitch(Orbit.Pitch),WrapYaw(Orbit.Yaw),0.f).Vector()*ClampDistance(Orbit.Distance);
    return FTransform((-Offset).Rotation(),Pivot+Offset);
}
float FIDHangarCamera::ClampOverviewYaw(float Degrees){ return FMath::Clamp(Degrees,-12.f,12.f); }
