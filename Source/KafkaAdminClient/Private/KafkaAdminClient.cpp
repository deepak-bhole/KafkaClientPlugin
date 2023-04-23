// Copyright (c) 2023-2024 Dhriti Tech.

#include "KafkaAdminClient.h"

DEFINE_LOG_CATEGORY(LogKafkaAdmin);
#define LOCTEXT_NAMESPACE "FKafkaAdminClientModule"

FKafkaAdminClientModule* FKafkaAdminClientModule::AdminSingleton = nullptr;

void FKafkaAdminClientModule::StartupModule()
{
	UE_LOG(LogKafkaAdmin, Display, TEXT("KafkaAdminClient Startup"));
	FKafkaAdminClientModule::AdminSingleton = this;
	
}

void FKafkaAdminClientModule::ShutdownModule()
{
	UE_LOG(LogKafkaAdmin, Display, TEXT("KafkaAdmin Shutdown"));
	if (Admin)
	{
		delete Admin;
		Admin = nullptr;
	}
	if (KafkaAdminProps)
	{
		delete KafkaAdminProps;
		KafkaAdminProps = nullptr;
	}

}

FKafkaAdminClientModule& FKafkaAdminClientModule::Get()
{
	if (AdminSingleton == nullptr)
	{
		check(IsInGameThread());
		FModuleManager::LoadModuleChecked<FKafkaAdminClientModule>("FKafkaAdminClientModule");
	}
	check(AdminSingleton);

	return *AdminSingleton;
}

void FKafkaAdminClientModule::CreateAdmin(FString Servers, FString UserName, FString Password, TMap<EKafkaAdminConfig, FString> Configuration)
{
	TMap<FString, FString> Configurations;

	for (const TPair<EKafkaAdminConfig, FString>& pair : Configuration)
	{
		Configurations.Add(GetKafkaConfigString(pair.Key), pair.Value);
	}

	CreateAdmin(Servers, UserName, Password, Configurations);

}

void FKafkaAdminClientModule::CreateAdmin(FString Servers, FString UserName, FString Password, TMap<FString, FString> Configuration)
{
	if (KafkaAdminProps)
		delete KafkaAdminProps;
	if (Admin)
	{
		delete Admin;
	}

	KafkaAdminProps = new kafka::Properties({
		   {"bootstrap.servers",  std::string(TCHAR_TO_UTF8(*Servers))}
		   /*,
		   {"security.protocol","SASL_SSL"},
		   {"sasl.mechanisms","PLAIN"},
		   {"sasl.username", std::string(TCHAR_TO_UTF8(*UserName))},
		   {"sasl.password", std::string(TCHAR_TO_UTF8(*Password)) }*/
		});
	for (const TPair<FString, FString>& pair : Configuration)
	{
		KafkaAdminProps->put(std::string(TCHAR_TO_UTF8(*pair.Key)), std::string(TCHAR_TO_UTF8(*pair.Value)));
	}

	Admin = new kafka::clients::AdminClient(*KafkaAdminProps);
	UE_LOG(LogKafkaAdmin, Display, TEXT("Admin Created"));
}



void FKafkaAdminClientModule::CreateTopics(TArray<FString>& Topics, int numPartitions, int replicationFactor, const TMap<FString, FString>& topicConfig, int TimeoutMs)
{
	if (!Admin)
		return;
	
	std::set<std::string> topics;

	for (const auto topic : Topics)
	{
		UE_LOG(LogKafkaAdmin, Display, TEXT("Created topics:%s."), *topic);
		topics.insert(std::string(TCHAR_TO_UTF8(*topic)));
	}

	KafkaTopicProps = new kafka::Properties({});
	for (const TPair<FString, FString>& pair : topicConfig)
	{
		KafkaTopicProps->put(std::string(TCHAR_TO_UTF8(*pair.Key)), std::string(TCHAR_TO_UTF8(*pair.Value)));
	}

	auto Result = Admin->createTopics(topics, numPartitions, replicationFactor, *KafkaTopicProps, std::chrono::milliseconds(TimeoutMs));

	UE_LOG(LogKafkaAdmin, Display, TEXT("Create Topics Message: %s."), *FString(Result.error.toString().c_str()));

}

void FKafkaAdminClientModule::DeleteTopics(TArray<FString>& Topics, int TimeoutMs)
{
	if (!Admin)
		return;

	std::set<std::string> topics;

	for (const auto topic : Topics)
	{
		UE_LOG(LogKafkaAdmin, Display, TEXT("Created topics:%s."), *topic);
		topics.insert(std::string(TCHAR_TO_UTF8(*topic)));
	}

	auto Result = Admin->deleteTopics(topics, std::chrono::milliseconds(TimeoutMs));

	UE_LOG(LogKafkaAdmin, Display, TEXT("Delete Topics Message: %s."), *FString(Result.error.toString().c_str()));
}

const TArray<FString> FKafkaAdminClientModule::ListTopics(int TimeoutMs)
{
	std::set<std::string> topics;
	//auto Result = admin::ListTopicsResult(topics);
	
	topics = Admin->listTopics(std::chrono::milliseconds(TimeoutMs)).topics;

	TArray<FString> ResultFString;

	for (const auto topic : topics)
	{
		ResultFString.Push(FString(topic.c_str()));
	}

	return ResultFString;
}

void FKafkaAdminClientModule::DeleteRecords(FString Topic, int32 Partition, int64 Offsets , int TimeoutMs)
{
	if (!Admin)
		return;

	kafka::TopicPartitionOffsets topicPartitionOffsets;
	kafka::TopicPartition topicPartition;
	topicPartition = std::make_pair(std::string(TCHAR_TO_UTF8(*Topic)), Partition);
	topicPartitionOffsets[topicPartition] = Offsets;

	auto Result = Admin->deleteRecords(topicPartitionOffsets, std::chrono::milliseconds(TimeoutMs));

	UE_LOG(LogKafkaAdmin, Display, TEXT("Delete Records Message: %s."), *FString(Result.error.toString().c_str()));
}

const FString FKafkaAdminClientModule::GetKafkaConfigString(EKafkaAdminConfig KafkaConfig)
{
	switch (KafkaConfig)
	{
	case    EKafkaAdminConfig::BOOTSTRAP_SERVERS:
		return "bootstrap.servers";
	case	EKafkaAdminConfig::SECURITY_PROTOCOL:
		return "security.protocol";
	case	EKafkaAdminConfig::SASL_KERBEROS_KINIT_CMD:
		return "sasl.kerberos.kinit.cmd";
	case	EKafkaAdminConfig::SASL_KERBEROS_SERVICE_NAME:
		return "sasl.kerberos.service.name";
	default:
		return "";
	}
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FKafkaAdminClientModule, KafkaAdminClient)
