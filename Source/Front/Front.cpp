#include "Front.h"
#include "FrontRules.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Modules/ModuleManager.h"
#include "CollisionQueryParams.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Canvas.h"
#include "Engine/DirectionalLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Front, "Front");

AFrontArena::AFrontArena()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Block = Cube.Object;
}

// Build identical static collision locally, without sending scenery over the network.
void AFrontArena::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    UWorld* World = GetWorld();
    if (!World || !World->IsGameWorld() || !Block) return;
    auto Box = [&](FVector Position, FVector Scale)
    {
        auto* Actor = World->SpawnActor<AStaticMeshActor>(Position, FRotator::ZeroRotator);
        if (!Actor) return;
        auto* Mesh = Actor->GetStaticMeshComponent();
        Mesh->SetMobility(EComponentMobility::Movable);
        Mesh->SetStaticMesh(Block);
        Mesh->SetWorldScale3D(Scale);
        Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    };
    Box({0,0,-50}, {42,28,1});
    for (int Sign : {-1,1})
    {
        Box({Sign*2100.,0,200}, {1,28,4});
        Box({0,Sign*1400.,200}, {42,1,4});
        Box({Sign*600.,Sign*550.,100}, {3,5,2});
        if (HasAuthority())
            for (int I=0; I<6; ++I)
                World->SpawnActor<APlayerStart>(FVector(Sign*1650.,(I-2.5)*360.,110),
                    FRotator(0,Sign<0 ? 0 : 180,0));
    }
    if (GetNetMode()!=NM_DedicatedServer)
    {
        auto* Sun = World->SpawnActor<ADirectionalLight>(FVector(0,0,800),FRotator(-65,30,0));
        if (Sun) Sun->GetRootComponent()->SetMobility(EComponentMobility::Movable);
    }
}

AFrontMode::AFrontMode()
{
    GameStateClass = AFrontArena::StaticClass();
    PlayerStateClass = AFrontState::StaticClass();
    DefaultPawnClass = AFrontPawn::StaticClass();
    HUDClass = AFrontHUD::StaticClass();
}

static void AssignFrontTeam(AController* Player)
{
    auto* State = Player ? Player->GetPlayerState<AFrontState>() : nullptr;
    if (!State || State->Side) return;
    int A=0, B=0;
    for (auto* Other : TActorRange<AFrontState>(Player->GetWorld()))
    {
        A += Other->Side == 1;
        B += Other->Side == 2;
    }

    State->Side = FrontRules::Team(A,B);
    UE_LOG(LogTemp, Display, TEXT("Front joined team %d"), State->Side);
}

void AFrontMode::PostLogin(APlayerController* Player)
{
    AssignFrontTeam(Player);
    Super::PostLogin(Player);
}

AActor* AFrontMode::ChoosePlayerStart_Implementation(AController* Player)
{
    auto* State = Player ? Player->GetPlayerState<AFrontState>() : nullptr;
    // Unreal can select the initial start before PostLogin.
    AssignFrontTeam(Player);
    for (auto* Start : TActorRange<APlayerStart>(GetWorld()))
    {
        const FVector P = Start->GetActorLocation();
        if (!State || FMath::Abs(P.X)!=1650. || (P.X<0) != (State->Side==1)) continue;
        bool Free = true;
        for (auto* Pawn : TActorRange<AFrontPawn>(GetWorld()))
            if (FVector::DistSquared(P,Pawn->GetActorLocation()) < 150*150) Free=false;
        if (Free) return Start;
    }
    return Super::ChoosePlayerStart_Implementation(Player);
}

void AFrontState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AFrontState, Side);
}

AFrontPawn::AFrontPawn()
{
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera,ECR_Block);
    auto* View = CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    View->SetupAttachment(RootComponent);
    View->SetRelativeLocation(FVector(0,0,64));
    View->bUsePawnControlRotation = true;
    auto* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    Body->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    Body->SetStaticMesh(Shape.Object);
    Body->SetRelativeScale3D(FVector(.8,.8,1.76));
    Body->SetOwnerNoSee(true);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AFrontPawn::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AFrontPawn, HP);
}

void AFrontPawn::Forward(float Amount) { AddMovementInput(GetActorForwardVector(),Amount); }
void AFrontPawn::Right(float Amount) { AddMovementInput(GetActorRightVector(),Amount); }

void AFrontPawn::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis("Forward",this,&AFrontPawn::Forward);
    Input->BindAxis("Right",this,&AFrontPawn::Right);
    Input->BindAxis("Turn",this,&APawn::AddControllerYawInput);
    Input->BindAxis("Look",this,&APawn::AddControllerPitchInput);
    Input->BindAction("Jump",IE_Pressed,this,&ACharacter::Jump);
    Input->BindAction("Jump",IE_Released,this,&ACharacter::StopJumping);
    Input->BindAction("Fire",IE_Pressed,this,&AFrontPawn::Fire);
}

