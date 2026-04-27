// Fill out your copyright notice in the Description page of Project Settings.


#include "StatWidget.h"
#include "Components/TextBlock.h"

void UStatWidget::SetPoints(int32 pnt)
{
	Points = pnt;
	StatText->SetText(FText::FromString(FString::FromInt(Points)));
}

void UStatWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if(StatText)
	{
		StatText->SetText(FText::FromString(FString::FromInt(Points)));
	}
}
