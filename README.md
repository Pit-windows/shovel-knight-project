The group project consists of re-implementing a partial level of the existing 2D platformer game, Shovel Knight, using the [agpunicas](https://github.com/abria/agpunicas) custom framework provided by Prof. Bria at Università degli Studi di Cassino e del Lazio Meridionale.

My main contributions were:

- Climbing mechanics: implemented ladders using raycasting for entity detection and one-way top logic for platform interaction.

- Physics and Lifts: developed moving platforms by disabling CCD (Continuous Collision Detection) and implementing manual kinematic translation for stable entity synchronization.

- Camera and view: used triggers to implement camera transitions and developed the whole view logic (both free and constrained states).

- UI/UX: implemented the menu system (graphically and logically) and the dynamic HUD with HP bars for player and enemies.

Other contributions are spread across the whole project, including CMakeLists optimizations (MSVC multi-processor support and asset macros), a custom sprite centering system, Beeto enemy implementation, and general logic refactoring.

A standalone version is available in the [Releases](https://github.com/Pit-windows/shovel-knight-project/releases) section. I managed the full packaging process, including DLL linking and asset bundling, to ensure portability across Windows environments.
