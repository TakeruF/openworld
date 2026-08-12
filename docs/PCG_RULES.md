# PCG Rules

This document assumes PCG placement is driven by road spline actors such as `BP_RoadSpline`.

PCG is not required for the save/load slice. When introduced, start with trees, street lights, and benches before generating buildings.

## Inputs

Each road spline should provide:

- spline path
- road width
- sidewalk width
- district style
- prop enable flags
- optional exclusion volumes

Recommended `DistrictStyle` values:

```text
Hutong
Avenue
Plaza
Commercial
```

## General Placement Rules

Coordinate assumptions:

- road spline follows the center of the road or alley
- left/right offsets are computed from spline tangent
- road edge = `RoadWidth / 2`
- sidewalk prop line = `RoadWidth / 2 + SidewalkWidth * 0.5`

Collision and readability:

- keep a clear walking path at least 250uu wide
- avoid placing props within 300uu of intersections
- avoid placing large props in front of subway stairs
- remove overlapping points by minimum distance
- use random rotation only where it looks natural

## Trees

Use:

- avenue rhythm
- plaza edge shade
- occasional hutong greenery

Base rules:

| District | Spacing | Offset | Randomness | Notes |
| --- | ---: | ---: | ---: | --- |
| Avenue | 1000-1200uu | sidewalk outer half | low | regular rows |
| Plaza | 900-1400uu | plaza edge | medium | clusters allowed |
| Commercial | 1200-1800uu | sidewalk edge | medium | avoid shop doors |
| Hutong | 1800-3500uu | small pockets | high | sparse and irregular |

Minimum distance:

```text
tree-tree: 700uu
tree-street light: 250uu
tree-building entrance: 400uu
tree-subway entrance: 600uu
```

v0.1 placeholder:

- cylinder trunk
- sphere canopy

## Street Lights

Use:

- avenue readability
- plaza edge
- commercial street rhythm

Base rules:

| District | Spacing | Offset | Pattern |
| --- | ---: | ---: | --- |
| Avenue | 1800-2400uu | near curb | regular |
| Plaza | 2200-3000uu | perimeter | regular/edge |
| Commercial | 1600-2200uu | near curb | semi-regular |
| Hutong | 2500-4000uu | wall/edge | sparse |

Minimum distance:

```text
light-light: 1200uu
light-tree: 250uu
light-bench: 200uu
light-road center: RoadWidth / 2 + 100uu minimum
```

v0.1 placeholder:

- cylinder pole
- small box lamp

## Benches

Use:

- plaza edges
- building setbacks
- quiet sidewalk pauses

Base rules:

| District | Spacing | Placement | Notes |
| --- | ---: | --- | --- |
| Plaza | 1800-3000uu | perimeter | face plaza center |
| Avenue | 3500-6000uu | setback or tree gaps | sparse |
| Commercial | 3000-5000uu | near storefront gaps | low count |
| Hutong | 4000-8000uu | pocket spaces only | very sparse |

Minimum distance:

```text
bench-bench: 1200uu
bench-tree: 300uu
bench-subway stair: 700uu
bench-walking centerline: 250uu
```

v0.1 placeholder:

- 3 boxes: seat, back, legs

## Signboards

Use:

- commercial identity
- subway entrance readability
- apartment compound entrance
- street orientation

Base rules:

| District | Density | Placement |
| --- | --- | --- |
| Commercial | high | storefront facade |
| Avenue | medium | large building fronts, subway, street signs |
| Hutong | low-medium | wall signs and small shops |
| Plaza | low | info board, subway sign |

Spacing:

```text
commercial facade sign every 600-1200uu
avenue large sign every 3000-6000uu
hutong wall sign every 2500-5000uu
```

Rules:

- never use real brand names
- keep signs clear of doors unless intentionally above them
- vary horizontal and vertical rectangles
- red is an accent, not every sign

v0.1 placeholder:

- flat boxes on building facades

## Bicycles

Use:

- subway entrance clusters
- shop street edges
- apartment compound gates

Base rules:

| District | Density | Placement |
| --- | --- | --- |
| Subway/Plaza | medium | near entrance but not blocking |
| Commercial | medium | storefront edges |
| Hutong | low | wall edges |
| Avenue | low | near gates/stops |

Spacing:

```text
cluster every 3000-8000uu where enabled
cluster size 3-8 bikes later
placeholder footprint 300-900uu
```

v0.1 placeholder:

- low thin boxes or skip entirely

## Buildings

Building PCG should wait until road, save/load, and simple block layout are working. For v0.1, hand-placed boxes are acceptable.

When introduced:

| District | Height | Density | Setback |
| --- | ---: | --- | ---: |
| Avenue | 6000-12000uu | medium | 500-1500uu |
| Hutong | 400-1200uu | high | 0-150uu |
| Commercial | 800-2400uu | high | 0-300uu |
| Plaza | 1200-6000uu | medium | 500-2000uu |

Rules:

- keep building footprints out of roads and sidewalks
- preserve plaza open area
- avoid blocking alley exits
- randomize height within district range
- use district material sets

v0.1 placeholder:

- hand-placed boxes

v0.2 PCG:

- generate building candidate points or lots
- assign height from district style
- spawn box or modular building actor

## DistrictStyle Differences

### Avenue

Character:

- broad
- regular
- tall
- organized

PCG settings:

```text
TreeSpacing = 1100uu
LightSpacing = 2200uu
BenchSpacing = 5000uu
SignDensity = Medium
BuildingHeightRange = 6000..12000uu
BuildingSetback = 500..1500uu
```

### Hutong

Character:

- narrow
- irregular
- low
- gray brick

PCG settings:

```text
TreeSpacing = 2500uu
LightSpacing = 3500uu
BenchSpacing = 7000uu
SignDensity = LowMedium
BuildingHeightRange = 400..1200uu
BuildingSetback = 0..150uu
Randomness = High
```

### Plaza

Character:

- open
- landmark-driven
- edge detail

PCG settings:

```text
TreeSpacing = 1200uu on edges
LightSpacing = 2600uu on perimeter
BenchSpacing = 2200uu on perimeter
SignDensity = Low
KeepCenterClear = true
```

### Commercial

Character:

- dense signs
- human scale
- storefront rhythm

PCG settings:

```text
TreeSpacing = 1500uu
LightSpacing = 1800uu
BenchSpacing = 4000uu
SignDensity = High
BuildingHeightRange = 800..2400uu
BuildingSetback = 0..300uu
BikeClusterDensity = Medium
```

## PCG Implementation Order

1. `BP_RoadSpline` exposes width and district style.
2. PCG graph samples points along spline.
3. Offset points to sidewalk lines.
4. Spawn tree placeholders.
5. Add street light placeholders.
6. Add bench placeholders.
7. Add exclusion near intersections and subway entrance.
8. Add signboards to commercial facades.
9. Add bicycle clusters.
10. Add building generation only after hand-authored block works.

