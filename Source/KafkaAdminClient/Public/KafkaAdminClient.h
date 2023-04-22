// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"
#include "KafkaAdminConfig.h"

THIRD_PARTY_INCLUDES_START
#include "kafka/AdminClient.h"
THIRD_PARTY_INCLUDES_END

using namespace kafka::clients;

DECLARE_LOG_CATEGORY_EXTERN(LogKafkaAdmin, Log, All);

class KAFKAADMINCLIENT_API FKafkaAdminClientModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	/**
	* Get Kafka Admin singleton.
	*
	* @return FKafkaAdminClientModule singleton.
	*/
	static FKafkaAdminClientModule& Get();

	/**
	* Create a kafka Admin.
	*
	* @param Servers Container whose values are summed.
	* @param UserName authorization user/key.
	* @param Password authorization password.
	* @param Configuration List of EKafkaAdminConfig,String map.
	* @warning Call it once only.
	*/
	void CreateAdmin(FString Servers, FString UserName, FString Password, TMap<EKafkaAdminConfig, FString> Configuration);

	void CreateAdmin(FString Servers, FString UserName, FString Password, TMap<FString, FString> Configuration = {});

	void CreateTopics(TArray<FString>& Topics, int numPartitions, int replicationFactor, const TMap<FString, FString>& topicConfig, int TimeoutMs);

	void DeleteTopics(TArray<FString>& Topics, int TimeoutMs);

	void ListTopics(int TimeoutMs = 5000);

	void DeleteRecords(const TTuple<FString, int32, int64>& TopicPartitionOffsets, int TimeoutMs = 5000);

private:

	static FKafkaAdminClientModule* AdminSingleton;
	kafka::clients::AdminClient* Admin = nullptr;
	const FString GetKafkaConfigString(EKafkaAdminConfig KafkaConfig);
	kafka::Properties* KafkaAdminProps = nullptr;
	kafka::Properties* KafkaTopicProps = nullptr;

};
