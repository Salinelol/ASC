// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GameplayTags.h"
#include "Engine/DataTable.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
#include "CoreMinimal.h"
#include "Factories/StructureFactory.h"
#include "MyStructs.generated.h"




class UAbilitySystemComponent;
class UGameplayAbility;
class USMInstance;
class UCameraComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;
class AActor;

UENUM(BlueprintType)
enum class EFSMExecMode : uint8
{
	Unknown    = 0,
	RunOnce    = 1,
	RunOnTick  = 2,
	Passive    = 3
};

UENUM(BlueprintType)
enum class EDirect : uint8
{
	None			UMETA(DisplayName="None"),	//	0
	In				UMETA(DisplayName="In"),	//	1
	Out				UMETA(DisplayName="Out"),	//	2
	Up				UMETA(DisplayName="Up"),	//	3
	Down			UMETA(DisplayName="Down"),	//	4
	Left			UMETA(DisplayName="Left"),	//	5
	Right			UMETA(DisplayName="Right"),	//	6
};

USTRUCT(BlueprintType)
struct FBlockedDirection
{
	GENERATED_BODY()
	
	EDirect Directions;
	bool bBlocked = false;
};

UENUM(BlueprintType)
enum class ERelationship : uint8
{
	Friend			UMETA(DisplayName="Friend"),
	Enemy			UMETA(DisplayName="Enemy"),
	Neutral			UMETA(DisplayName="Neutral")
};

UENUM(BlueprintType)
enum class EWallAction : uint8
{
	Run				UMETA(DisplayName="Friend"),
	RunJump			UMETA(DisplayName="Enemy"),
	Jump			UMETA(DisplayName="Neutral")
};

UENUM(BlueprintType)
enum class EAnimation : uint8
{
	WallRun			UMETA(DisplayName="WallRun"),
	Emptystate		UMETA(DisplayName="Empty")
};

UENUM(BlueprintType)
enum class EWallRunAnimation : uint8
{
	None			UMETA(DisplayName="None"),
	LeftUp			UMETA(DisplayName="LeftUp"),
	Left			UMETA(DisplayName="LeftM"),
	LeftDown		UMETA(DisplayName="LeftDown"),
	RightUp			UMETA(DisplayName="RightUp"),
	Right			UMETA(DisplayName="RightM"),
	RightDown		UMETA(DisplayName="RightDown")
};


class UGameplayAbility;

USTRUCT(BlueprintType)
struct FASC_PInitializationData
{
	GENERATED_BODY()

	/** Gameplay ability classes to grant to the ASC during initialization. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GAS")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

	/** Gameplay tags to apply to the owner when the ASC is initialized. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GAS")
	FGameplayTagContainer StartupTags;
};

// --- Wall-run surface check refactor ---
/** Result of the two ray probes (±45°) */
USTRUCT(BlueprintType)
struct FWallRunProbe
{
	GENERATED_BODY()
	
	bool        bRightHit = false;
	bool        bLeftHit  = false;
	FHitResult  HitR;
	FHitResult  HitL;

	// For debug & distance calcs
	FVector     Start     = FVector::ZeroVector;
	FVector     RightEnd  = FVector::ZeroVector;
	FVector     LeftEnd   = FVector::ZeroVector;
};

/** Result of computing a stable closest-point to a hit */
USTRUCT(BlueprintType)
struct FClosestPointResult
{
	GENERATED_BODY()
	FVector Point = FVector::ZeroVector;
	bool bUsedCollisionClosest = false;
	bool bUsedPlaneProjection  = false;
};

USTRUCT(BlueprintType)
struct FActorRelationship : public FTableRowBase
{
	GENERATED_BODY()

	/** Editor-friendly name; we also use this to auto-assign explicit tag UPROPERTYs if it matches a property name. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) AActor* Actor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) ERelationship Relationship;	
};

USTRUCT(BlueprintType)
struct FTargetingData : public FTableRowBase
{
	GENERATED_BODY()

	/** Editor-friendly name; we also use this to auto-assign explicit tag UPROPERTYs if it matches a property name. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) AActor* Actor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector Location;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float Distance;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector Direction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector ClosestPointOnTarget;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector FurthestPointOnTarget;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector Normal;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FActorRelationship Relationship;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bAoE;
};



USTRUCT(BlueprintType)
struct FFSMTagRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Editor-friendly name; we also use this to auto-assign explicit tag UPROPERTYs if it matches a property name. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName NameField;

	/** The tag represented by this row (base tag to add/remove, and used for lookups). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FGameplayTag TagToAdd;

	/** Optional execution mode override (otherwise bRunOnTick legacy). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) EFSMExecMode ExecMode = EFSMExecMode::Unknown;

	/** Legacy flag (kept for compatibility) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bRunOnTick = false;

	/** Optional: auxiliary data */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FGameplayTagContainer GASTags;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TSubclassOf<UGameplayAbility> GameplayAbilityType = nullptr;

