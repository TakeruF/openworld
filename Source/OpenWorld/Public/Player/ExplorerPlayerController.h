#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ExplorerPlayerController.generated.h"

UCLASS()
class OPENWORLD_API AExplorerPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	void RestoreFromSaveAfterStartupDelay();
	void DebugSave();
	void DebugLoad();
};
