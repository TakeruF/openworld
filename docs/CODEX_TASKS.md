# Codex Tasks

This file lists useful tasks before and after Unreal Engine is installed, plus prompt templates for Codex or Claude.

## Before UE Is Installed

Useful tasks:

- Refine MVP scope.
- Keep architecture documentation current.
- Design city block layouts in markdown.
- Draft SaveGame data structures.
- Draft migration checklists.
- Prepare naming conventions.
- Prepare asset lists.
- Prepare PCG graph designs.
- Prepare manual test plans.
- Review C++ draft code for obvious UE API issues.
- Decide final project/module name.

Do not spend time on:

- Editor-only Blueprint work.
- Material tuning.
- PCG graph authoring.
- UnrealBuildTool debugging.
- Asset import settings.
- Performance profiling.

## After UE Is Installed

First tasks:

1. Create real UE5 Third Person C++ project.
2. Compile untouched template project.
3. Copy save/load classes.
4. Fix module API macro if needed.
5. Compile again.
6. Create `BP_ExplorerGameMode`.
7. Assign Default Pawn and PlayerController.
8. Make a simple test floor map.
9. Verify F5/F9 save/load.
10. Verify startup restore.

Second tasks:

1. Create 300m x 300m prototype block.
2. Add avenue, alleys, square, subway entrance, and box buildings.
3. Tune player movement and camera.
4. Add debug UI.
5. Add PCG trees, lights, and benches.
6. Commit v0.1.

Third tasks:

1. Improve materials.
2. Add signboards and storefronts.
3. Add apartment compound.
4. Add hutong details.
5. Add ambient audio.
6. Split expansion blocks or evaluate World Partition.

## Prompt Template: Save/Load Migration

```text
We now have a real UE5 Third Person C++ project named <ProjectName>.
Please migrate the save/load draft from this repository into the real project.

Requirements:
- Save PlayerLocation, PlayerRotation, and MapName.
- F5 saves.
- F9 loads.
- On BeginPlay, restore after 0.2 seconds if save data exists.
- Keep C++ responsibilities limited to SaveGame, GameInstanceSubsystem, PlayerController, and GameMode.
- Do not touch PCG or city generation yet.
- Build the project if UnrealBuildTool is available.
- Report any compile errors with file/line references.
```

## Prompt Template: Code Review Before Build

```text
Review the UE5 C++ save/load code in Source/<ModuleName>.
Act as a code reviewer.

Focus on:
- Unreal API correctness.
- missing includes or module dependencies.
- lifecycle issues around BeginPlay and pawn possession.
- map loading behavior.
- input binding risks.
- SaveGame versioning concerns.

Do not implement city generation.
Give findings first, ordered by severity.
```

## Prompt Template: v0.1 City Block Blueprint Plan

```text
Design the Blueprint implementation for BP_PrototypeCityBlock.

Target:
- 300m x 300m block.
- one wide avenue.
- two hutong-style alleys.
- one square.
- one subway entrance.
- box mesh buildings.

Please provide:
- actor components.
- exposed variables.
- Construction Script logic.
- dimensions in Unreal units.
- placement coordinates.
- manual verification steps.

Do not use PCG yet.
```

## Prompt Template: PCG Roadside Props

```text
Design PCG graphs for v0.1 roadside props.

Target props:
- trees.
- street lights.
- benches.

Inputs:
- BP_RoadSpline.
- road width.
- sidewalk width.
- district style.

Please provide:
- PCG graph breakdown.
- point spacing.
- exclusion rules.
- asset placeholders.
- testing steps.

Keep the design simple enough for a first UE5 PCG implementation.
```

## Prompt Template: City Art Direction Profile

```text
Create an art direction checklist for a Chinese city block.

First target city:
<Beijing / Shanghai / Shenzhen / Chengdu / other>

Include:
- avenue.
- hutong alleys.
- apartment compound.
- subway entrance.
- shopping street.
- public square.
- materials.
- props.
- signs.
- lighting.

Keep it suitable for a prototype that starts with box meshes.
```

## Prompt Template: v0.1 Acceptance Testing

```text
Create a manual QA checklist for v0.1.

Must verify:
- third-person walking.
- F5 save.
- F9 load.
- startup restore after 0.2 seconds.
- map name restore.
- no-save behavior.
- player rotation restore.
- basic 300m x 300m block readability.

Include expected results and failure notes.
```

## Naming Conventions

C++:

```text
UOpenWorldSaveGame
UExplorationSaveSubsystem
AExplorerPlayerController
AExplorerGameMode
```

Future generic alternatives if the module is renamed:

```text
UCityExperienceSaveGame
UCityExperienceSaveSubsystem
ACityExplorerPlayerController
ACityExperienceGameMode
```

Blueprint:

```text
BP_ExplorerCharacter
BP_ExplorerGameMode
BP_ExplorerPlayerController
BP_PrototypeCityBlock
BP_RoadSpline
BP_SubwayEntrance
```

Maps:

```text
L_MVP_Block01
L_Test_SaveLoad
```

PCG:

```text
PCG_RoadsideProps
PCG_StreetTrees
PCG_Benches
```

Data assets:

```text
DA_City_Beijing
DA_DistrictStyle_Hutong
DA_DistrictStyle_Avenue
DA_DistrictStyle_Commercial
DA_DistrictStyle_Plaza
```
