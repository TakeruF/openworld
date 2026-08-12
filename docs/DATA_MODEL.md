# Data Model

This document proposes a data-driven model for a multi-city Chinese city exploration simulator. Names are design-level suggestions until Unreal Engine is available.

Use DataAssets for objects with asset references and nested configuration. Use DataTables for searchable lists, indexes, and simple rows.

## ID Conventions

Use stable string or name IDs.

Examples:

```text
CityId = Beijing
RegionId = Beijing_Central
DistrictId = Beijing_Hutong_Prototype
BlockId = Beijing_Block_Prototype01
LandmarkId = Beijing_SubwayEntrance_Prototype01
TransitLineId = Beijing_Subway_Line01_Generic
AudioProfileId = Beijing_Daytime_Avenue
SignageProfileId = Beijing_Commercial_Generic
```

IDs should be stable even if display names change.

## CityDefinition

Purpose:

Top-level definition for one playable city.

Suggested type:

```text
UCityDefinition : UPrimaryDataAsset
```

Fields:

| Field | Type | Purpose |
| --- | --- | --- |
| `CityId` | `FName` | stable id |
| `DisplayName` | `FText` | localized city name |
| `Description` | `FText` | editor/design note |
| `DefaultMap` | soft map reference | first map to open |
| `DefaultSpawnBlockId` | `FName` | first block |
| `DefaultDistrictId` | `FName` | fallback district |
| `Regions` | array soft refs | available regions |
| `Districts` | array soft refs | city district definitions |
| `Landmarks` | array soft refs | city landmarks |
| `TransitLines` | array soft refs or DataTable rows | metro/bus lines |
| `DefaultAudioProfile` | soft ref | fallback city ambience |
| `DefaultSignageProfile` | soft ref | fallback sign rules |
| `DefaultLightingProfile` | soft ref | day/time/weather defaults |
| `BuildingStyleProfiles` | array soft refs | city architecture sets |
| `VegetationProfile` | soft ref | tree/plant defaults |
| `PCGProfile` | soft ref | city-level PCG defaults |

Example assets:

```text
DA_City_Beijing
DA_City_Shanghai
DA_City_Shenzhen
DA_City_Chengdu
```

## DistrictDefinition

Purpose:

Defines the style and generation defaults for a district or district type inside a city.

Suggested type:

```text
UDistrictDefinition : UPrimaryDataAsset
```

Fields:

| Field | Type | Purpose |
| --- | --- | --- |
| `DistrictId` | `FName` | stable id |
| `CityId` | `FName` | parent city |
| `RegionId` | `FName` optional | parent region |
| `DistrictType` | enum/name | Hutong, Avenue, Plaza, Commercial, etc. |
| `DisplayName` | `FText` | readable name |
| `RoadWidthRange` | float range | default road widths |
| `SidewalkWidthRange` | float range | default sidewalk widths |
| `BuildingHeightRange` | float range | default massing |
| `BuildingDensity` | float | 0..1 density hint |
| `PropDensity` | float | 0..1 prop hint |
| `SignDensity` | float | 0..1 sign hint |
| `VegetationDensity` | float | 0..1 vegetation hint |
| `BuildingStyleProfile` | soft ref | facade/material sets |
| `SignageProfile` | soft ref | district sign rules |
| `AudioProfile` | soft ref | ambient bed |
| `PCGProfile` | soft ref | prop/generation rules |
| `AllowedLandmarkTypes` | tag array | subway, gate, market, etc. |

Example assets:

```text
DA_District_Beijing_Hutong
DA_District_Beijing_Avenue
DA_District_Shanghai_LaneHouse
DA_District_Shenzhen_TechPark
DA_District_Chengdu_CommercialNeighborhood
```

## BlockDefinition

Purpose:

Defines a playable block or map chunk.

Suggested type:

```text
UBlockDefinition : UPrimaryDataAsset
```

Fields:

| Field | Type | Purpose |
| --- | --- | --- |
| `BlockId` | `FName` | stable id |
| `CityId` | `FName` | parent city |
| `RegionId` | `FName` optional | parent region |
| `DistrictId` | `FName` | primary district |
| `MapReference` | soft map reference | map/sublevel/cell |
| `BoundsMeters` | vector2/box | block extent |
| `OriginTransform` | transform | local block origin |
| `DefaultSpawnTransform` | transform | fallback player spawn |
| `LandmarkIds` | array `FName` | landmarks in block |
| `RoadSplineActors` | actor refs/tags later | layout inputs |
| `PCGSeed` | int | deterministic generation |
| `NeighborBlockIds` | array `FName` | expansion graph |
| `CompletionStatus` | enum | Draft, Playable, Polished |

v0.1 example:

```text
DA_Block_Beijing_Prototype01
CityId = Beijing
DistrictId = Beijing_HutongAvenue_Mixed
BoundsMeters = 300 x 300
```

## LandmarkDefinition

Purpose:

