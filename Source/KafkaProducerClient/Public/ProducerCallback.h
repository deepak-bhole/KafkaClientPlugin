// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RecordMetadata.h"
#include "ProducerCallback.generated.h"

USTRUCT(BlueprintType, meta = (ShortToolTip = "Consumer Error"))
struct FProducerCallback
{
	GENERATED_BODY()

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer", meta = (ShortToolTip = "Error message string"))
		FString ErrorMessage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer", meta = (ShortToolTip = "is there an error?"))
		bool bError;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer", meta = (ShortToolTip = "Record metadata"))
		FRecordMetadata RecordMetadata;

	FProducerCallback()
	{
		ErrorMessage = "";
		bError = false;
	}

	FProducerCallback(bool error, FString errorMessage, FRecordMetadata recordMetadata)
	{
		bError = error;
		ErrorMessage = errorMessage;
		RecordMetadata = recordMetadata;
	}
};