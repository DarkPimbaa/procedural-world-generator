# NovelWorld - Procedural World Generator

A 2D procedural world generator and simulator built with C++17 and SFML 3.0. Generates terrain with multiple noise layers, classifies biomes, partitions the world into political kingdoms, and simulates agents moving across the map.

## Features

- Procedural terrain generation using FastNoiseLite (heightmap, temperature, moisture layers)
- Biome classification based on combined noise parameters
- Voronoi-style political kingdom generation
- City placement within kingdoms
- Agent simulation with world traversal
- Camera system with zoom and pan controls
- Real-time parameter tweaking via ImGui control panel
- Time simulation system (years, days, hours, minutes)
- Configurable world seeds and kingdom count

## World Generation Pipeline

1. **Terrain** - Multiple noise layers (height, temperature, moisture) combined to create diverse landscapes
2. **Biomes** - Classified from noise values (desert, forest, tundra, grassland, etc.)
3. **Kingdoms** - Voronoi partitioning divides the world into political regions
4. **Cities** - Placed within kingdom territories
5. **Agents** - Simulated entities that traverse the world

## Tech Stack

C++17, SFML 3.0, ImGui, ImGui-SFML, FastNoiseLite, CMake

## Building

```bash
mkdir build && cd build
cmake ..
make
./NovelWorld
```

## Controls

- **Mouse wheel** - Zoom in/out
- **Right click + drag** - Pan camera
- **ImGui panel** - Adjust seed, kingdom count, toggle political overlay

## License

MIT
