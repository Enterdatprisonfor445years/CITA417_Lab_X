// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WaveManager.generated.h"

// Broadcasts when the player defeats all 3 waves including the Wave 3 Giant Boss
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVictorySignature);

// Broadcasts whenever wave number or remaining enemy count updates for the HUD
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnWaveUpdatedSignature, int32, WaveNumber, int32, TotalWaves, int32, EnemiesAlive);

UCLASS()
class CITA417_LAB_X_API AWaveManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWaveManager();

	// Event triggered when Wave 3 is cleared so the UI displays the Victory screen
	UPROPERTY(BlueprintAssignable, Category = "Waves|Events")
	FOnVictorySignature OnVictory;

	// Event triggered whenever wave state or enemy count changes
	UPROPERTY(BlueprintAssignable, Category = "Waves|Events")
	FOnWaveUpdatedSignature OnWaveUpdated;

	// Current active wave index (1 through 3)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
	int32 CurrentWave = 0;

	// Total number of waves in the survival match
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves")
	int32 MaxWaves = 3;

	// Number of enemies still alive in the current wave
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
	int32 EnemiesRemaining = 0;

protected:
	// Called when the game starts to begin Wave 1 and start the crate spawn timer
	virtual void BeginPlay() override;

	// Enemy Blueprint class spawned during waves (set to BP_EnemyAI)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Classes")
	TSubclassOf<class ACITA417_Lab_XCharacter> EnemyClass;

	// Destructible supply crate class spawned randomly at a low drop rate (set to BP_DCrate)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Classes")
	TSubclassOf<AActor> SupplyCrateClass;

	// Radius around WaveManager within which enemies and crates spawn on NavMesh
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Spawning")
	float SpawnRadius = 1800.0f;

	// Scale multiplier applied to the Wave 3 Giant Boss (3x size of regular enemies)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Boss")
	float BossScaleMultiplier = 3.0f;

	// Seconds between random crate spawn attempts
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Crates")
	float CrateCheckInterval = 18.0f;

	// Probability (0.0 to 1.0) of spawning a crate on each interval check
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Crates")
	float CrateSpawnChance = 0.35f;

	// Maximum number of supply crates allowed in the arena simultaneously
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Crates")
	int32 MaxActiveCrates = 2;

	// Timer handles for wave transitions and periodic crate spawning
	FTimerHandle NextWaveTimerHandle;
	FTimerHandle CrateSpawnTimerHandle;

	// Starts the next wave and spawns its enemies
	void StartNextWave();

	// Spawns a single enemy (regular or 3x Giant Boss) on a valid NavMesh point
	void SpawnEnemy(bool bIsGiantBoss);

	// Callback triggered whenever a spawned enemy dies
	UFUNCTION()
	void HandleEnemyDeath();

	// Periodically rolls a low random chance to spawn a BP_DCrate on the NavMesh
	void TrySpawnSupplyCrate();

	// Helper to find a valid NavMesh ground location near WaveManager
	bool GetRandomNavMeshLocation(FVector& OutLocation) const;
};
