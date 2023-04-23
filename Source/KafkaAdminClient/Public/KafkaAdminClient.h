// Copyright (c) 2023-2024 Dhriti Tech.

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
	* @param Configuration List of (EKafkaAdminConfig, String) map.
	* @warning Call it once only.
	*/
	void CreateAdmin(TMap<EKafkaAdminConfig, FString> Configuration);

	/**
	* Create a kafka Admin.
	*
	* @param Configuration List of (String, String) map.
	* @warning Call it once only.
	*/
	void CreateAdmin(TMap<FString, FString> Configuration);

	/**
	* Create kafka Topics.
	*
	* @param Topics list to be created.
	* @param numPartitions in the topics.
	* @param replicationFactor of topics.
	* @param topic Configuration List of (String,String) map.
	*/
	void CreateTopics(TArray<FString>& Topics, int numPartitions, int replicationFactor, const TMap<FString, FString>& topicConfig, int TimeoutMs);

	/**
	* Delete kafka Topics.
	*
	* @param Topics list to be Deleted.
	*/
	void DeleteTopics(TArray<FString>& Topics, int TimeoutMs);

	/**
	* List kafka Topics.
	*
	* @return Topics list.
	*/
	const TArray<FString> ListTopics(int TimeoutMs = 5000);

	/**
	* Delete kafka Topics records.
	*
	* @param Topic from which record to be deleted.
	* @param Partition of topic.
	* @param Offsets of record.
	*/
	void DeleteRecords(FString Topic, int32 Partition, int64 Offsets, int TimeoutMs);

private:

	static FKafkaAdminClientModule* AdminSingleton;
	kafka::clients::AdminClient* Admin = nullptr;
	const FString GetKafkaConfigString(EKafkaAdminConfig KafkaConfig);
	kafka::Properties* KafkaAdminProps = nullptr;
	kafka::Properties* KafkaTopicProps = nullptr;

};
