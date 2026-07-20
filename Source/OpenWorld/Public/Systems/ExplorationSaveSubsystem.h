#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ExplorationSaveSubsystem.generated.h"

class APlayerController;
class UOpenWorldSaveGame;

UCLASS()
class OPENWORLD_API UExplorationSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool SavePlayer(APlayerController* PlayerController);

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool LoadPlayer(APlayerController* PlayerController);

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool HasSavedGame() const;

private:
	static constexpr const TCHAR* SlotName = TEXT("PlayerProgress");
	static constexpr int32 UserIndex = 0;

	FName GetCurrentMapName(const UWorld* World) const;
	bool RestorePlayerFromSave(APlayerController* PlayerController, const UOpenWorldSaveGame* Save) const;
	void PrintDebugMessage(const FString& Message, const FColor& Color) const;
};
