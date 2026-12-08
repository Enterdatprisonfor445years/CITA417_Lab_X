#include "WaveManager.h"
#include "CITA417_Lab_XCharacter.h"
#include "HealthComponent.h"
#include "NavigationSystem.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

AWaveManager::AWaveManager()
{
	// Disable per-frame ticking since wave and crate logic runs cleanly via timers and events
	PrimaryActorTick.bCanEverTick = false;
}

void AWaveManager::BeginPlay()
{
	// Call parent BeginPlay
	Super::BeginPlay();

	// Start Wave 1 after a brief 1.5-second delay so player and NavMesh are ready
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(NextWaveTimerHandle, this, &AWaveManager::StartNextWave, 1.5f, false);

		// Start periodic timer for low-probability supply crate spawning
		GetWorld()->GetTimerManager().SetTimer(CrateSpawnTimerHandle, this, &AWaveManager::TrySpawnSupplyCrate, CrateCheckInterval, true);
	}
}

void AWaveManager::StartNextWave()
{
	// Advance wave counter
	CurrentWave++;
	EnemiesRemaining = 0;

	// Determine enemy count per wave (Wave 1: 3, Wave 2: 5, Wave 3: 4 regular + 1 Giant Boss)
	int32 RegularEnemiesToSpawn = 3;
	bool bSpawnBoss = false;

	if (CurrentWave == 2)
	{
		RegularEnemiesToSpawn = 5;
	}
	else if (CurrentWave >= 3)
	{
		RegularEnemiesToSpawn = 4;
		bSpawnBoss = true;
	}

	// Spawn regular enemies for this wave
	for (int32 i = 0; i < RegularEnemiesToSpawn; i++)
	{
		SpawnEnemy(false);
	}

	// Spawn the 3x-scale Giant Boss on the final wave
	if (bSpawnBoss)
	{
		SpawnEnemy(true);
	}

	// Broadcast wave update for HUD and display on-screen announcement
	OnWaveUpdated.Broadcast(CurrentWave, MaxWaves, EnemiesRemaining);

	if (GEngine)
	{
		FString WaveMsg = bSpawnBoss
			? FString::Printf(TEXT("FINAL WAVE %d / %d - GIANT BOSS INCOMING!"), CurrentWave, MaxWaves)
			: FString::Printf(TEXT("WAVE %d / %d STARTED! Enemies: %d"), CurrentWave, MaxWaves, EnemiesRemaining);
		GEngine->AddOnScreenDebugMessage(7, 3.5f, FColor::Orange, WaveMsg);
	}
}

void AWaveManager::SpawnEnemy(bool bIsGiantBoss)
{
	// Safely validate EnemyClass and World before spawning
	UWorld* World = GetWorld();
	if (!World || !EnemyClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("WaveManager: EnemyClass is not assigned!"));
		return;
	}

	// Find a valid NavMesh spawn location (fall back to WaveManager location if needed)
	FVector SpawnLocation = GetActorLocation();
	GetRandomNavMeshLocation(SpawnLocation);
	SpawnLocation.Z += bIsGiantBoss ? 260.0f : 95.0f;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ACITA417_Lab_XCharacter* SpawnedEnemy = World->SpawnActor<ACITA417_Lab_XCharacter>(EnemyClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
	if (SpawnedEnemy)
	{
		// Apply 3x scale and boosted damage if this is the Wave 3 Giant Boss
		if (bIsGiantBoss)
		{
			SpawnedEnemy->SetActorScale3D(FVector(BossScaleMultiplier));
			SpawnedEnemy->IncreaseDamageMultiplier(0.5f);
		}

		// Bind to the enemy's HealthComponent OnDeath event to track wave completion
		UHealthComponent* HealthComp = SpawnedEnemy->GetHealthComponent();
		if (HealthComp)
		{
			HealthComp->OnDeath.AddUniqueDynamic(this, &AWaveManager::HandleEnemyDeath);
		}

		// Ensure the AI Controller possesses dynamically spawned enemies
		SpawnedEnemy->SpawnDefaultController();
		EnemiesRemaining++;
	}
}

void AWaveManager::HandleEnemyDeath()
{
	// Decrement active enemy count and broadcast update to HUD
	EnemiesRemaining = FMath::Max(0, EnemiesRemaining - 1);
	OnWaveUpdated.Broadcast(CurrentWave, MaxWaves, EnemiesRemaining);

	// Check if all enemies in the current wave have been defeated
	if (EnemiesRemaining <= 0)
	{
		if (CurrentWave < MaxWaves)
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(7, 3.0f, FColor::Green, TEXT("Wave Cleared! Next wave in 3 seconds..."));
			}

			// Schedule next wave after a 3-second breather
			if (GetWorld())
			{
				GetWorld()->GetTimerManager().SetTimer(NextWaveTimerHandle, this, &AWaveManager::StartNextWave, 3.0f, false);
			}
		}
		else
		{
			// All 3 waves defeated -> trigger Victory!
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(7, 5.0f, FColor::Cyan, TEXT("VICTORY! All 3 Waves Defeated!"));
			}
			OnVictory.Broadcast();
		}
	}
}

void AWaveManager::TrySpawnSupplyCrate()
{
	// Safely validate SupplyCrateClass and World
	UWorld* World = GetWorld();
	if (!World || !SupplyCrateClass)
	{
		return;
	}

	// Count currently active crates so the arena does not get flooded
	TArray<AActor*> ExistingCrates;
	UGameplayStatics::GetAllActorsOfClass(World, SupplyCrateClass, ExistingCrates);
	if (ExistingCrates.Num() >= MaxActiveCrates)
	{
		return;
	}

	// Roll random probability check against CrateSpawnChance (default 35%)
	if (FMath::FRand() <= CrateSpawnChance)
	{
		FVector CrateLocation = GetActorLocation();
		if (GetRandomNavMeshLocation(CrateLocation))
		{
			CrateLocation.Z += 50.0f;
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
			World->SpawnActor<AActor>(SupplyCrateClass, CrateLocation, FRotator::ZeroRotator, SpawnParams);
		}
	}
}

bool AWaveManager::GetRandomNavMeshLocation(FVector& OutLocation) const
{
	// Query Unreal's NavigationSystemV1 for a reachable point around WaveManager
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (NavSys)
	{
		FNavLocation NavLoc;
		if (NavSys->GetRandomReachablePointInRadius(GetActorLocation(), SpawnRadius, NavLoc))
		{
			OutLocation = NavLoc.Location;
			return true;
		}
	}
	return false;
}

