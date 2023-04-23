// Copyright (c) 2023-2024 Dhriti Tech.


#include "KafkaAdminClientSubsystem.h"
#include "KafkaAdminClient.h"

void UKafkaAdminClientSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	//not gonna change anything unless u mess up the ELoadingPhase
	FModuleManager::LoadModuleChecked<FKafkaClientsModule>("KafkaClients");
	KafkaClients = MakeShared<FKafkaClientsModule>(FKafkaClientsModule::Get());

}
void UKafkaAdminClientSubsystem::CreateAdmin(FString Servers, FString UserName, FString Password, TMap<FString, FString> Configuration)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateAdmin(Servers, UserName, Password, Configuration);
}

void UKafkaAdminClientSubsystem::CreateTopics(TArray<FString> Topics, int numPartitions, int replicationFactor, const TMap<FString, FString> topicConfig, int TimeoutMs)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateTopics(Topics, numPartitions, replicationFactor, topicConfig, TimeoutMs);
}

void UKafkaAdminClientSubsystem::CreateAdminTest(FString Servers, FString UserName, FString Password, TMap<FString, FString> Configuration)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateAdmin(Servers, UserName, Password, TMap<FString, FString>());
}

void UKafkaAdminClientSubsystem::CreateTopicsTest(TArray<FString> Topics, int numPartitions, int replicationFactor, int TimeoutMs)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateTopics(Topics, numPartitions, replicationFactor, TMap<FString, FString>(), TimeoutMs);
}

void UKafkaAdminClientSubsystem::DeleteTopics(TArray<FString> Topics, int TimeoutMs)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->DeleteTopics(Topics, TimeoutMs);
}

const TArray<FString> UKafkaAdminClientSubsystem::ListTopics(int TimeoutMs)
{
	TArray<FString> Result;
	if (KafkaClients->GetAdmin())
		Result = KafkaClients->GetAdmin()->ListTopics(TimeoutMs);
	return Result;
}

void UKafkaAdminClientSubsystem::DeleteRecords(FString Topic, int32 Partition, int64 Offsets, int TimeoutMs)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->DeleteRecords(Topic, Partition, Offsets, TimeoutMs);
}






