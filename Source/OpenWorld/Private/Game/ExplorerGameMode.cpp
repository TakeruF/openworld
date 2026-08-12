#include "Game/ExplorerGameMode.h"

#include "GameFramework/Pawn.h"
#include "Player/ExplorerPlayerController.h"
#include "UObject/ConstructorHelpers.h"

AExplorerGameMode::AExplorerGameMode()
{
	PlayerControllerClass = AExplorerPlayerController::StaticClass();

	static ConstructorHelpers::FClassFinder<APawn> ThirdPersonPawnClass(
		TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));

	if (ThirdPersonPawnClass.Succeeded())
	{
		DefaultPawnClass = ThirdPersonPawnClass.Class;
	}
}
