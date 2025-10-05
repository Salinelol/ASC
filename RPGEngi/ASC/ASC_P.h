#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Structs/MyStructs.h"
#include "ASC_P.generated.h"

class UGameplayAbility;

/**
 * Primary Ability System Component for RPGEngi player-controlled actors.
 * Responsible for granting startup abilities, applying persistent tags,
 * and offering utility helpers that are shared by the various gameplay abilities.
 */
UCLASS(ClassGroup=(RPGEngi), BlueprintType, Blueprintable)
class RPGENGI_API UASC_P : public UAbilitySystemComponent
{
        GENERATED_BODY()

public:
        UASC_P();

        virtual void InitializeComponent() override;
        virtual void BeginPlay() override;

        /** Configure the ASC with data sourced from blueprints or data assets before gameplay begins. */
        UFUNCTION(BlueprintCallable, Category="GAS|Initialization")
        void SetupFromInitializationData(const FASC_PInitializationData& InData);

        /** Grants any abilities listed in the initialization data to the owning actor. */
        UFUNCTION(BlueprintCallable, Category="GAS|Abilities")
        void GrantStartupAbilities();

        /** Applies the startup gameplay tags to the owning actor and synchronises them with the ASC. */
        UFUNCTION(BlueprintCallable, Category="GAS|Tags")
        void ApplyStartupTags();

protected:
        /** Helper for granting a single ability class, exposed for blueprint extension. */
        UFUNCTION(BlueprintCallable, Category="GAS|Abilities")
        void GrantAbilityClass(TSubclassOf<UGameplayAbility> AbilityClass);

        /** Cached initialization data provided during setup. */
        UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="GAS|Initialization")
        FASC_PInitializationData InitializationData;

        /** Ensures startup abilities are only granted once. */
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS|Initialization")
        bool bStartupAbilitiesGranted;

        /** Ensures startup tags are only applied once. */
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS|Initialization")
        bool bStartupTagsApplied;
};
