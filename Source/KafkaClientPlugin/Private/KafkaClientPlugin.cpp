// Copyright Epic Games, Inc. All Rights Reserved.

#include "KafkaClientPlugin.h"
#include "Core.h"
#include "Modules/ModuleManager.h"
#include "Interfaces/IPluginManager.h"

#define LOCTEXT_NAMESPACE "FKafkaClientPluginModule"

void FKafkaClientPluginModule::StartupModule()
{
	
}

void FKafkaClientPluginModule::ShutdownModule()
{

}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FKafkaClientPluginModule, KafkaClientPlugin)
