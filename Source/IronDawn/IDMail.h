#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFramework/SaveGame.h"
#include "IDMail.generated.h"
USTRUCT(BlueprintType) struct FIDMailMessage { GENERATED_BODY() UPROPERTY(BlueprintReadOnly) FString Id; UPROPERTY(BlueprintReadOnly) FString Subject; UPROPERTY(BlueprintReadOnly) FString Body; UPROPERTY(BlueprintReadOnly) int32 Credits=0; UPROPERTY(BlueprintReadOnly) bool bRead=false; UPROPERTY(BlueprintReadOnly) bool bClaimed=false; };
UCLASS() class IRONDAWN_API UIDMailSave : public USaveGame { GENERATED_BODY() public: UPROPERTY() TArray<FIDMailMessage> Messages; };
UCLASS() class IRONDAWN_API UIDMail : public UGameInstanceSubsystem { GENERATED_BODY() public: virtual void Initialize(FSubsystemCollectionBase&) override; UFUNCTION(BlueprintPure) int32 GetUnreadCount() const; UFUNCTION(BlueprintPure) const TArray<FIDMailMessage>& GetMessages() const { return Messages; } UFUNCTION(BlueprintCallable) bool MarkRead(const FString& Id); UFUNCTION(BlueprintCallable) bool Claim(const FString& Id); const FString& SaveSlotName() const { return Slot; } private: UPROPERTY() TArray<FIDMailMessage> Messages; FString Slot=TEXT("IronDawnMail_v1"); void Save(); };
