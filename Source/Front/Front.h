#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/GameStateBase.h"
#include "Front.generated.h"

UCLASS()
class AFrontState : public APlayerState
{
    GENERATED_BODY()
public:
    UPROPERTY(Replicated)
    int32 Side = 0;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

UCLASS()
class AFrontMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AFrontMode();
    virtual void PostLogin(APlayerController* Player) override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
};

UCLASS()
class AFrontPawn : public ACharacter
{
    GENERATED_BODY()
public:
    AFrontPawn();
    virtual void BeginPlay() override;
    void CheckNetworkTest();
    UPROPERTY(Replicated)
    int32 HP = 100;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
private:
    void Forward(float Amount);
    void Right(float Amount);
    UFUNCTION(Server, Unreliable)
    void Fire();
    double ReadyAt = 0;
#if WITH_EDITOR
    int32 TestShots = 0;
#endif
};

UCLASS()
class AFrontHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};

UCLASS()
class AFrontArena : public AGameStateBase
{
    GENERATED_BODY()
public:
    AFrontArena();
    virtual void PostInitializeComponents() override;
    UPROPERTY()
    TObjectPtr<UStaticMesh> Block;
};
