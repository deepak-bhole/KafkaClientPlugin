// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RecordHeader.generated.h"

USTRUCT(BlueprintType, meta = (ShortToolTip = "Kafka producer record Header"))
struct FRecordHeader
{
	GENERATED_BODY()

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer", meta = (ShortToolTip = "List of key value int headers"))
		TMap<FString, int> IntHeaders;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer", meta = (ShortToolTip = "List of key value string headers"))
		TMap<FString, FString> StrHeaders;

	FRecordHeader()
	{
		IntHeaders = TMap<FString, int>();
		StrHeaders = TMap<FString, FString>();
	}
	FRecordHeader(TMap<FString, FString> strHeaders)
	{
		IntHeaders = TMap<FString, int>();
		StrHeaders = strHeaders;
	}
};