Defines an orientation anchor or meaningful place.

Suggested type:

```text
ULandmarkDefinition : UPrimaryDataAsset
```

Fields:

| Field | Type | Purpose |
| --- | --- | --- |
| `LandmarkId` | `FName` | stable id |
| `CityId` | `FName` | parent city |
| `DistrictId` | `FName` optional | parent district |
| `BlockId` | `FName` optional | parent block |
| `LandmarkType` | enum/name/tag | SubwayEntrance, Plaza, Gate, Market, Bridge |
| `DisplayName` | `FText` | readable name |
| `ActorClass` | soft class ref | actor to spawn/place |
| `Transform` | transform | if data-placed |
| `SignageProfileOverride` | soft ref | optional sign style |
| `AudioProfileOverride` | soft ref | optional sound zone |
| `MapIcon` | soft texture | optional later |
| `GameplayTags` | tag container | landmark categories |

Everyday landmarks are valid:

- subway entrance
- compound gate
- corner shop
- plaza sign
- street overpass

## TransitLineDefinition

Purpose:

Defines transit identity for subway/bus/tram-like systems. This is for atmosphere and navigation first, not full transit simulation.

Suggested type:

```text
UTransitLineDefinition : UPrimaryDataAsset
```

Fields:

| Field | Type | Purpose |
| --- | --- | --- |
| `TransitLineId` | `FName` | stable id |
| `CityId` | `FName` | parent city |
| `TransitType` | enum/name | Metro, Bus, BRT, Tram, Rail |
| `DisplayName` | `FText` | player-facing line name |
| `LineColor` | color | signage color |
| `StationLandmarkIds` | array `FName` | station entrances/stops |
| `SignageProfile` | soft ref | transit sign rules |
| `AudioProfile` | soft ref | station/entrance ambience |
| `IconSet` | soft ref | route symbols |

v0.1:

- only needs a generic subway entrance.
- line data can be a placeholder.

Future:

- multiple station exits
- city-specific metro sign styles
- transit map boards
- ambient announcements

## AudioProfile

Purpose:

Defines ambient sound for city, district, block, or landmark.

Suggested type:

```text
UAudioProfile : UPrimaryDataAsset
```

Fields:

| Field | Type | Purpose |
| --- | --- | --- |
| `AudioProfileId` | `FName` | stable id |
| `CityId` | `FName` optional | city override |
| `DistrictType` | name optional | district association |
| `BaseLoop` | sound ref | traffic/city bed |
| `DetailLoops` | array sound refs | crowd, bikes, shops, subway hum |
| `OneShots` | array sound refs | horns, crosswalk, announcements |
| `VolumeRange` | float range | randomization |
| `TimeOfDayVariants` | map | morning/day/evening/night |
| `WeatherVariants` | map | rain/wind/humid |

Examples:

```text
DA_Audio_Beijing_Avenue_Day
DA_Audio_Beijing_Hutong_Day
DA_Audio_Shanghai_Commercial_Evening
DA_Audio_Chengdu_Plaza_Day
```

## SignageProfile

Purpose:

Defines sign density, layout, colors, typography direction, and vocabulary for a city or district.

Suggested type:

```text
USignageProfile : UPrimaryDataAsset
```

Fields:

| Field | Type | Purpose |
| --- | --- | --- |
| `SignageProfileId` | `FName` | stable id |
| `CityId` | `FName` optional | city association |
| `DistrictType` | name optional | district association |
| `PrimaryColors` | color array | common sign colors |
| `AccentColors` | color array | accent palette |
| `SignDensity` | float | default density |
| `VerticalSignChance` | float | vertical board ratio |
| `AwningChance` | float | commercial awning ratio |
| `VocabularyTable` | DataTable ref | fictional sign terms |
| `FontSet` | soft refs | typography later |
| `SignboardMeshSet` | soft refs | mesh variants |
| `MaterialSet` | soft refs | sign materials |
| `ForbiddenTerms` | DataTable ref optional | avoid sensitive/real terms |

Rules:

- Use fictional names.
- Avoid real trademarks.
- Avoid politically sensitive real-world slogans.
- Chinese-language signage should be first-class, not decorative afterthought.
- Use English only where it makes sense for transit, malls, tech parks, or bilingual signs.

## SaveGame Extension

Current draft save data:

```text
MapName
PlayerLocation
PlayerRotation
```

Future multi-city save data:

```text
SaveVersion
CityId
RegionId
DistrictId
BlockId
MapName
PlayerLocation
PlayerRotation
LastLandmarkId optional
TimeOfDay optional
WeatherPreset optional
```

Do not remove current fields. Add hierarchy fields when the project has real city definitions.

## Data Loading Direction

Early:

- hard-reference one CityDefinition in GameMode or map settings.
- use one map.
- keep save/load simple.

Later:

- use Asset Manager for primary data assets.
- load city definitions by id.
- load block/map from city selection.
- stream blocks by World Partition or sublevels.