	// Cascades
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGameplayTag> TagsRequired;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGameplayTag> TagsForbidden;

	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGameplayTag> TagsToAddOnStart;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGameplayTag> TagsToRemoveOnStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGameplayTag> TagsToAddOnStop;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGameplayTag> TagsToRemoveOnStop;

	/** Optional other table (not used by core flow but kept for convenience) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) UDataTable* AbilityTable = nullptr;

	/** Optional base cooldown pulled when starting a cooldown from data. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float Cooldown = 0.f;
};

USTRUCT(BlueprintType)
struct FAlloContext : public FTableRowBase
{
	GENERATED_BODY()

	/** Editor-friendly name; we also use this to auto-assign explicit tag UPROPERTYs if it matches a property name. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FFSMTagRow TagRow;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName Caller;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<EDirect> Direction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGameplayTag> Tags;
	
	/** Array of hit results from collision/trace operations. Cleared after each use. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Collision") TArray<FHitResult> Hits;
	
	// Actors
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<AActor*> Targets;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<AActor*> IgnoredActors;
	
	// Animations
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<UAnimMontage*> OwnerAnims;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<UAnimMontage*> TargetAnims;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Relationship") TArray<ERelationship> Relationships;

	UPROPERTY(EditAnywhere) UWorld* World = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun") FWallRunProbe WallProbe;
};



USTRUCT(BlueprintType)
struct FWallRunRuntimeState
{
        GENERATED_BODY()

         UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        bool bIsActive = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|State")
        EDirect WallSide = EDirect::None;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        FVector VelocityDir = FVector::ZeroVector;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        float VelocitySpeed = 0.f;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        FVector WallRunDirection = FVector::ZeroVector;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        FVector JumpDirection = FVector::ZeroVector;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        float ElapsedTime = 0.f;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        float NoHitTime = 0.f;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        float Lift = 0.f;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        float SavedGravityScale = 1.f;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|State")
        FVector CachedVelocity = FVector::ZeroVector;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        FWallRunProbe Probe;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        FHitResult CurrentWallHit;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        UPrimitiveComponent* TargetWall = nullptr;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        AActor* LeftWallActor = nullptr;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        AActor* RightWallActor = nullptr;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        FVector LeftWallClosestPoint = FVector::ZeroVector;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        FVector RightWallClosestPoint = FVector::ZeroVector;

        UPROPERTY(Transient, BlueprintReadWrite, Category="WallRun|Contact")
        FVector WallNormal = FVector::ZeroVector;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
        float WallRunSpeed = 0.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
        float WallRunAccel = 0.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
        float WallRunDecelRate = 0.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Vertical")
        float KickSpeed = 350.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Vertical")
        float LiftFalloff = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Vertical")
        float MinDownwardSpeedClamp = -2000.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Vertical")
        float GravityScaleOverride = 0.35f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Stability")
        float CoyoteTimeSeconds = 0.08f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Stability")
        float TargetSideDistance = 20.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Stability")
        float SideAdjustTolerance = 2.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Stability")
        float SideAdjustDuration = 0.25f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Stability")
        float SideAdjustMaxSpeed = 20000.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Tracing")
        float ForwardCheckDistance = 225.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Tracing")
        float SideCheckDistance = 100.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Tracing")
        float SideSweepRadius = 25.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Jump")
        float OutwardWeight = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Jump")
        float AlongWeight = 0.35f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Jump")
        float UpWeight = 0.75f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Jump")
        float WallJumpForce = 50.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Jump")
        float WallMaxXYSpeed = 1200.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Jump")
        float WallMaxZSpeed = 800.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Jump")
        float WallJumpKeepSpeedMult = 1.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
        float MinimumDistanceToNudge = 150.f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
        float NudgeMultiplier = 0.5f;

        FORCEINLINE bool IsRightSide() const
        {
                return WallSide == EDirect::Right;
        }

        FORCEINLINE bool IsLeftSide() const
        {
                return WallSide == EDirect::Left;
        }

        FORCEINLINE void SetWallSideFromBool(bool bRight)
        {
                WallSide = bRight ? EDirect::Right : EDirect::Left;
        }

        void ClearRuntime()
        {
                bIsActive = false;
                WallSide = EDirect::None;
                VelocityDir = FVector::ZeroVector;
                VelocitySpeed = 0.f;
                WallRunDirection = FVector::ZeroVector;
                JumpDirection = FVector::ZeroVector;
                ElapsedTime = 0.f;
                NoHitTime = 0.f;
                Lift = 0.f;
                SavedGravityScale = 1.f;
                CachedVelocity = FVector::ZeroVector;
                Probe = FWallRunProbe();
                CurrentWallHit = FHitResult();
                TargetWall = nullptr;
                LeftWallActor = nullptr;
                RightWallActor = nullptr;
                LeftWallClosestPoint = FVector::ZeroVector;
                RightWallClosestPoint = FVector::ZeroVector;
                WallNormal = FVector::ZeroVector;
        }

        void CopyConfigFrom(const FWallRunRuntimeState& Defaults)
        {
                WallRunSpeed           = Defaults.WallRunSpeed;
                WallRunAccel           = Defaults.WallRunAccel;
                WallRunDecelRate       = Defaults.WallRunDecelRate;
                KickSpeed              = Defaults.KickSpeed;
                LiftFalloff            = Defaults.LiftFalloff;
                MinDownwardSpeedClamp  = Defaults.MinDownwardSpeedClamp;
                GravityScaleOverride   = Defaults.GravityScaleOverride;
                CoyoteTimeSeconds      = Defaults.CoyoteTimeSeconds;
                TargetSideDistance     = Defaults.TargetSideDistance;
                SideAdjustTolerance    = Defaults.SideAdjustTolerance;
                SideAdjustDuration     = Defaults.SideAdjustDuration;
                SideAdjustMaxSpeed     = Defaults.SideAdjustMaxSpeed;
                ForwardCheckDistance   = Defaults.ForwardCheckDistance;
                SideCheckDistance      = Defaults.SideCheckDistance;
                SideSweepRadius        = Defaults.SideSweepRadius;
                OutwardWeight          = Defaults.OutwardWeight;
                AlongWeight            = Defaults.AlongWeight;
                UpWeight               = Defaults.UpWeight;
                WallJumpForce          = Defaults.WallJumpForce;
                WallMaxXYSpeed         = Defaults.WallMaxXYSpeed;
                WallMaxZSpeed          = Defaults.WallMaxZSpeed;
                WallJumpKeepSpeedMult  = Defaults.WallJumpKeepSpeedMult;
                MinimumDistanceToNudge = Defaults.MinimumDistanceToNudge;
                NudgeMultiplier        = Defaults.NudgeMultiplier;
        }
};


USTRUCT(BlueprintType)
struct FCoinJumpRuntimeState
{
    GENERATED_BODY()

    // --- State Variables ---
    UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
    bool bIsActive = false;

	UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
	bool bHasCoin = true;

	UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
	EDirect ThrowDir = EDirect::None;

	UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
	FVector ThrowVector = FVector::ZeroVector;

	UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
    FVector PlayerLocation = FVector::ZeroVector;

    UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
    FVector CameraDirection = FVector::ZeroVector;

    UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
    FVector PlayerVelocityDirection = FVector::ZeroVector;

    UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
    float PlayerVSpeed = 0.f;

    UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
    FVector JumpDirection = FVector::ZeroVector;

	UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|State")
	bool bHasLanded = true;

    // --- Coin Properties ---
    UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|Coin")
    FVector CoinLocation = FVector::ZeroVector;

    UPROPERTY(Transient, BlueprintReadWrite, Category="CoinJump|Coin")
    float DistanceToCoin = 0.f;

    // --- Configuration ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Config")
    float MaxThrowDistance = 2000.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Config")
    float MinThrowDistance = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Config")
    float CoinThrowSpeed = 1000.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Config")
    float JumpForce = 1500.f;

    // --- Physics Parameters ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
    float PlayerToTargetMassRatio = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
    float UpwardForceMultiplier = 1.2f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
    float MaxJumpSpeed = 2000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	float MinJumpSpeed = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	bool BracingObjectUsesPhysics = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	AActor* BracingObject = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	float BracingObjectMass = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	TArray<FHitResult> ThrowHits;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	FHitResult ThrowHit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	int32 NumHits;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CoinJump|Physics")
	TArray<bool> CoinsWithinAngle;

    // --- Helper Methods ---
    void ClearRuntime()
    {
        bIsActive = false;
    	bHasCoin = true;
    	ThrowDir = EDirect::None;
        PlayerLocation = FVector::ZeroVector;
        CameraDirection = FVector::ZeroVector;
        PlayerVelocityDirection = FVector::ZeroVector;
        PlayerVSpeed = 0.f;
        JumpDirection = FVector::ZeroVector;
        CoinLocation = FVector::ZeroVector;
        DistanceToCoin = 0.f;
    	BracingObject = nullptr;
    	BracingObjectUsesPhysics = false;
    	ThrowVector = FVector::ZeroVector;
    	ThrowHits = TArray<FHitResult>();
    	ThrowHit = FHitResult();
    	NumHits = 0;
    }

    void CopyConfigFrom(const FCoinJumpRuntimeState& Defaults)
    {
        MaxThrowDistance = Defaults.MaxThrowDistance;
        MinThrowDistance = Defaults.MinThrowDistance;
        CoinThrowSpeed = Defaults.CoinThrowSpeed;
        JumpForce = Defaults.JumpForce;
        PlayerToTargetMassRatio = Defaults.PlayerToTargetMassRatio;
        UpwardForceMultiplier = Defaults.UpwardForceMultiplier;
        MaxJumpSpeed = Defaults.MaxJumpSpeed;
        MinJumpSpeed = Defaults.MinJumpSpeed;
    }
};

UENUM(BlueprintType)
enum class ECoinRuntimeState : uint8
{
	Active,
	Inactive,
	Unusable
};

USTRUCT(BlueprintType)
struct FTrackedCoin
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	TWeakObjectPtr<AActor> CoinActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	UPrimitiveComponent* Primitive = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	TWeakObjectPtr<AActor> BracingActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	bool bIsUsable = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	bool bIsActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	FVector CachedLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	float CachedDistance = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	float ThrowForce = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	ECoinRuntimeState RuntimeState = ECoinRuntimeState::Active;

	void Reset();
	void ApplyRuntimeState(ECoinRuntimeState NewState);

	bool IsValid() const
	{
		return CoinActor.IsValid();
	}

	bool IsActiveAndUsable() const;
	bool IsInactive() const;
	bool IsUnusable() const;
};

USTRUCT(BlueprintType)
struct FCoinManagement
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* CoinRef = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* BracingActor = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsBracingActorSimPhysics = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DistanceToCoin = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHasCoin = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsActiveCoin = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FTrackedCoin> HeldCoins;
	
};
USTRUCT(BlueprintType)
struct FCoinController
{
	GENERATED_BODY()

private:
	AActor* PlayerActor;
    
public:
	
	void SetPlayer(AActor* InPlayer) { PlayerActor = InPlayer; }
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	TArray<FTrackedCoin> Coins;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	FTrackedCoin CurrentCoin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Allomancy|Coin")
	AActor* Player = nullptr;

	TArray<TWeakObjectPtr<AActor>> InactiveCoinActors;

	TArray<TWeakObjectPtr<AActor>> UnusableCoinActors;

	void MarkCoinActive(FTrackedCoin& Coin, bool bShouldSelect = false);
	void MarkCoinInactive(FTrackedCoin& Coin);
	void MarkCoinUnusable(FTrackedCoin& Coin);
	bool ReactivateCoinByActor(AActor* CoinActor);
	const TArray<TWeakObjectPtr<AActor>>& GetInactiveCoins() const { return InactiveCoinActors; }
	const TArray<TWeakObjectPtr<AActor>>& GetUnusableCoins() const { return UnusableCoinActors; }
	bool AddCoin(AActor* CoinActor, AActor* BracingActor = nullptr);
	bool RemoveCoinByActor(const AActor* CoinActor);
	FTrackedCoin* FindCoinByActor(const AActor* CoinActor);
	const FTrackedCoin* FindCoinByActor(const AActor* CoinActor) const;
	int32 GetCoinCount() const;
	int32 GetActiveCoinCount() const;
	FVector CollectLoc;
	bool HasAnyCoin() const;
	bool HasActiveCoin() const;
	bool AreAllCoinsActive() const;
	FTrackedCoin* GetMutableActiveCoin();
	const FTrackedCoin* GetActiveCoin() const;
	void MarkAllCoinsActive();
	void Clear();
	void RemoveInvalidCoins();
	void EnsureActiveSelection();
	void UpdateCoinMetrics(const FVector& PlayerLocation, float DefaultThrowForce);

	FTrackedCoin* ACoin = nullptr;

private:
	void RegisterInactiveCoin(const FTrackedCoin& Coin);
	void RegisterUnusableCoin(const FTrackedCoin& Coin);
	void UnregisterCoinFromTracking(const FTrackedCoin& Coin);
	void CleanupInactiveTracking();
};