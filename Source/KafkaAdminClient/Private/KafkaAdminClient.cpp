// Copyright Epic Games, Inc. All Rights Reserved.

#include "KafkaAdminClient.h"
#include "Core.h"
#include "Modules/ModuleManager.h"
#include "Interfaces/IPluginManager.h"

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
	//UE_LOG(LogKafkaAdmin, Display, TEXT("Message: %s."), UTF8_TO_TCHAR(Result.error.message().c_str()));

}

void FKafkaAdminClientModule::DeleteTopics(TArray<FString>& Topics, int TimeoutMs)
{
}

void FKafkaAdminClientModule::ListTopics(int TimeoutMs)
{
}

void FKafkaAdminClientModule::DeleteRecords(const TTuple<FString, int32, int64>& TopicPartitionOffsets, int TimeoutMs)
{
}

const FString FKafkaAdminClientModule::GetKafkaConfigString(EKafkaAdminConfig KafkaConfig)
{
	return FString();
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FKafkaAdminClientModule, KafkaAdminClient)
