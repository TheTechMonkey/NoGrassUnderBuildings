#pragma once

#include "CoreMinimal.h"
#include "Engine/World.h"
#include "Modules/ModuleManager.h"

class AFGBuildable;
class AFGBuildableSubsystem;
class AFGCliffActor;
class AFGLightweightBuildableSubsystem;
class AFGVehiclePathSegment;
class AFGVehicleSubsystem;
class UFGFoliageInstancedSMC;
class UGrassInstancedStaticMeshComponent;
class UHierarchicalInstancedStaticMeshComponent;
class ULevel;
struct FClusterNode;
class FStaticMeshInstanceData;

struct FNoGrassFoliageInstanceKey
{
	TWeakObjectPtr<UHierarchicalInstancedStaticMeshComponent> Component;
	int32 InstanceIndex = INDEX_NONE;

	bool operator==(const FNoGrassFoliageInstanceKey& Other) const
	{
		return Component == Other.Component && InstanceIndex == Other.InstanceIndex;
	}

	friend uint32 GetTypeHash(const FNoGrassFoliageInstanceKey& Key)
	{
		return HashCombineFast(GetTypeHash(Key.Component), GetTypeHash(Key.InstanceIndex));
	}
};
struct FNoGrassLightweightKey
{
	TWeakObjectPtr<UClass> BuildableClass;
	int32 RuntimeIndex = INDEX_NONE;

	bool operator==(const FNoGrassLightweightKey& Other) const
	{
		return BuildableClass == Other.BuildableClass && RuntimeIndex == Other.RuntimeIndex;
	}

	friend uint32 GetTypeHash(const FNoGrassLightweightKey& Key)
	{
		return HashCombineFast(GetTypeHash(Key.BuildableClass), GetTypeHash(Key.RuntimeIndex));
	}
};

struct FNoGrassLightweightExclusion
{
	FBox Bounds{ForceInit};
	FBox ScaledLocalBounds{ForceInit};
	FTransform Transform = FTransform::Identity;
	bool bAxisAligned = false;

	bool Contains(const FVector& Location) const
	{
		return Bounds.IsInsideOrOn(Location) &&
			(bAxisAligned || ScaledLocalBounds.IsInsideOrOn(Transform.InverseTransformPositionNoScale(Location)));
	}
};

struct FNoGrassFootprintRun
{
	int32 MinCellX = 0;
	int32 MaxCellX = INDEX_NONE;
};

struct FNoGrassFootprintTemplate
{
	FBox LocalBounds{ForceInit};
	double CellSize = 50.0;
	TMap<int32, TArray<FNoGrassFootprintRun>> Rows;
	int32 OccupiedCellCount = 0;
};

struct FNoGrassCollisionFootprint
{
	FBox Bounds{ForceInit};
	FTransform ActorTransform = FTransform::Identity;
	FTransform ComponentTransform = FTransform::Identity;
	TSharedPtr<const FNoGrassFootprintTemplate> Template;
	bool bUsesSpaceElevatorMask = false;
};

struct FNoGrassVehiclePathExclusion
{
	TArray<FVector> SamplePoints;
	TArray<FBox> SegmentBounds;
	float HalfWidth = 0.0f;
	float VerticalTolerance = 0.0f;
};

DECLARE_LOG_CATEGORY_EXTERN(LogNoGrassUnderBuildings, Log, All);

class FNoGrassUnderBuildingsModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	void HandlePostWorldInitialization(UWorld* World, const UWorld::InitializationValues InitializationValues);
	void HandleWorldCleanup(UWorld* World, bool bSessionEnded, bool bCleanupResources);
	void HandleWorldPostActorTick(UWorld* World, ELevelTick TickType, float DeltaSeconds);
	void HandleLevelAddedToWorld(ULevel* Level, UWorld* World);
	void HandleActorDestroyed(AActor* Actor);
	void HandleBuildableAdded(AFGBuildableSubsystem* Subsystem, AFGBuildable* Buildable);
	void HandleBuildableRemoved(AFGBuildableSubsystem* Subsystem, AFGBuildable* Buildable);
	void HandleVehiclePathAdded(AFGVehicleSubsystem* Subsystem, AFGVehiclePathSegment* PathSegment);
	void HandleVehiclePathRemoved(AFGVehicleSubsystem* Subsystem, AFGVehiclePathSegment* PathSegment);
	void HandleLightweightAdded(
		AFGLightweightBuildableSubsystem* Subsystem,
		UClass* BuildableClass,
		int32 RuntimeIndex,
		const TCHAR* Source);
	void HandleLightweightRemoving(
		AFGLightweightBuildableSubsystem* Subsystem,
		UClass* BuildableClass,
		int32 RuntimeIndex);
	bool TryTrackLightweight(AFGLightweightBuildableSubsystem* Subsystem, const FNoGrassLightweightKey& Key);
	void ProcessPendingLightweightChanges(UWorld* World, double Now);
	void QueueCoverageRefresh(const FBox& Bounds, const TCHAR* Reason, bool bBatchClientLightweights = false);
	void ProcessPendingCoverageRefresh(UWorld* World);
	bool IsHorizontalAreaFullyCovered(const FBox& Bounds) const;
	FIntVector GetCoverageGridCell(const FVector& Location) const;
	bool TryGetCoverageGridRange(
		const FBox& Bounds,
		FIntVector& OutMinCell,
		FIntVector& OutMaxCell) const;
	void AddBuildableToCoverageGrid(const TWeakObjectPtr<AFGBuildable>& Buildable, const FBox& Bounds);
	void RemoveBuildableFromCoverageGrid(const TWeakObjectPtr<AFGBuildable>& Buildable, const FBox& Bounds);
	void AddVehiclePathToCoverageGrid(const TWeakObjectPtr<AFGBuildable>& PathSegment, const TArray<FBox>& SegmentBounds);
	void RemoveVehiclePathFromCoverageGrid(const TWeakObjectPtr<AFGBuildable>& PathSegment, const TArray<FBox>& SegmentBounds);
	void AddLightweightToCoverageGrid(const FNoGrassLightweightKey& Key, const FBox& Bounds);
	void RemoveLightweightFromCoverageGrid(const FNoGrassLightweightKey& Key, const FBox& Bounds);
	void GatherCoverageBounds(const FBox& QueryBounds, TArray<FBox>& OutBounds) const;
	bool IsLocationCovered(const FVector& Location) const;
	bool BuildVehiclePathExclusion(AFGVehiclePathSegment* PathSegment, FNoGrassVehiclePathExclusion& OutExclusion) const;
	bool IsVehiclePathCovered(const FNoGrassVehiclePathExclusion& Exclusion, const FVector& Location) const;
	void AddVehiclePathExclusion(AFGVehiclePathSegment* PathSegment, bool bRefresh = true);
	void RemoveVehiclePathExclusion(const TWeakObjectPtr<AFGBuildable>& PathSegment, bool bRefresh = true);
	void ApplyVehiclePathSetting(UWorld* World, bool bEnabled);
	void ScanBuildables(UWorld* World);
	void ScanBoundslessPowerPoles(UWorld* World);
	bool IsBoundslessPowerPole(const AActor* Actor) const;
	void AddBoundslessPowerPole(AActor* Actor, bool bRefresh = true);
	void RemoveBoundslessPowerPole(AActor* Actor, bool bRefresh = true);
	void AddPowerPoleToCoverageGrid(const TWeakObjectPtr<AActor>& Pole, const FBox& Bounds);
	void RemovePowerPoleFromCoverageGrid(const TWeakObjectPtr<AActor>& Pole, const FBox& Bounds);
	bool ScanLightweightBuildables(UWorld* World, bool bQueueRefresh);
	void AddLightweightExclusion(
		const FNoGrassLightweightKey& Key,
		const FNoGrassLightweightExclusion& Exclusion,
		TArray<FBox>& RefreshBounds);
	void RemoveLightweightExclusion(
		UWorld* World,
		const FNoGrassLightweightKey& Key,
		TArray<FBox>& RefreshBounds);
	void ClearLightweightExclusions(UWorld* World, bool bRefresh);
	int32 FilterGrassUpload(
		UGrassInstancedStaticMeshComponent* Component,
		FStaticMeshInstanceData* InstanceData);
	void ReconcileDecorativeFoliage(
		UWorld* World,
		const TSet<TWeakObjectPtr<UHierarchicalInstancedStaticMeshComponent>>* ComponentFilter = nullptr);
	void ProcessPendingStreamedFoliage(UWorld* World);
	void RestoreAllDecorativeFoliage();
	bool IsDecorativeGroundFoliage(const UHierarchicalInstancedStaticMeshComponent* Component) const;
	FBox GetLandscapeExclusionBounds(AFGBuildable* Buildable) const;
	bool IsCollisionFootprintCovered(
		const TWeakObjectPtr<AFGBuildable>& Buildable,
		const FVector& Location) const;
	TSharedPtr<const FNoGrassFootprintTemplate> GetOrCreateFootprintTemplate(AFGBuildable* Buildable);
	TSharedPtr<const FNoGrassFootprintTemplate> BuildFootprintTemplate(AFGBuildable* Buildable) const;
	bool TryGetSplineShapeHash(AFGBuildable* Buildable, uint64& OutHash) const;
	void AddLandscapeExclusion(AFGBuildable* Buildable, bool bRefresh = true);
	void RemoveLandscapeExclusion(
		const TWeakObjectPtr<AFGBuildable>& Buildable,
		bool bRefresh = true);
	void RefreshLandscapeGrass(UWorld* World, const FBox& ChangedBounds);
	void RefreshLandscapeGrass(UWorld* World, const TArray<FBox>& ChangedBounds);
	void RefreshCliffGrass(UWorld* World, const TArray<FBox>& ChangedBounds, const FBox& CombinedBounds);
	FDelegateHandle PostWorldInitializationHandle;
	FDelegateHandle WorldCleanupHandle;
	FDelegateHandle WorldPostActorTickHandle;
	FDelegateHandle LevelAddedToWorldHandle;
	FDelegateHandle ActorDestroyedHandle;
	TWeakObjectPtr<UWorld> ActiveGameWorld;
	TSet<TWeakObjectPtr<AFGBuildable>> KnownBuildables;
	TSet<TWeakObjectPtr<AFGBuildable>> ExcludedBuildables;
	TMap<TWeakObjectPtr<AFGBuildable>, FBox> ExclusionBounds;
	TMap<TWeakObjectPtr<AFGBuildable>, FNoGrassCollisionFootprint> CollisionFootprints;
	TMap<UClass*, TSharedPtr<const FNoGrassFootprintTemplate>> FootprintTemplates;
	TMap<uint64, TSharedPtr<const FNoGrassFootprintTemplate>> SplineFootprintTemplates;
	TMap<FIntVector, TSet<TWeakObjectPtr<AFGBuildable>>> BuildableCoverageGrid;
	TMap<TWeakObjectPtr<AFGBuildable>, FNoGrassVehiclePathExclusion> VehiclePathExclusions;
	TMap<FIntVector, TSet<TWeakObjectPtr<AFGBuildable>>> VehiclePathCoverageGrid;
	TMap<TWeakObjectPtr<AActor>, FBox> PowerPoleExclusionBounds;
	TMap<FIntVector, TSet<TWeakObjectPtr<AActor>>> PowerPoleCoverageGrid;
	double NextBuildableScanAt = 0.0;
	double NextVehiclePathSettingCheckAt = 0.0;
	bool bVehiclePathsEnabled = true;
	bool bInitialBuildableScanComplete = false;
	bool bInitialLightweightScanComplete = false;
	double NextLightweightRetryAt = 0.0;
	TMap<FNoGrassLightweightKey, double> PendingLightweightAdds;
	TMap<FNoGrassLightweightKey, FNoGrassLightweightExclusion> LightweightExclusions;
	TMap<FIntVector, TSet<FNoGrassLightweightKey>> LightweightCoverageGrid;
	TArray<FBox> PendingRefreshBounds;
	int32 PendingCoverageEventCount = 0;
	double PendingCoverageQueuedAt = 0.0;
	double PendingCoverageReadyAt = 0.0;
	TMap<FNoGrassFoliageInstanceKey, FTransform> SuppressedFoliage;
	TSet<TWeakObjectPtr<ULevel>> PendingStreamedLevels;
	uint64 CoverageRevision = 0;
	uint64 AppliedFoliageRevision = MAX_uint64;
	static constexpr double CoverageGridCellSize = 2000.0;
	static constexpr int64 CoverageGridMaxCellsPerBounds = 65536;
	static constexpr double SpaceElevatorFootprintCellSize = 25.0;
};
