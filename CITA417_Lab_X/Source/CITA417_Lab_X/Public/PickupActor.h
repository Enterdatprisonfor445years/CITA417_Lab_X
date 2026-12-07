// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupActor.generated.h"

// Defines the three collectible drop types in the game
UENUM(BlueprintType)
enum class EPickupType : uint8
{
	SmallHeal       UMETA(DisplayName = "Small Heal (Enemy Drop)"),
	LargeCrateHeal  UMETA(DisplayName = "Large Heal (Crate Drop)"),
	DamageBoost     UMETA(DisplayName = "Weapon Damage Increase")
};

UCLASS()
class CITA417_LAB_X_API APickupActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APickupActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Sphere trigger volume that detects when the player walks over the pickup
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* OverlapSphere;

	// Visual mesh representing the collectible pickup
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* PickupMesh;

	// Determines whether this pickup restores small health, large health, or boosts damage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	EPickupType PickupType = EPickupType::SmallHeal;

	// Health restored for heal pickups or bonus multiplier added for damage upgrades
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float EffectValue = 25.0f;

	// Rotation speed in degrees per second so pickups spin visibly on the ground
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float SpinRate = 90.0f;

	// Callback triggered when another actor overlaps the pickup sphere
	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
	// Called every frame to rotate the pickup mesh
	virtual void Tick(float DeltaTime) override;
};