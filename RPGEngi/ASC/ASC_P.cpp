#include "ASC_P.h"

#include "AbilitySystemGlobals.h"
#include "GameplayAbilitySpec.h"
#include "GameFramework/Actor.h"

UASC_P::UASC_P()
{
        SetIsReplicatedByDefault(true);
        bWantsInitializeComponent = true;

        bStartupAbilitiesGranted = false;
        bStartupTagsApplied = false;
}

void UASC_P::InitializeComponent()
{
        Super::InitializeComponent();

        if (GetOwner() && GetOwner()->HasAuthority())
        {
                GrantStartupAbilities();
                ApplyStartupTags();
        }
}

void UASC_P::BeginPlay()
{
        Super::BeginPlay();

        if (!bStartupTagsApplied)
        {
                ApplyStartupTags();
        }
}

void UASC_P::SetupFromInitializationData(const FASC_PInitializationData& InData)
{
        InitializationData = InData;
        bStartupAbilitiesGranted = false;
        bStartupTagsApplied = false;
}

void UASC_P::GrantStartupAbilities()
{
        if (bStartupAbilitiesGranted)
        {
                return;
        }

        if (!GetOwner() || !GetOwner()->HasAuthority())
        {
                return;
        }

        for (const TSubclassOf<UGameplayAbility>& AbilityClass : InitializationData.StartupAbilities)
        {
                GrantAbilityClass(AbilityClass);
        }

        bStartupAbilitiesGranted = true;
}

void UASC_P::ApplyStartupTags()
{
        if (bStartupTagsApplied)
        {
                return;
        }

        if (InitializationData.StartupTags.IsEmpty())
        {
                bStartupTagsApplied = true;
                return;
        }

        AddLooseGameplayTags(InitializationData.StartupTags);
        bStartupTagsApplied = true;
}

void UASC_P::GrantAbilityClass(TSubclassOf<UGameplayAbility> AbilityClass)
{
        if (!AbilityClass)
        {
                return;
        }

        if (!GetOwner() || !GetOwner()->HasAuthority())
        {
                return;
        }

        if (!AbilityActorInfo.IsValid())
        {
                InitAbilityActorInfo(GetOwner(), GetAvatarActor());
        }

        FGameplayAbilitySpec AbilitySpec(AbilityClass);
        GiveAbility(AbilitySpec);
}
