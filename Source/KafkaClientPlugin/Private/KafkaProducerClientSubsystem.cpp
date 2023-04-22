// Fill out your copyright notice in the Description page of Project Settings.


#include "KafkaProducerClientSubsystem.h"
#include "KafkaProducerClient.h"


void UKafkaProducerClientSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	//not gonna change anything unless u mess up the ELoadingPhase
	FModuleManager::LoadModuleChecked<FKafkaClientsModule>("KafkaClients");
	KafkaClients = MakeShared<FKafkaClientsModule>(FKafkaClientsModule::Get());

	KafkaClients->GetProducer()->OnProduce().AddUObject(this, &UKafkaProducerClientSubsystem::OnNewMessageProduced);
}



void UKafkaProducerClientSubsystem::CreateProducerDefault(FString Servers, FString UserName, FString Password)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->CreateProducer(Servers, UserName, Password, TMap<FString, FString>(), true);
}

void UKafkaProducerClientSubsystem::CreateProducerStr(FString Servers, FString UserName, FString Password, TMap<FString, FString> Configuration)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->CreateProducer(Servers, UserName, Password, Configuration, true);
}

void UKafkaProducerClientSubsystem::CreateProducer(FString Servers, FString UserName, FString Password, TMap<EKafkaProducerConfig, FString> Configuration)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->CreateProducer(Servers, UserName, Password, Configuration, true);
}

void UKafkaProducerClientSubsystem::ProduceRecord(FString Topic, FString Value, int64 Id)
{
	if (KafkaClients->GetProducer())
		KafkaClients->GetProducer()->ProduceRecord(Topic, Value, Id);
}

void UKafkaProducerClientSubsystem::ProduceRecords(FString Topic, TMap<FString, int64> ValueIdPair)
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