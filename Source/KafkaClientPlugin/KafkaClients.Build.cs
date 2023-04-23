// Copyright (c) 2023-2024 Dhriti Tech.

using System.IO;
using UnrealBuildTool;

public class KafkaClients : ModuleRules
{
	public KafkaClients(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		CppStandard = CppStandardVersion.Cpp17;

		PublicIncludePaths.AddRange(
			new string[] {
				Path.Combine(PluginDirectory,"Source/KafkaConsumerClient/Public"),
				Path.Combine(PluginDirectory,"Source/KafkaProducerClient/Public"),
				Path.Combine(PluginDirectory,"Source/KafkaAdminClient/Public")
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {

			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject"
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
			}
			);

		bEnableExceptions = true;
		bUseRTTI = true;

	}
}
