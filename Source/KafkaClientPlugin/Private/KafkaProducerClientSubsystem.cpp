// Copyright (c) 2023-2024 Dhriti Tech.


#include "KafkaProducerClientSubsystem.h"
#include "KafkaProducerClient.h"


void UKafkaProducerClientSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	//not gonna change anything unless u mess up the ELoadingPhase
	FModuleManager::LoadModuleChecked<FKafkaClientsModule>("KafkaClients");
	KafkaClients = MakeShared<FKafkaClientsModule>(FKafkaClientsModule::Get());

	KafkaClients->GetProducer()->OnProduce().AddUObject(this, &UKafkaProducerClientSubsystem::OnNewMessageProduced);
}

void UKafkaProducerClientSubsystem::CreateProducerRaw(TMap<FString, FString> Configuration, bool bAutoEventPool)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->CreateProducer(Configuration, bAutoEventPool);
}

void UKafkaProducerClientSubsystem::CreateProducerUsingEnumConfig(TMap<EKafkaProducerConfig, FString> Configuration,bool bAutoEventPool)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->CreateProducer(Configuration, bAutoEventPool);
}

void UKafkaProducerClientSubsystem::ProduceRecordSingleValue(FString Topic, FString Value, int64 Id)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->ProduceRecord(Topic, Value, Id);
}

void UKafkaProducerClientSubsystem::ProduceRecordsMap(FString Topic, TMap<FString, int64> ValueIdPair)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->ProduceRecords(Topic, ValueIdPair);
}

void UKafkaProducerClientSubsystem::ProduceRecordStruct(FProducerRecord Record)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->ProduceRecord(Record);
}

void UKafkaProducerClientSubsystem::ProduceRecordsStruct(TArray<FProducerRecord> Records)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->ProduceRecords(Records);
}

void UKafkaProducerClientSubsystem::PurgeMessages()
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->Purge();
}

void UKafkaProducerClientSubsystem::FlushProducer()
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->Flush();
}

void UKafkaProducerClientSubsystem::OnNewMessageProduced(const FProducerCallback& Callback)
{
	OnMessageProduced.Broadcast(Callback);
}