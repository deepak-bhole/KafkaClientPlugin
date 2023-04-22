// Fill out your copyright notice in the Description page of Project Settings.


#include "KafkaAdminClientSubsystem.h"
#include "KafkaAdminClient.h"

void UKafkaAdminClientSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	//not gonna change anything unless u mess up the ELoadingPhase
	FModuleManager::LoadModuleChecked<FKafkaClientsModule>("KafkaClients");
	KafkaClients = MakeShared<FKafkaClientsModule>(FKafkaClientsModule::Get());

}
void UKafkaAdminClientSubsystem::CreateAdmin(FString Servers, FString UserName, FString Password, TMap<EKafkaAdminConfig, FString> Configuration)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateAdmin(Servers, UserName, Password, Configuration);
}

void UKafkaAdminClientSubsystem::CreateTopics(TArray<FString> Topics, int numPartitions, int replicationFactor, const TMap<FString, FString> topicConfig, int TimeoutMs)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateTopics(Topics, numPartitions, replicationFactor, topicConfig, TimeoutMs);
}

void UKafkaAdminClientSubsystem::CreateAdminTest(FString Servers, FString UserName, FString Password)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateAdmin(Servers, UserName, Password, TMap<EKafkaAdminConfig, FString>());
}

void UKafkaAdminClientSubsystem::CreateTopicsTest(TArray<FString> Topics, int numPartitions, int replicationFactor, int TimeoutMs)
{
	if (KafkaClients->GetAdmin())
		KafkaClients->GetAdmin()->CreateTopics(Topics, numPartitions, replicationFactor, TMap<FString, FString>(), TimeoutMs);
}



