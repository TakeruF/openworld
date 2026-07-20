#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "OpenWorldSaveGame.generated.h"

UCLASS()
class OPENWORLD_API UOpenWorldSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 SaveVersion = 1;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	FName MapName = NAME_None;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	FVector PlayerLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	FRotator PlayerRotation = FRotator::ZeroRotator;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	bool bHasValidSave = false;
};
