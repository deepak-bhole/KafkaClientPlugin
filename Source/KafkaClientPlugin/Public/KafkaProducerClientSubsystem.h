// Copyright (c) 2023-2024 Dhriti Tech.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "Subsystems/EngineSubsystem.h"
#include "Templates/SharedPointer.h"
#include "KafkaClients.h"
#include "ProducerCallback.h"
#include "KafkaProducerConfig.h"
#include "ProducerRecord.h"
#include "KafkaProducerClientSubsystem.generated.h"


UCLASS()
class KAFKACLIENTS_API UKafkaProducerClientSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProduce, const FProducerCallback&, ProduceCallback);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Producer by String maps config", ToolTip = "Create a kafka producer. Call once!", Keywords = ""), Category = "KafkaClient|Producer")
		void CreateProducerRaw(TMap<FString, FString> Configuration, bool bAutoEventPool = true);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Producer by common config Enum", ToolTip = "Create a kafka producer. Call once!", Keywords = ""), Category = "KafkaClient|Producer")
		void CreateProducerUsingEnumConfig(TMap<EKafkaProducerConfig, FString> Configuration, bool bAutoEventPool = true);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Produce Record single value", ToolTip = "Produce Single record", Keywords = ""), Category = "KafkaClient|Producer")
		void ProduceRecordSingleValue(FString Topic, FString Value, int64 Id = -1);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Produce Records Map", ToolTip = "Produce multiple records.", Keywords = ""), Category = "KafkaClient|Producer")
		void ProduceRecordsMap(FString Topic, TMap<FString, int64> ValueIdPair);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Produce Record Struct", ToolTip = "Produce Single record", Keywords = ""), Category = "KafkaClient|Producer")
		void ProduceRecordStruct(FProducerRecord Record);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Produce Record list Struct", ToolTip = "Produce multiple records.", Keywords = ""), Category = "KafkaClient|Producer")
		void ProduceRecordsStruct(TArray<FProducerRecord> Records);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Flush Producer", ToolTip = "Block until the previously sent messages have been delivered. Don't call on game thread.", Keywords = ""), Category = "KafkaClient|Producer")
		void FlushProducer();

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Purge Messages", ToolTip = "Purge messages currently handled by producer.", Keywords = ""), Category = "KafkaClient|Producer")
		void PurgeMessages();

	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "OnMessageProduced", ToolTip = "OnMessage produced callback.(failed/succeded)", Keywords = ""), Category = "KafkaClient|Producer")
		FOnProduce OnMessageProduced;

private: 

	TSharedPtr<FKafkaClientsModule> KafkaClients = nullptr;
	void OnNewMessageProduced(const FProducerCallback& callback);
};
