// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RecordMetadata.generated.h"

USTRUCT(BlueprintType, meta = (ShortToolTip = "Kafka producer record Metadata"))
struct FRecordMetadata
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer")
		FString Topic;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer")
		int32 Partition;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer")
		int64 Offset;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Producer")
		int64 RecordId;

	FRecordMetadata()
	{
		Topic = "";
		Partition = -1;
		Offset = -1;
		RecordId = -1;
	}
	FRecordMetadata(FString topic, int32 partition, int64 offset, int64 recordId)
	{
		Topic = topic;
		Partition = partition;
		Offset = offset;
		RecordId = recordId;
	}
};