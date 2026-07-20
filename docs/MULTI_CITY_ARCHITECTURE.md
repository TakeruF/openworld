# Multi-City Architecture

## Purpose

This repository should grow into a Chinese city exploration foundation. Beijing is the first playable target, but it must be represented as data and content, not as a hardcoded architecture boundary.

The main design rule:

```text
C++ provides generic city-experience systems.
DataAssets/DataTables describe each city.
Blueprints place, tune, and present each city.
```

## Hierarchy

Recommended hierarchy:

```text
City
  Region
    District
      Block
        Landmark
```

Supporting profiles:

```text
City
  AudioProfile
  SignageProfile
  TransitProfile
  BuildingStyleProfile
  VegetationProfile
  PCGProfile
```

## City

A City is the top-level playable identity.

Examples:

- Beijing
- Shanghai
- Shenzhen
- Chengdu
- Chongqing
- Guangzhou
- Xi'an
- Wuhan

City owns:

- display name
- city id
- default map
- default spawn
- available regions
- global art direction
- default audio profile
- default signage profile
- transit naming style
- building style sets
- climate/lighting defaults

Implementation direction:

- `UCityDefinition` DataAsset
- optional `DT_Cities` DataTable for index/search
- maps reference a CityDefinition rather than embedding city-specific constants

## Region

A Region is a large city area or thematic zone.

Examples:

Beijing:

- central avenue area
- hutong area
- residential compound area
- commercial street area

Shanghai:

- lane-house neighborhood
- commercial avenue
- riverside/high-rise district

Chengdu:

- neighborhood commercial street
- teahouse/plaza district
- green residential area

Region owns:

- region id
- parent city id
- district list
- global mood override
- audio override
- signage language/style override
- streaming or map references later

Implementation direction:

- `URegionDefinition` DataAsset if regions become substantial
- can be skipped in v0.1 and introduced in v0.3+
- do not block v0.1 on Region complexity

## District

A District is the primary art/gameplay style unit.

Examples:

- Hutong
- Avenue
- Plaza
- Commercial
- ApartmentCompound
- MetroNode
- Riverside
- TechPark
- OldTownGrid
- ElevatedRoad

District owns:

- district id
- district type
- density settings
- building height range
- road width defaults
- prop spacing
- sign density
- vegetation style
- audio bed
- PCG rules

Implementation direction:

- `UDistrictDefinition` DataAsset
- district types should be shared across cities where useful
- city-specific district definitions can override shared defaults

Example:

```text
DistrictType = Avenue
Beijing_Avenue_DistrictDefinition
Shanghai_Avenue_DistrictDefinition
Shenzhen_Avenue_DistrictDefinition
```

Each can share the Avenue logic but differ in materials, building sets, signage, and planting.

## Block

A Block is the smallest playable urban layout chunk.

For v0.1:

- one 300m x 300m block
- hand-authored or Blueprint-generated
- save/load tested here

For future expansion:

- each block references a City and District
- blocks can be streamed or World Partition cells later
- PCG inputs can be block-local

Block owns:

- block id
- parent city id
- parent district id
- map/sublevel reference
- approximate bounds
- road splines
- landmark references
- spawn points
- PCG seed
- block completion/validation status

Implementation direction:

- `UBlockDefinition` DataAsset
- `BP_CityBlock` or `BP_PrototypeCityBlock`
- map naming should include city id only for content, not for C++ class names

Example content names:

```text
L_Beijing_Block_Prototype01
DA_Block_Beijing_HutongAvenue_001
BP_CityBlock
```

## Landmark

A Landmark is any orientation anchor, not necessarily a famous monument.

Examples:

- subway entrance
- apartment gate
- plaza sculpture
- commercial arch
- bridge
- station exit
- distinctive tower
- neighborhood market

Landmark owns:

- landmark id
- display name
- type
- parent city/district/block
- transform or spawn reference
- signage profile override
- audio stinger or ambient emitter optional
- gameplay tags

Implementation direction:

- `ULandmarkDefinition` DataAsset
- `BP_LandmarkActor` base Blueprint
- landmark types should be generic

Important:

Do not reserve "landmark" only for tourist icons. In an exploration simulator, everyday landmarks are the player's navigation memory.

## Example City Differences

### Beijing

Likely profiles:

- hutong alleys
- broad avenues
- apartment compounds
- civic plazas
- gray brick and concrete palette
- strong metro entrance cues

