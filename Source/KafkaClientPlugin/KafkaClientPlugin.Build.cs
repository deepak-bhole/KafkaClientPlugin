// Copyright Epic Games, Inc. All Rights Reserved.

using System;
using System.IO;
using UnrealBuildTool;

public class KafkaClientPlugin : ModuleRules
{
	public KafkaClientPlugin(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		CppStandard = CppStandardVersion.Cpp17;

		PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
				Path.Combine(PluginDirectory,"Source/KafkaConsumerClient/Public"),
				Path.Combine(PluginDirectory,"Source/KafkaProducerClient/Public"),
				Path.Combine(PluginDirectory,"Source/KafkaAdminClient/Public")
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject"
				// ... add other public dependencies that you statically link with here ...
			}
			);
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Engine",
				"KafkaClientPluginLibrary",
				"KafkaConsumerClient",
				"KafkaProducerClient",
				"KafkaAdminClient"
				// ... add private dependencies that you statically link with here ...	
			}
			);
		bEnableExceptions = true;
		bUseRTTI = true;

	}
}
