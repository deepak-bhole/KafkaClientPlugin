// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "Subsystems/EngineSubsystem.h"
#include "KafkaClients.h"
#include "KafkaAdminConfig.h"
#include "KafkaAdminClientSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class KAFKACLIENTS_API UKafkaAdminClientSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Admin Test", ToolTip = "Create a kafka admin. Call once!", Keywords = ""), Category = "KafkaClient|Admin")
		void CreateAdminTest(FString Servers, FString UserName, FString Password);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Topics Test", ToolTip = "Create Topics", Keywords = ""), Category = "KafkaClient|Admin")
		void CreateTopicsTest(TArray<FString> Topics, int numPartitions, int replicationFactor, int TimeoutMs);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Admin", ToolTip = "Create a kafka admin. Call once!", Keywords = ""), Category = "KafkaClient|Admin")
		void CreateAdmin(FString Servers, FString UserName, FString Password, TMap<EKafkaAdminConfig, FString> Configuration);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Topics", ToolTip = "Create Topics", Keywords = ""), Category = "KafkaClient|Admin")
		void CreateTopics(TArray<FString> Topics, int numPartitions, int replicationFactor, const TMap<FString, FString> topicConfig, int TimeoutMs);

private:
	TSharedPtr<FKafkaClientsModule> KafkaClients = nullptr;
};