void AFrontPawn::Fire_Implementation()
{
    UWorld* World = GetWorld();
    const double Now = World->GetTimeSeconds();
    auto* Shooter = GetPlayerState<AFrontState>();
    if (!Controller || !Shooter || HP<=0 || Now<ReadyAt) return;
    ReadyAt = Now + FrontRules::ShotInterval;
    const FVector Origin = GetPawnViewLocation();
    FHitResult Hit;
    World->LineTraceSingleByChannel(Hit,Origin,Origin+GetControlRotation().Vector()*10000,
        ECC_Camera,FCollisionQueryParams(NAME_None,false,this));
    auto* Victim = Cast<AFrontPawn>(Hit.GetActor());
    auto* Target = Victim ? Victim->GetPlayerState<AFrontState>() : nullptr;
    if (!Target || Victim->HP<=0) return;
    Victim->HP = FrontRules::Hit(Victim->HP,Shooter->Side,Target->Side);
    UE_LOG(LogTemp, Log, TEXT("Front hit team=%d hp=%d"), Target->Side, Victim->HP);
    if (Victim->HP) return;
    Shooter->SetScore(Shooter->GetScore()+1);
    TWeakObjectPtr<AController> Waiting(Victim->GetController());
    Victim->DetachFromControllerPendingDestroy();
    Victim->Destroy();
    FTimerHandle Timer;
    auto* Mode = World->GetAuthGameMode();
    World->GetTimerManager().SetTimer(Timer,FTimerDelegate::CreateWeakLambda(Mode,[Mode,Waiting]()
    {
        if (Waiting.IsValid() && !Waiting->GetPawn()) Mode->RestartPlayer(Waiting.Get());
    }), FrontRules::WaveDelay(Now),false);
}

void AFrontHUD::DrawHUD()
{
    Super::DrawHUD();
    auto* State = PlayerOwner->GetPlayerState<AFrontState>();
    if (!State || !Canvas) return;
    auto* Pawn = Cast<AFrontPawn>(PlayerOwner->GetPawn());
    DrawText(FString::Printf(TEXT("Team %d    Score %.0f    HP %d"),State->Side,
        State->GetScore(),Pawn ? Pawn->HP : 0),FLinearColor::Yellow,30,30);
    if (Pawn) DrawRect(FLinearColor::Red,Canvas->SizeX*.5f-2,Canvas->SizeY*.5f-2,4,4);
    else DrawText(TEXT("Waiting for next wave"),FLinearColor::White,30,60);
}

void AFrontPawn::BeginPlay()
{
    Super::BeginPlay();
#if WITH_EDITOR
    if (FParse::Param(FCommandLine::Get(), TEXT("FrontNetTest")))
    {
        FTimerHandle Probe;
        GetWorldTimerManager().SetTimer(Probe, this, &AFrontPawn::CheckNetworkTest, 0.5f, true);
    }
#endif
}

void AFrontPawn::CheckNetworkTest()
{
#if WITH_EDITOR
    auto* Self = GetPlayerState<AFrontState>();
    if (!Self || !Self->Side || (!HasAuthority() && !IsLocallyControlled())) return;
    for (auto* Other : TActorRange<AFrontPawn>(GetWorld()))
    {
        auto* Peer = Other->GetPlayerState<AFrontState>();
        if (!Peer || !Peer->Side || Peer->Side == Self->Side) continue;
        const FVector P = GetActorLocation();
        const FVector Q = Other->GetActorLocation();
        FHitResult Floor;
        const bool Grounded = GetWorld()->LineTraceSingleByChannel(Floor, P, P-FVector(0,0,120),
            ECC_Visibility, FCollisionQueryParams(NAME_None,false,this)) && FMath::Abs(Floor.ImpactPoint.Z)<1;
        UE_LOG(LogTemp, Display, TEXT("NetProbe team=%d hp=%d score=%.0f peer=%d hp=%d score=%.0f floor=%d pos=%s time=%.2f"),
            Self->Side, HP, Self->GetScore(), Peer->Side, Other->HP, Peer->GetScore(), int32(Grounded),
            *P.ToString(), GetWorld()->GetTimeSeconds());
        if (GetNetMode()==NM_Client && IsLocallyControlled() && Self->Side==1 && Self->GetScore()==0 && Grounded)
        {
            Controller->SetControlRotation((Q-GetPawnViewLocation()).Rotation());
            // Send exactly four shots even if score replication lags.
            if (TestShots < 4)
            {
                ++TestShots;
                Fire();
            }
        }
        break;
    }
#endif
}
