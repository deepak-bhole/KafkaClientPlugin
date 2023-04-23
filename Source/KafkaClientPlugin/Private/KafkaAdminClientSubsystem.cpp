// Copyright (c) 2023-2024 Dhriti Tech.


#include "KafkaAdminClientSubsystem.h"
#include "KafkaAdminClient.h"

void UKafkaAdminClientSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	//not gonna change anything unless u mess up the ELoadingPhase
	FModuleManager::LoadModuleChecked<FKafkaClientsModule>("KafkaClients");
	KafkaClients = MakeShared<FKafkaClientsModule>(FKafkaClientsModule::Get());

}
void UKafkaAdminClientSubsystem::CreateAdminUsingEnumConfig(TMap<EKafkaAdminConfig, FString> Configuration)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateAdmin(Configuration);
}

void UKafkaAdminClientSubsystem::CreateAdminRaw(TMap<FString, FString> Configuration)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateAdmin(Configuration);
}

void UKafkaAdminClientSubsystem::CreateTopics(TArray<FString> Topics, int numPartitions, int replicationFactor, const TMap<FString, FString> topicConfig, int TimeoutMs)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateTopics(Topics, numPartitions, replicationFactor, topicConfig, TimeoutMs);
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