### Shanghai

Likely profiles:

- plane-tree streets
- lane houses
- denser commercial facades
- more glass/contemporary skyline edges
- elevated roads in some districts

### Shenzhen

Likely profiles:

- newer roads
- tech park campuses
- glass towers
- cleaner sidewalks
- metro-heavy districts
- more contemporary signage

### Chengdu

Likely profiles:

- slower neighborhood streets
- teahouse edges
- humid greenery
- lower commercial rhythm in some areas
- relaxed plaza life

## Data-Driven City Differences

Use DataAssets for rich references:

- meshes
- materials
- sounds
- PCG graph references
- Blueprint classes
- maps
- soft object references

Use DataTables for broad tabular lists:

- city index
- district index
- transit lines
- signage vocabulary sets
- landmark metadata

Recommended split:

```text
DataAsset:
  DA_City_Beijing
  DA_City_Shanghai
  DA_District_Beijing_Hutong
  DA_District_Shanghai_LaneHouse

DataTable:
  DT_Cities
  DT_TransitLines
  DT_Landmarks
  DT_SignageTerms
```

## Folder Direction

Future content layout:

```text
Content/CityExperience/
  Core/
    Blueprints/
    Materials/
    PCG/
    UI/
  Cities/
    Beijing/
      Maps/
      Data/
      Blueprints/
      Materials/
      Audio/
      Signs/
    Shanghai/
      Maps/
      Data/
      Blueprints/
      Materials/
      Audio/
      Signs/
```

Current repository note:

Existing docs and draft C++ use `OpenWorld` and Beijing-inspired language. Do not mass-rename yet. The next real UE project should choose a generic module name and keep Beijing-specific content under data/content folders.

## Naming Replacement Candidates

Do not rename immediately. Track these as future cleanup candidates.

| Current Name | Issue | Future Direction |
| --- | --- | --- |
| `README` title: Beijing-Style City Explorer | too first-city specific | Chinese City Exploration Simulator |
| `MVP_SPEC.md` Beijing-focused title | first target only | Chinese City Explorer MVP, with Beijing as v0.1 city |
| `CITY_DESIGN_GUIDE.md` Beijing-inspired examples | okay as first city guide | split into shared city guide + Beijing style profile later |
| `ART_DIRECTION.md` Beijing-like signals | okay as first city art profile | add per-city art profile docs |
| `BeijingExplorer` suggested module name | too narrow | `OpenWorld`, `ChineseCity`, `CityExperience`, or `CityExplorer` |
| `UOpenWorldSaveGame` | acceptable but broad | `UCityExperienceSaveGame` later if project module changes |
| `BP_PrototypeCityBlock` | acceptable | `BP_CityBlockPrototype` or `BP_CityBlock` |
| `L_MVP_Block01` | acceptable but generic | `L_Beijing_Block_Prototype01` for content, generic classes for systems |
| `DA_DistrictStyle_Hutong` | city-neutral if type-based | keep shared, add `DA_District_Beijing_Hutong` for city-specific override |
| prompt template "Beijing-Style Art Direction" | first-city specific | "City Art Direction Profile" with Beijing as input |

## C++ Naming Direction

Keep core C++ generic:

```text
SaveGame
CityExperienceSubsystem
CityDefinition
DistrictDefinition
BlockDefinition
LandmarkDefinition
PlayerController
GameMode
```

Avoid:

```text
BeijingSaveGame
BeijingGameMode
BeijingPlayerController
BeijingCitySubsystem
```

City-specific names are fine for:

```text
DA_City_Beijing
L_Beijing_Block_Prototype01
BP_Landmark_Beijing_SubwayEntrance_A
M_Beijing_GrayBrick
```

## Blueprint Direction

Blueprints should be generic when behavior is reusable:

```text
BP_CityBlock
BP_RoadSpline
BP_LandmarkActor
BP_SubwayEntrance
BP_Signboard
BP_AmbientAudioZone
```

Blueprints may be city-specific when they encode visual style:

```text
BP_Beijing_SubwayEntranceStyle
BP_Shanghai_LaneHouseFacade
BP_Chengdu_TeahouseFront
```

## Save/Load Implications

Future save data should include:

- city id
- region id optional
- district id optional
- block id optional
- map name
- player location
- player rotation

Do not remove `MapName`, `PlayerLocation`, or `PlayerRotation`. Add city hierarchy fields when the project has real city definitions.

