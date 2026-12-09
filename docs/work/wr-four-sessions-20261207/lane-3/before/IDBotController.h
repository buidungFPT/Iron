#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "IDBotController.generated.h"
UCLASS()
class IRONDAWN_API AIDBotController : public AAIController {
 GENERATED_BODY()
public:
 AIDBotController(){ bWantsPlayerState=true; }
};
