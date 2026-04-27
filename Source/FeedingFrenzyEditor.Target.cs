// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class FeedingFrenzyEditorTarget : TargetRules
{
	public FeedingFrenzyEditorTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.AddRange( new string[] { "FeedingFrenzy" } );
		bOverrideBuildEnvironment = true;
	}
}
