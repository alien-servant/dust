# Dust Break  •  Android prototype

Unreal Engine 5.6 C++ project for a landscape Android phone. This branch keeps the existing browser version outside this folder. The Android build and the editor preview tool still need compilation and device testing. The goal is a realistic apartment with a fully animated cast. The current cast uses articulated mesh pieces and procedural reaching, with two instances of the same outfit and face. It still needs skinning, facial work and animation polish.

![Blender lighting study of the actual scene geometry](Study.png)

The image is a Blender Cycles study of the supplied apartment and actor. Unreal uses its own mobile lighting and camera. The packaged game may look different.

## Open on a Windows workstation or a hosted GPU desktop

Install Unreal Engine 5.6 with Android support, Visual Studio 2022 with Game development with C++, and Git. Run the following from this directory in PowerShell. The script checks out the pinned [glTFRuntime](https://github.com/rdeioris/glTFRuntime) plugin into Plugins and builds the editor target.

    ./Build.ps1 -Open

For a different installation directory, pass -Engine followed by the path to UE_5.6. Press Play in the Entry map to load the runtime set. First load decodes the embedded assets synchronously.

## Design in Unreal Editor

1. Create a new empty level. Place the C++ LoftDesign actor at world origin with zero rotation and unit scale.
2. Select Preview Loft in Details. Use the Unlit viewport to inspect geometry before adding preview lights. The Offsets map lists the individual movable furnishings, pendant lights and backdrop. Translations are in centimetres, with rotations around the world origin.
3. Change an offset and press Preview Loft again. Clear Preview removes temporary components. Save the level under /Game and use Play In Editor to test. The player reads that level's offsets at startup. The base project packages Entry by default. Set Game Default Map and Maps to Cook to the saved level before packaging a custom layout.
4. Furniture collision and job coordinates are in Source/DustBreak/Shift.h. Update these if changing the floor plan. The skylight backdrop and drapery use fixed positions. Recheck the companion route after layout changes.

## Test and package

Set up the [Android toolchain for your engine version](https://dev.epicgames.com/documentation/en-us/unreal-engine/android-development-requirements-for-unreal-engine?application_version=5.6). Run the next command to cook an ARM64 ASTC development package under Builds. Release signing and Play Store distribution are separate.

    ./Build.ps1 -Android

Move with the left pad and drag the scene to turn. Use the floor plan to find messes. Select the broom for crumbs, mop for water or sponge for grime. The right action switches to a required tool on the first tap if needed. After four jobs take a break. The roommate can leave additional messes on two passes. On desktop use WASD, M, Space and mouse as touch.

Before release verify loading, rendering, shadows, camera near partitions, simultaneous touch gestures, reach and lighter alignment, smoke transparency, frame time, battery heat and replay on a physical phone.

Run the renderer-independent tests from this directory with Python 3 and a C++17 compiler.

    python Tests/SceneTest.py
    g++ -std=c++17 Tests/ShiftTest.cpp -o shift_test
    ./shift_test

## Art sources

The ready-to-load GLB is included. For a rebuild set DUST_ART to an empty working folder, run python Art/Fetch.py, then blender -b --python-exit-code 1 -P Art/loft.py with Blender 4.3.2. Source downloads are checked against Art/sources.json. The project includes CC0 materials and meshes from [Poly Haven](https://polyhaven.com/license) including sofa_02, throw_pillows_01, modern_coffee_table_01, modern_wooden_cabinet, potted_plant_02, hanging_industrial_lamp, wooden_floor_02, plastered_wall_02 and rooftop_day. The face uses the CC0 [MakeHuman base mesh](https://github.com/makehumancommunity/makehuman/blob/master/makehuman/data/3dobjs/base.obj). The rest of the room, clothing, tools and props are built by the included art scripts.
