# City Expansion Guide

This guide describes how to add new Chinese cities, districts, signage, audio, transit, and building styles without rewriting core systems.

Beijing remains the first implementation target. New cities should follow the same data-driven pattern.

## Add a New City

Example: Shanghai.

1. Create city content folders:

```text
Content/CityExperience/Cities/Shanghai/
  Maps/
  Data/
  Blueprints/
  Materials/
  Audio/
  Signs/
  PCG/
```

2. Create a CityDefinition:

```text
DA_City_Shanghai
CityId = Shanghai
DisplayName = Shanghai
DefaultMap = L_Shanghai_Block_Prototype01
DefaultAudioProfile = DA_Audio_Shanghai_Default_Day
DefaultSignageProfile = DA_Signage_Shanghai_Default
```

3. Create initial DistrictDefinitions:

```text
DA_District_Shanghai_LaneHouse
DA_District_Shanghai_CommercialAvenue
DA_District_Shanghai_Riverside
```

4. Create one BlockDefinition:

```text
DA_Block_Shanghai_Prototype01
BoundsMeters = 300 x 300
DistrictId = Shanghai_LaneHouseCommercial_Mixed
```

5. Create one prototype map:

```text
L_Shanghai_Block_Prototype01
```

6. Reuse generic Blueprint classes:

```text
BP_CityBlock
BP_RoadSpline
BP_LandmarkActor
BP_SubwayEntrance
BP_Signboard
BP_AmbientAudioZone
```

7. Add city-specific visual style only where needed:

```text
BP_Shanghai_LaneHouseFacade
M_Shanghai_LaneWall
DA_Signage_Shanghai_Commercial
DA_Audio_Shanghai_Commercial_Day
```

## Add a New District Type

Example: `TechPark`.

1. Define the district type:

```text
DistrictType = TechPark
```

2. Create shared design notes:

```text
wide sidewalks
glass/metal mid-rise buildings
clean signage
campus setbacks
less dense small shopfronts
more transit/bus stop cues
```

3. Create city-specific district data:

```text
DA_District_Shenzhen_TechPark
DA_District_Shanghai_TechCampus optional
```

4. Define PCG settings:

```text
TreeSpacing = 1200..1800uu
LightSpacing = 2000..2600uu
BenchSpacing = 3000..5000uu
BuildingHeightRange = 3000..9000uu
BuildingSetback = 1000..3000uu
SignDensity = LowMedium
```

5. Add building style profile:

```text
DA_BuildingStyle_Shenzhen_TechPark
```

6. Add signage profile:

```text
DA_Signage_Shenzhen_TechPark
```

7. Add audio profile:

```text
DA_Audio_Shenzhen_TechPark_Day
```

## Change Signage by City

Use SignageProfile.

City-level default:

```text
DA_Signage_Beijing_Default
DA_Signage_Shanghai_Default
DA_Signage_Shenzhen_Default
DA_Signage_Chengdu_Default
```

District override:

```text
DA_Signage_Beijing_Hutong
DA_Signage_Beijing_Commercial
DA_Signage_Shanghai_LaneHouse
DA_Signage_Shenzhen_TechPark
```

Vary:

- sign density
- sign colors
- vertical sign chance
- awning chance
- bilingual chance
- transit sign style
- fictional vocabulary
- signboard mesh set

Rules:

- Chinese should be first-class in sign planning.
- Use fictional business names.
- Avoid real brand names.
- Avoid sensitive real-world slogans.
- Keep signage readable as shapes during prototype.

## Change Audio by City

Use AudioProfile.

City-level defaults:

```text
DA_Audio_Beijing_Default_Day
DA_Audio_Shanghai_Default_Day
DA_Audio_Shenzhen_Default_Day
DA_Audio_Chengdu_Default_Day
```

District overrides:

```text
DA_Audio_Beijing_Hutong_Day
DA_Audio_Beijing_Avenue_Day
DA_Audio_Shanghai_Commercial_Evening
DA_Audio_Chengdu_Plaza_Day
```

Vary:

- traffic density
- crowd bed
- bicycle/scooter details
- subway hum
- shopfront ambience
- announcements
- rain/humidity layer
- evening activity level

Implementation direction:

- v0.1: no audio required or one simple city bed.
- v0.2: add district audio zones.
- v0.3: add city-specific AudioProfiles.

## Change Transit by City

Use TransitLineDefinition and transit landmark styles.

City transit data:

```text
DA_TransitLine_Beijing_Generic01
DA_TransitLine_Shanghai_Generic01
DA_TransitLine_Shenzhen_Generic01
```

Transit landmarks:

```text
DA_Landmark_Beijing_SubwayEntrance_Prototype01
DA_Landmark_Shanghai_MetroEntrance_Prototype01
DA_Landmark_Shenzhen_MetroEntrance_Prototype01
```

Vary:

- line colors
- entrance canopy design
- pylon shape
- bilingual sign ratios
- station ambience
- surrounding props

For early prototypes, use generic line names and fictional station names.

## Change Building Style by City

Use BuildingStyleProfile or district-specific building style references.

Beijing:

- gray brick hutong walls
- apartment compounds
- broad civic avenues
- concrete/off-white towers

Shanghai:

- lane-house facades
- plane-tree streets
- denser commercial signage
- glass skyline edges

Shenzhen:

- glass towers
- newer road materials
- tech campus setbacks
- cleaner signage

Chengdu:

- greener street edges
- neighborhood commerce
- teahouse frontage
- warmer material accents

Implementation direction:

- v0.1: box meshes with material differences.
- v0.2: modular facade sets.
- v0.3: PCG selects facade/building sets from district profile.

## Add a New Block in an Existing City

1. Choose parent city:

```text
CityId = Beijing
```

2. Choose district:

```text
DistrictId = Beijing_Avenue
```

3. Create BlockDefinition:

```text
DA_Block_Beijing_Avenue_002
```

4. Create map/sublevel:

```text
L_Beijing_Block_Avenue_002
```

5. Add road splines and landmarks.
6. Assign district style to road splines.
7. Run or configure PCG.
8. Add the new block to the CityDefinition or RegionDefinition.
9. Test traversal and save/load.

## Recommended Expansion Order

1. Finish Beijing-inspired v0.1 block.
2. Add data fields for `CityId`, `DistrictId`, and `BlockId`.
3. Create Beijing CityDefinition and DistrictDefinitions.
4. Convert block layout references to BlockDefinition.
5. Add one adjacent Beijing block.
6. Add one visually different district inside Beijing.
7. Only then add a second city prototype.

Reason:

A second city is useful only after the first city's data path proves that differences are truly data-driven.

## New City Done Conditions

A new city prototype is accepted when:

- it has a CityDefinition
- it has at least one DistrictDefinition
- it has at least one BlockDefinition
- it has one playable map
- it uses generic C++ systems
- it has city-specific signage and audio profiles, even if placeholder
- it does not require renaming core classes
- save/load can identify the city or at least preserve the map and position

