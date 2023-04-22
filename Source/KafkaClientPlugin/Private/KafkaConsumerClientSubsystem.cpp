// Fill out your copyright notice in the Description page of Project Settings.


#include "KafkaConsumerClientSubsystem.h"
#include "KafkaConsumerClient.h"

void UKafkaConsumerClientSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	//not gonna change anything unless u mess up the ELoadingPhase
	FModuleManager::LoadModuleChecked<FKafkaClientsModule>("KafkaClients");
	KafkaClients = MakeShared<FKafkaClientsModule>(FKafkaClientsModule::Get());

	KafkaClients->GetConsumer()->OnNewMessage().AddUObject(this, &UKafkaConsumerClientSubsystem::OnNewMessageCallback);
	KafkaClients->GetConsumer()->OnError().AddUObject(this, &UKafkaConsumerClientSubsystem::OnConsumingError);
	KafkaClients->GetConsumer()->OnCommit().AddUObject(this, &UKafkaConsumerClientSubsystem::OnCommitCallback);
	KafkaClients->GetConsumer()->OnStop().AddUObject(this, &UKafkaConsumerClientSubsystem::OnStopConsuming);
}

void UKafkaConsumerClientSubsystem::Deinitialize()
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->StopConsuming();//kill the thread
}

void UKafkaConsumerClientSubsystem::CreateConsumerDefault(FString Servers, FString UserName, FString Password)
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->CreateConsumer(Servers, UserName, Password, TMap<FString, FString>());
}

void UKafkaConsumerClientSubsystem::CreateConsumer(FString Servers, FString UserName, FString Password, TMap<EKafkaConsumerConfig, FString> Configuration)
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->CreateConsumer(Servers, UserName, Password, Configuration);
}

void UKafkaConsumerClientSubsystem::CreateConsumerStr(FString Servers, FString UserName, FString Password, TMap<FString, FString> Configuration)
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->CreateConsumer(Servers, UserName, Password, Configuration);
}

void UKafkaConsumerClientSubsystem::Subscribe(TArray<FString> Topics, int Timeout)
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->Subscribe(Topics, Timeout);
}

void UKafkaConsumerClientSubsystem::Unsubscribe(int Timeout)
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->Unsubscribe(Timeout);
}

bool UKafkaConsumerClientSubsystem::Commit()
{
	if (KafkaClients->GetConsumer())
		return KafkaClients->GetConsumer()->Commit();
	else
		return false;
}

void UKafkaConsumerClientSubsystem::CommitAsync()
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->CommitAsync();
}

int32 UKafkaConsumerClientSubsystem::StartConsuming()
{
	if (KafkaClients->GetConsumer())
		return KafkaClients->GetConsumer()->StartConsuming();
	else
		return -1;
}

void UKafkaConsumerClientSubsystem::StopConsuming()
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->StopConsuming();
}

void UKafkaConsumerClientSubsystem::PauseConsuming()
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->PauseConsuming();
}

void UKafkaConsumerClientSubsystem::ResumeConsuming()
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->ResumeConsuming();
}

TArray<FString> UKafkaConsumerClientSubsystem::GetSubscription()
{
	if (KafkaClients->GetConsumer())
		return KafkaClients->GetConsumer()->GetSubscription();
	else
		return TArray<FString>();
}

void UKafkaConsumerClientSubsystem::SetGroupId(FString groupId)
{
	if (KafkaClients->GetConsumer())
		KafkaClients->GetConsumer()->SetGroupId(groupId);
}


TSharedPtr<FKafkaClientsModule> UKafkaConsumerClientSubsystem::GetKafkaClientPlugin()
{
	if (!KafkaClients)
		KafkaClients = MakeShared<FKafkaClientsModule>(FKafkaClientsModule::Get());

	return KafkaClients;
}

void UKafkaConsumerClientSubsystem::OnConsumingError(const FString& Error)
{
	OnConsumerError.Broadcast(Error);
}

void UKafkaConsumerClientSubsystem::OnNewMessageCallback(const TArray<FConsumerRecord>& Messages)
{
	OnNewMessage.Broadcast(Messages);
}

void UKafkaConsumerClientSubsystem::OnCommitCallback(const FConsumerCallback& Callback)
{
	OnCommit.Broadcast(Callback);
}

void UKafkaConsumerClientSubsystem::OnStopConsuming()
{
	OnConsumingStopped.Broadcast();
}
