# Changelog

## 1.3.13

- Fixed grass showing through foundations for players on a dedicated server or joining a multiplayer game. Foundations sent from the server are now picked up too (thanks DryTaste, #6; reported in #7).
- Rotated foundations now clear grass along their actual edges instead of a square around them.
- Grouped nearby foundation updates so a burst of placements triggers one grass refresh.

## 1.3.12

- Checked only nearby buildings when deciding whether a placed or removed piece was already covered, so large blueprints no longer cost more as the save grows.
- Dropped hidden-foliage records for foliage that has streamed out, which 1.3.11 kept for the rest of the session.
- Gave conveyor belts, pipes, hypertubes and railway tracks their own footprint per shape instead of reusing the first one placed of each type.

## 1.3.11

- Limited building-change foliage reconciliation to components near the affected area instead of reprocessing decorative foliage across the loaded world.
- Checked streamed-level membership before performing mesh-path classification.
- Included component discovery in streamed-foliage performance timing.
- Preserved immediate restoration for previously hidden foliage and reduced repeated bounds work for blueprint and zoop placement batches.

## 1.3.10

- Replaced oversized actor bounds with cached, collision-derived footprints for stock and modded buildings.
- Improved clearing around irregular structures while preserving grass outside their physical footprint.
- Added a small edge margin so leaning grass blades do not protrude into building walls and feet.
- Excluded suspended power wires so cables no longer clear strips of grass between poles.
- Kept the Space Elevator's validated custom footprint and event-driven nearby-only processing.

## 1.3.9

- Added optional foliage clearing along saved vehicle paths, enabled by default.
- Sized each cleared route to its assigned vehicle, with conservative minimum and maximum widths.
- Restored route foliage when paths are removed or the setting is disabled.
- Kept substantial gameplay foliage such as bushes, roots, logs, resource plants, and trees under normal player control.
- Removed internal foliage scan and cliff-trace diagnostics from release builds.

## 1.3.8

- Added support for three previously missed decorative plants: `SM_Plant_02`, `SM_Plant_04`, and `SM_Cliff_Ivy_02`.

## 1.3.7

- Fixed a compatibility issue that could freeze the game and rapidly consume memory when placing certain modded buildings, including the standard and stackable Magic Machines.
- Added validation that ignores nonphysical component bounds while preserving the building's valid physical footprint.
- Added a hard safety limit to prevent malformed or unusually large bounds from creating an unbounded spatial-index workload.
- Verified placement, save loading, dismantling, and repeated reloads with every Magic Machines building.

## 1.3.6

- Fixed the Space Elevator clearing vegetation across an enormous area because of its orbital actor bounds.
- Added a collision-derived Space Elevator footprint that follows its visible feet and supports rotated placement.
- Included a small vegetation-contact margin so leaning grass blades do not protrude into the Elevator's feet.
- Embedded the tested footprint as a compact lookup table, eliminating runtime collision scans and their load-time delay.
- Preserved event-driven updates, nearby spatial filtering, and the UObject-free tracking introduced in earlier releases.

## 1.3.5

- Fixed packaged module manifests so the mod loads correctly through Satisfactory Mod Manager on Steam, Epic, Windows dedicated servers, and Linux dedicated servers.
- No gameplay behavior changed from 1.3.4.

## 1.3.4

- Added reliable foliage exclusion around power poles that do not report usable component bounds.
- Updated foliage immediately when affected power poles are placed or dismantled.
- Integrated power-pole coverage into the existing nearby spatial index to avoid recurring scans.

## 1.3.3

- Fixed foliage sometimes remaining beneath newly placed foundations when other structures were positioned far above or below the same area.
- Added support for hiding the previously missed `SM_PlantModular_D` decorative plant.
- Improved vertical coverage checks so structures at unrelated heights no longer interfere with foliage updates.

## 1.3.2

- Added a three-dimensional spatial index so grass processing checks only nearby buildings instead of every tracked structure in the save.
- Reduced the spatial grid to 20-meter cells to avoid frame pauses in large or densely built saves.
- Removed per-building UObject tracking tokens that could exhaust Unreal Engine's object limit in extremely large saves.
- Applied the optimized nearby-only filtering to both landscape grass and cliff grass as foliage streams in.
- Preserved event-driven placement and dismantle handling, vegetation restoration, and multiplayer support.

## 1.3.1

- Replaced recurring full-world building scans with event-driven placement and dismantle tracking.
- Added one initial coverage scan when a save loads.
- Added targeted reconciliation when decorative foliage streams back in after travelling away.
- Batched zooped and blueprint building changes into a single coverage refresh.
- Avoided unnecessary refreshes when an affected area remains covered by another tracked building.
- Preserved vegetation restoration when covering buildings are dismantled.
- Removed automatic diagnostic trace capture and recurring display-level diagnostic logs.
- Included Steam, Epic, Windows dedicated-server, and Linux dedicated-server builds.

## 1.3.0

- Updated the mod for Satisfactory 1.2.4 and SML 3.12.
- Replaced the previous continuous world-processing approach with targeted exclusion boxes and foliage reconciliation.
- Added support for landscape grass, cliff grass, flowers, and other small decorative ground foliage.
- Added Steam and Epic Windows client, Windows dedicated-server, and Linux dedicated-server builds.
