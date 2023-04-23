// Copyright (c) 2023-2024 Dhriti Tech.

#pragma once
#include "CoreMinimal.h"
#include "ConsumerCallback.generated.h"

USTRUCT(BlueprintType, meta= (ShortToolTips = "Consumer Error"))
struct FConsumerCallback
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Consumer", meta = (ShortToolTip = "Error message string"))
		FString ErrorMessage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Consumer", meta = (ShortToolTip = "is there an error?"))
		bool bError;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "KafkaClients|Consumer", meta = (ShortToolTip = "Offsets"))
		TMap<FString, int64> TopicPartitionOffsets;

	FConsumerCallback()
	{
		ErrorMessage = "";
		bError = false;
	}
};
