# Project Vision

## Mission

Build a reusable Unreal Engine foundation for exploring modern Chinese cities on foot.

The project is not a combat game, quest game, driving game, or tourism checklist. Its core purpose is to recreate the feeling of moving through contemporary Chinese urban space: broad roads, dense residential compounds, narrow alleys, transit entrances, commercial streets, plazas, signs, sounds, and local rhythms.

The first implementation target is a Beijing-inspired city block. The long-term foundation should support multiple cities and regions.

## Vision

The player should be able to choose a city, enter a district, and walk through a believable urban environment that communicates where they are through atmosphere rather than exposition.

Future cities could include:

- Beijing: hutong contrast, broad avenues, apartment compounds, civic scale.
- Shanghai: lane houses, plane-tree streets, dense commercial facades, elevated roads.
- Shenzhen: newer districts, tech parks, wide boulevards, glass towers, metro-heavy movement.
- Chengdu: slower street tempo, teahouse edges, humid greenery, neighborhood commerce.
- Chongqing: vertical terrain, stairs, bridges, layered roads, dense hillside neighborhoods.
- Guangzhou: subtropical planting, arcade streets, older commercial fabric, river edges.
- Xi'an: historic grid references, city wall influence, northwest material palette.

These are not promises for immediate production. They are examples of why the foundation must not become Beijing-only.

## Design Principles

### Atmosphere Before Graphics

The first job is to make the city feel right at walking speed.

Atmosphere comes from:

- street proportions
- building massing
- sidewalk rhythm
- signage density
- transit cues
- sound beds
- vegetation
- material contrast
- route choices
- landmarks

High-resolution assets are valuable later, but a readable block with strong composition is more important than polished props without a coherent urban feeling.

### Chinese First

The project should start from Chinese urban logic rather than reskinning a generic western city.

Prioritize:

- metro entrances and transit signage
- apartment compounds
- perimeter walls and gates
- dense shopfront signs
- mixed old/new street fabric
- large road sections with pedestrian edges
- local vegetation and street furniture
- regional differences between cities

Avoid:

- American suburb layouts
- European old-town proportions as default
- generic cyberpunk neon as the primary identity
- decorative "Chinatown" shorthand
- palace motifs as the main urban language

### Living City

The city should feel inhabited even before complex simulation exists.

Early signals:

- benches placed where people would pause
- bikes near transit and shops
- signs at believable heights
- storefront variation
- ambient traffic and crowd sounds
- lit windows or signs later
- repeated but imperfect prop rhythms

Long-term living-city features may include crowds, traffic, weather, time-of-day, and small ambient events. They should support exploration atmosphere, not become quest mechanics by default.

### Authenticity Over Gameplay

The project should favor spatial authenticity over conventional game loops.

Default exclusions:

- combat
- loot
- quest markers
- enemy encounters
- score systems
- artificial collectibles

Useful interactions may still exist if they deepen place:

- ride or enter transit later
- read a sign or map board
- sit on a bench
- change time of day
- take photos
- save at current position

### Prototype Wide, Polish Deep

First, prove the whole pipeline across a small but complete slice:

- city definition
- district definition
- block layout
- player traversal
- save/load
- prototype art
- PCG props
- audio profile
- signage profile

Then polish deeply in one block before expanding to many blocks. Wide prototypes prevent architectural dead ends; deep polish prevents the world from becoming a hollow layout.

## Product Identity

Working identity:

```text
Chinese City Exploration Simulator
```

Possible code-facing names:

```text
OpenWorld
ChineseCity
CityExperience
CityExplorer
UrbanExperience
```

Avoid making the top-level project identity Beijing-specific. Beijing-specific names should appear in data assets, map names, and first-city content folders, not in the core architecture.

## First MVP North Star

The first MVP succeeds when a player can walk through a compact Beijing-inspired block and immediately understand:

- this is a modern Chinese city
- this first city is Beijing-like
- the city has districts and landmarks
- the player can leave and resume from the same position
- the design could expand to another Chinese city without rewriting core systems

