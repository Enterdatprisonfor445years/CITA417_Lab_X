#include "PickupActor.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CITA417_Lab_XCharacter.h"
#include "HealthComponent.h"

APickupActor::APickupActor()
{
	// Enable ticking so the pickup spins smoothly on the ground
	PrimaryActorTick.bCanEverTick = true;

	// Create sphere collision trigger as root component
	OverlapSphere = CreateDefaultSubobject<USphereComponent>(TEXT("OverlapSphere"));
	OverlapSphere->InitSphereRadius(75.0f);
	OverlapSphere->SetCollisionProfileName(TEXT("Trigger"));
	RootComponent = OverlapSphere;

	// Create visual mesh attached to the trigger sphere
	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	PickupMesh->SetupAttachment(RootComponent);
	PickupMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APickupActor::BeginPlay()
{
	// Call parent BeginPlay
	Super::BeginPlay();

	// Bind overlap event to detect player collection
	if (OverlapSphere)
	{
		OverlapSphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &APickupActor::OnSphereOverlap);
	}
}

void APickupActor::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Cast overlapping actor to our player character and ignore AI pawns
	ACITA417_Lab_XCharacter* PlayerCharacter = Cast<ACITA417_Lab_XCharacter>(OtherActor);
	if (!PlayerCharacter || !PlayerCharacter->IsPlayerControlled())
	{
		return;
	}

	// Apply the configured pickup effect based on PickupType
	if (PickupType == EPickupType::SmallHeal || PickupType == EPickupType::LargeCrateHeal)
	{
		UHealthComponent* HealthComp = PlayerCharacter->GetHealthComponent();
		if (HealthComp && !HealthComp->IsDead())
		{
			HealthComp->Heal(EffectValue);
			if (GEngine)
			{
				FString HealMsg = FString::Printf(TEXT("Picked up +%.0f Health!"), EffectValue);
				GEngine->AddOnScreenDebugMessage(6, 2.0f, FColor::Green, HealMsg);
			}
			Destroy();
		}
	}
	else if (PickupType == EPickupType::DamageBoost)
	{
		PlayerCharacter->IncreaseDamageMultiplier(EffectValue);
		Destroy();
	}
}

void APickupActor::Tick(float DeltaTime)
{
	// Call parent Tick
	Super::Tick(DeltaTime);

	// Spin the pickup slowly in place for clear visual visibility
	AddActorLocalRotation(FRotator(0.0f, SpinRate * DeltaTime, 0.0f));
}

