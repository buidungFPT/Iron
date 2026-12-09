#include "IDUIIcons.h"
#include "Rendering/DrawElements.h"
#include <initializer_list>

void SIDUIIcon::Construct(const FArguments& Args)
{
    Kind=Args._Kind; Color=Args._Color;
    SetVisibility(Args._HitTestInvisible ? EVisibility::HitTestInvisible : EVisibility::Visible);
}
int32 SIDUIIcon::OnPaint(const FPaintArgs&, const FGeometry& G, const FSlateRect&, FSlateWindowElementList& Out, int32 Layer, const FWidgetStyle& Style, bool bEnabled) const
{
    const FVector2D Size=G.GetLocalSize(), C=Size*.5f;
    const float R=FMath::Min(Size.X,Size.Y)*.42f;
    const FLinearColor Tint=Color.Get()*Style.GetColorAndOpacityTint();
    auto Line=[&](std::initializer_list<FVector2D> P){ TArray<FVector2D> Points; for(const auto& V:P) Points.Add(C+V*R); FSlateDrawElement::MakeLines(Out,Layer,G.ToPaintGeometry(),Points,bEnabled?ESlateDrawEffect::None:ESlateDrawEffect::DisabledEffect,Tint,true,2.f); };
    auto Circle=[&](FVector2D Center,float Radius){ TArray<FVector2D> P; for(int32 I=0;I<=24;++I){const float A=I*2*PI/24; P.Add(C+(Center+FVector2D(FMath::Cos(A),FMath::Sin(A))*Radius)*R);} FSlateDrawElement::MakeLines(Out,Layer,G.ToPaintGeometry(),P,ESlateDrawEffect::None,Tint,true,2.f); };
    switch(Kind)
    {
    case EIDUIIcon::Star: { TArray<FVector2D> P; for(int32 I=0;I<=10;++I){float A=I*PI/5; P.Add(C+FVector2D(FMath::Sin(A),-FMath::Cos(A))*R*(I%2?.45f:1.f));} FSlateDrawElement::MakeLines(Out,Layer,G.ToPaintGeometry(),P,ESlateDrawEffect::None,Tint,true,2.f); break; }
    case EIDUIIcon::Gear: Circle({0,0},.6f); Circle({0,0},.2f); for(int32 I=0;I<8;++I){float A=I*PI/4; FVector2D V(FMath::Cos(A),FMath::Sin(A)); Line({V*.65f,V});} break;
    case EIDUIIcon::Crate: Line({{-1,-.7f},{1,-.7f},{1,.8f},{-1,.8f},{-1,-.7f}}); Line({{-1,-.2f},{1,-.2f}}); Line({{-.2f,-.2f},{-.2f,.3f},{.2f,.3f},{.2f,-.2f}}); break;
    case EIDUIIcon::Chevrons: Line({{-.8f,-.7f},{-.1f,0},{-.8f,.7f}}); Line({{.1f,-.7f},{.8f,0},{.1f,.7f}}); break;
    case EIDUIIcon::Check: Line({{-.9f,0},{-.25f,.7f},{.9f,-.7f}}); break;
    case EIDUIIcon::Trophy: Line({{-.6f,-.9f},{.6f,-.9f},{.45f,0},{0,.4f},{-.45f,0},{-.6f,-.9f}}); Line({{-.65f,-.6f},{-1,-.6f},{-.8f,0},{-.4f,.15f}}); Line({{.65f,-.6f},{1,-.6f},{.8f,0},{.4f,.15f}}); Line({{0,.4f},{0,.9f},{-.5f,.9f},{.5f,.9f}}); break;
    case EIDUIIcon::Envelope: Line({{-1,-.65f},{1,-.65f},{1,.65f},{-1,.65f},{-1,-.65f},{0,.15f},{1,-.65f}}); break;
    case EIDUIIcon::Cart: Line({{-1,-.8f},{-.7f,-.8f},{-.4f,.4f},{.7f,.4f},{1,-.4f},{-.6f,-.4f}}); Circle({-.3f,.8f},.12f); Circle({.65f,.8f},.12f); break;
    case EIDUIIcon::Gift: Line({{-.8f,-.2f},{.8f,-.2f},{.8f,.9f},{-.8f,.9f},{-.8f,-.2f},{-1,-.2f},{-1,-.5f},{1,-.5f},{1,-.2f},{0,-.2f},{0,.9f}}); Line({{0,-.5f},{-.6f,-.8f},{-.4f,-1},{0,-.5f},{.4f,-1},{.6f,-.8f},{0,-.5f}}); break;
    case EIDUIIcon::Lock: Line({{-.7f,-.1f},{.7f,-.1f},{.7f,.9f},{-.7f,.9f},{-.7f,-.1f}}); Line({{-.45f,-.1f},{-.45f,-.7f},{0,-1},{.45f,-.7f},{.45f,-.1f}}); break;
    case EIDUIIcon::Flag: Line({{-.7f,1},{-.7f,-1},{.8f,-.8f},{.3f,-.2f},{.8f,.3f},{-.7f,.1f}}); break;
    case EIDUIIcon::Plus: Line({{-1,0},{1,0}}); Line({{0,-1},{0,1}}); break;
    case EIDUIIcon::User: Circle({0,-.5f},.4f); Line({{-.85f,.9f},{-.7f,.3f},{0,.05f},{.7f,.3f},{.85f,.9f}}); break;
    case EIDUIIcon::Wrench: Line({{-.8f,.9f},{.25f,-.2f},{.8f,-.3f},{1,-.8f},{.5f,-.5f},{.25f,-.8f},{.55f,-1},{0,-.8f},{-.1f,-.3f},{-1,.7f},{-.8f,.9f}}); break;
    case EIDUIIcon::Ammo: Line({{-.45f,1},{-.45f,-.45f},{0,-1},{.45f,-.45f},{.45f,1},{-.45f,1}}); Line({{-.45f,.6f},{.45f,.6f}}); break;
    }
    return Layer;
}
