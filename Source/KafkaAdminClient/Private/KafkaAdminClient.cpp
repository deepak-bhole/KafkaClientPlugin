// Copyright Epic Games, Inc. All Rights Reserved.

#include "KafkaAdminClient.h"
#include "Core.h"
#include "Modules/ModuleManager.h"
#include "Interfaces/IPluginManager.h"

#define LOCTEXT_NAMESPACE "FKafkaAdminClientModule"

void FKafkaAdminClientModule::StartupModule()
{
	/*UE_LOG(LogKafkaAdmin, Display, TEXT("KafkaAdminClient Startup"));
	if (!AdminSingleton)
		FKafkaAdminClientModule::AdminSingleton = this;*/
	
}

void FKafkaAdminClientModule::ShutdownModule()
{
	/*UE_LOG(LogKafkaAdmin, Display, TEXT("KafkaAdmin Shutdown"));
	if (Admin)
	{
		Admin->close();
		delete Admin;
		Admin = nullptr;
	}
	if (KafkaAdminProps)
	{
		delete KafkaAdminProps;
		KafkaAdminProps = nullptr;
	}*/

}

void FKafkaAdminClientModule::CreateAdmin(FString Servers, FString UserName, FString Password, TMap<EKafkaAdminConfig, FString> Configuration)
{
}

void FKafkaAdminClientModule::CreateTopics(FString Servers, FString UserName, FString Password, const TMap<EKafkaAdminConfig, FString>& Configurationconst, TArray<FString>& Topics, int numPartitions, int replicationFactor, int TimeoutMs)
{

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
