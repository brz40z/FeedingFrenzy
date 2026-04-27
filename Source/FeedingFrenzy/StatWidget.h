// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StatWidget.generated.h"

/**
 * 
 */
UCLASS()
class FEEDINGFRENZY_API UStatWidget : public UUserWidget
{
	GENERATED_BODY()
	
	public:
	void SetPoints(int32 pnt);

	protected:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	class UTextBlock* StatText;
	
	int32 Points;
	virtual void NativeConstruct() override;
};
