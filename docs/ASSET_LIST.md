# Asset List

This list separates the minimum v0.1 assets from later visual upgrades. The goal is to keep the first playable slice light and easy to replace.

Priority:

- P0: required for v0.1 readability
- P1: useful for v0.1 if cheap, otherwise v0.2
- P2: later polish

## v0.1 Minimum Assets

| Asset | Priority | Use | Placeholder |
| --- | --- | --- | --- |
| Ground plane | P0 | 300m x 300m block base | scaled cube or plane |
| Asphalt road | P0 | wide avenue and alley pavement | scaled cube with dark material |
| Sidewalk strip | P0 | walkable pedestrian edge | scaled cube with concrete material |
| Plaza floor | P0 | public square | scaled cube or plane with stone material |
| Tall apartment block | P0 | avenue skyline and compound massing | scaled box |
| Low hutong wall/building | P0 | alley identity | low scaled box |
| Commercial building | P0 | shop street massing | medium box |
| Subway entrance base | P0 | landmark and orientation point | boxes for stair opening/canopy |
| Subway sign pylon | P0 | recognizable transit cue | thin box or cylinder + sign box |
| Tree | P1 | avenue rhythm and square edge | cylinder trunk + sphere canopy |
| Street light | P1 | road detail | cylinder pole + small box lamp |
| Bench | P1 | plaza and sidewalk detail | boxes |
| Shop signboard | P1 | Chinese commercial street density, Beijing first | flat box on facade |
| PlayerStart marker | P0 | start test location | UE PlayerStart actor |
| Save/load test landmark | P0 | verify orientation restore | any distinct prop near square |

## v0.1 Materials

| Material | Priority | Use | Placeholder |
| --- | --- | --- | --- |
| `M_Road_Asphalt` | P0 | roads | dark gray flat material |
| `M_Sidewalk_Concrete` | P0 | sidewalks | light gray flat material |
| `M_Plaza_Stone` | P0 | square | light gray with tile lines later |
| `M_Building_Concrete` | P0 | apartment blocks | off-white or beige |
| `M_Building_GrayBrick` | P0 | hutong alleys | medium gray |
| `M_Window_Dark` | P1 | tower/window planes | dark blue-gray |
| `M_Sign_Red` | P1 | subway/shop signs | muted red |
| `M_Sign_Yellow` | P1 | shop accents | muted yellow |
| `M_Tree_Green` | P1 | tree canopy | green |
| `M_Bark` | P1 | tree trunk | brown-gray |

## Primitive Substitutions

Box works for:

- buildings
- walls
- roads
- sidewalks
- plaza floor
- signs
- benches
- subway canopy
- railings in early prototype
- storefront awnings
- bollards if narrow

Cylinder works for:

- street light poles
- tree trunks
- bollards
- rail posts
- sign posts

Sphere or simple low-poly mesh works for:

- tree canopy
- shrub placeholder

Plane works for:

- signs
- decals
- simple window panels
- road markings

## v0.2 Assets

| Asset | Priority | Use | Notes |
| --- | --- | --- | --- |
| Modular apartment facade | P1 | replace flat tower boxes | window/balcony rhythm |
| Modular hutong wall kit | P1 | improve alleys | wall, gate, door, roofline |
| Storefront kit | P1 | commercial street | glass, shutter, awning |
| Subway entrance kit | P1 | landmark polish | stairs, railings, canopy, sign |
| Road markings | P1 | avenue readability | lane lines, crosswalks |
| Curb mesh | P1 | road/sidewalk separation | reusable strips |
| Bollards | P1 | sidewalk detail | especially near subway |
| Trash bin | P1 | human scale | near shops and plaza |
| Bicycle placeholder | P1 | urban sidewalk detail, useful near transit and shops | cluster near subway/shop |
| Planter | P1 | plaza/subway edge | box + plants |
| Shop sign variants | P1 | commercial identity | fictional names |
| Street name sign | P2 | orientation | use fictional street names |
| Apartment compound gate | P1 | residential identity | simple arch or gatehouse |

## v0.3 Assets

| Asset | Priority | Use | Notes |
| --- | --- | --- | --- |
| District style data assets | P1 | PCG variation | hutong/avenue/commercial/plaza |
| Facade material variants | P1 | reduce repetition | concrete, brick, tile |
| Window grid decals/materials | P1 | tower detail | cheap visual upgrade |
| AC unit prop | P2 | alley/building detail | repeatable facade prop |
| Cable/pipe props | P2 | hutong detail | use sparingly |
| Street vendor prop set | P2 | commercial street | optional, no gameplay required |
| Ambient audio loops | P2 | place feel | traffic, crowd, subway hum |
| Lighting presets | P2 | mood variation | daytime/evening |
| Expansion block kit | P1 | grow city | adjacent block reuse |

## Asset Creation Order

Recommended order:

1. Flat materials for road, sidewalk, building, plaza.
2. Box building presets by height category.
3. Subway entrance placeholder.
4. Shop sign rectangles.
5. Tree placeholder.
6. Street light placeholder.
7. Bench placeholder.
8. Hutong wall/gate placeholder.
9. Apartment tower window material.
10. Storefront detail kit.

## Reuse Rules

- Every asset should work at prototype scale first.
- Prefer modular pieces over one-off hero props.
- Keep collision simple.
- Do not model interiors for v0.1.
- Avoid real brand names and real official signage text beyond generic subway-like symbols.
