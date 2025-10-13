#include "MyPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/ArrowComponent.h"
#include "EnhancedInputComponent.h"
#include "MyPlayerController.h"

AMyPawn::AMyPawn()
{
	PrimaryActorTick.bCanEverTick = false;
	
	CapsuleRoot = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleRoot"));
	SetRootComponent(CapsuleRoot);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh")); 
	SkeletalMeshComp->SetupAttachment(CapsuleRoot);
	SkeletalMeshComp->SetSimulatePhysics(false);
	SkeletalMeshComp->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -90.0f), FRotator(0.0f, -90.0f, 0.0f));
	
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(CapsuleRoot);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true; 

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera")); 
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false; 

	ArrowComp = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	ArrowComp->SetupAttachment(CapsuleRoot);

	MoveSpeed = 10.0f; 
	RotateSpeed = 10.0f;
}

void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
}

void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetController()))
		{

			if (PlayerController->MoveAction)
			{
				UE_LOG(LogTemp, Warning, TEXT("Before Pawn Move Binding Function"));
				EnhancedInput->BindAction(
					PlayerController->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&AMyPawn::Move
				);
				UE_LOG(LogTemp, Warning, TEXT("After Pawn Move Binding Function"));
			}
			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&AMyPawn::Look
				);
			}		
		}
	}
}

void AMyPawn::Move(const FInputActionValue& value)
{
	if (!Controller) return; 
	UE_LOG(LogTemp, Warning, TEXT("Pawn Moving Binding Function"));
	//Get<T>() = FInputActionValue Struct 내 템플릿 메소드 
	FVector2D MoveInput = value.Get<FVector2D>();

	const float DeltaTime = GetWorld()->GetDeltaSeconds();

	FVector MoveVector = FVector(MoveInput.X, MoveInput.Y, 0.f) * DeltaTime * MoveSpeed; 

	if (!MoveVector.IsNearlyZero())
	{
		AddActorLocalOffset(MoveVector);
	}
}
void AMyPawn::Look(const FInputActionValue& value)
{
	if (!Controller) return; 

	FVector2D LookInput = value.Get<FVector2D>(); 

	float DeltaTime = GetWorld()->DeltaTimeSeconds; 

	float PitchInput = LookInput.Y * RotateSpeed * DeltaTime; 
	float YawInput = LookInput.X * RotateSpeed * DeltaTime; 

	AddActorLocalRotation(FRotator(0.f, YawInput, 0.f));

	FRotator ControlRotation= GetControlRotation(); 
	float yawInput = ControlRotation.Yaw; 
	float Pitch = FMath::ClampAngle(ControlRotation.Pitch + PitchInput, -90.f, 90.f);
	Controller->SetControlRotation(FRotator(Pitch, yawInput, 0.f));
}