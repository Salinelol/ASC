// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "BasicAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class RPGENGI_API UBasicAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UPROPERTY(BluePrintReadOnly, Category = "Stats")
	FGameplayAttributeData Health;
	UPROPERTY(BluePrintReadOnly, Category = "Stats")
	FGameplayAttributeData MaxHealth;
	UPROPERTY(BluePrintReadOnly, Category = "Stats")
	FGameplayAttributeData Stamina;
	UPROPERTY(BluePrintReadOnly, Category = "Stats")
	FGameplayAttributeData MaxStamina;
};
