// Copyright Epic Games, Inc. All Rights Reserved.

#include "KafkaClients.h"
#include "KafkaConsumerClient.h"
#include "KafkaProducerClient.h"
#include "KafkaAdminClient.h"

DEFINE_LOG_CATEGORY(LogKafkaClients);
#define LOCTEXT_NAMESPACE "FKafkaClientsModule"

FKafkaClientsModule* FKafkaClientsModule::KafkaClients = nullptr;


void FKafkaClientsModule::StartupModule()
{
	UE_LOG(LogKafkaClients, Display, TEXT("KafkaClientsModule Startup"));
	if (!KafkaClients)
		KafkaClients = this;
	else
		return;
	if (!KafkaConsumer) {
		FModuleManager::LoadModuleChecked<FKafkaConsumerClientModule>("KafkaConsumerClient");
		KafkaConsumer = MakeShared<FKafkaConsumerClientModule>(FKafkaConsumerClientModule::Get());
	}
	if (!KafkaProducer) {
		FModuleManager::LoadModuleChecked<FKafkaProducerClientModule>("KafkaProducerClient");
		KafkaProducer = MakeShared <FKafkaProducerClientModule>(FKafkaProducerClientModule::Get());
	}
	if (!KafkaAdmin) {
		FModuleManager::LoadModuleChecked<FKafkaAdminClientModule>("KafkaAdminClient");
		KafkaAdmin = MakeShared <FKafkaAdminClientModule>(FKafkaAdminClientModule::Get());
	}

}

void FKafkaClientsModule::ShutdownModule()
{

}

FKafkaClientsModule& FKafkaClientsModule::Get()
{
	if (KafkaClients == nullptr)
	{
		check(IsInGameThread());
		FModuleManager::LoadModuleChecked<FKafkaClientsModule>("FKafkaClientsModule");
	}
	check(KafkaClients);

	return *KafkaClients;
}


#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FKafkaClientsModule, KafkaClients)
