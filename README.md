# Disaster Escape — A Graph-Based Survival Game

<p align="center">
  <strong>A 2D Graph-Based Survival Game Built with C and Raylib 6.2</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue" alt="Language C">
  <img src="https://img.shields.io/badge/Graphics-Raylib%206.2-green" alt="Raylib 6.2">
  <img src="https://img.shields.io/badge/Algorithm-Dijkstra-orange" alt="Dijkstra">
  <img src="https://img.shields.io/badge/Platform-Windows-lightgrey" alt="Windows">
</p>

## 📌 Project Overview

**Disaster Escape** is a 2D graph-based survival game developed using the C programming language and Raylib 6.2. It was created as an Algorithms Lab project to demonstrate the practical use of graph theory and Dijkstra's Shortest Path Algorithm.

The game takes place in a disaster-affected city represented by a weighted, undirected graph. The player starts at Location A with **50 Life Points (LP)** and must reach Location H, the Safe Zone.

The city contains 8 locations connected by 12 roads. Each road has a travel cost that reduces the player's Life Points.

During the mission, random disasters can block roads, collapse bridges, increase road costs, or damage the player. Whenever road conditions change or the player moves, the game recalculates the shortest available route to the Safe Zone.

The main challenge is to choose suitable routes, manage Life Points, and survive until reaching the destination.

## 🎮 Key Features

### 1. Dijkstra's Shortest Path Visualization
- Calculates the minimum-cost route to the Safe Zone.
- Highlights the current shortest path in neon green.
- Updates the route when the player moves or road conditions change.
- Displays the route cost.

### 2. Graph-Based Road System
- Uses an undirected weighted graph.
- Contains 8 locations and 12 roads.
- Uses an adjacency matrix for graph representation.
- Represents unavailable or blocked roads using `INT_MAX`.
- Restores original road weights when the game restarts.

### 3. Dynamic Random Disaster System

The game includes four disaster events:

| Disaster | Effect |
|---|---|
| Road Collapse | Blocks an available road. |
| Bridge Collapse | Blocks a bridge connection. |
| Earthquake | Reduces Life Points by 15 and creates a screen-shake effect. |
| Heavy Flood | Reduces Life Points by 10 and increases an open road's cost by 5 for 10 seconds. |

The disaster system checks route availability before blocking roads to help maintain a possible route to the Safe Zone.

### 4. Survival Dashboard
- Main Menu and How to Play screen.
- Gameplay dashboard.
- Animated Life Points bar.
- Survival score and mission timer.
- Disaster warning and alert system.
- Mission Completed and Game Over screens.
- Visual indicators for blocked and flooded roads.

### 5. Player Controls
- Move using Arrow Keys or WASD.
- Click an adjacent reachable location using the mouse.
- Restart the mission at any time.
- Return to the Main Menu or exit the game.

### 6. Reset System

Pressing `R` or selecting Restart resets the game state, including:
- Player position and Life Points.
- Blocked roads.
- Original road costs.
- Disaster timers.
- Mission timer and score.

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C (C99) | Main programming language |
| Raylib 6.2 | Graphics and input handling |
| Dijkstra's Algorithm | Shortest path calculation |
| Adjacency Matrix | Graph representation |
| GCC (MinGW-w64) | C compiler |
| W64Devkit | Windows development environment |
| Visual Studio Code | Code editor |

## 🗺️ Graph Design

The game map contains 8 vertices and 12 undirected weighted edges.

### Locations

| Node | Location Name | Coordinates |
|---|---|---|
| A | Starting Point | (110, 160) |
| B | Residential Area | (320, 120) |
| C | Hospital | (180, 330) |
| D | Market | (410, 300) |
| E | School | (120, 530) |
| F | Police Station | (410, 510) |
| G | Shelter | (640, 420) |
| H | Safe Zone | (690, 160) |

### Road Connections and Costs

| Road | Cost |
|---|---:|
| A - B | 13 |
| A - C | 7 |
| B - D | 9 |
| C - D | 11 |
| C - E | 9 |
| D - F | 6 |
| D - H | 17 |
| E - F | 5 |
| F - G | 8 |
| G - H | 7 |
| B - H | 22 |
| F - H | 12 |

### Adjacency Matrix Representation

The graph is stored in an 8 × 8 adjacency matrix:

`graph[NODE_COUNT][NODE_COUNT]`

The matrix follows these rules:

- `graph[i][i] = 0` represents the same vertex.
- `graph[u][v] = graph[v][u] = weight` represents an available road.
- `INT_MAX` represents no direct road or a blocked road.

**Initial Shortest Path:**

`A → C → E → F → H`

**Total Cost:** 33 Life Points

**Starting Life Points:** 50 LP

## 🧠 Dijkstra's Algorithm

The pathfinding system is implemented in `src/dijkstra.c`.

Dijkstra's algorithm finds the minimum-cost path from the player's current location to the Safe Zone.

### Algorithm Steps

1. Initialize all distances to `INT_MAX`.
2. Set the source distance to 0.
3. Mark all vertices as unvisited.
4. Select the unvisited vertex with the smallest known distance.
5. Check its connected and available roads.
6. Update the distance if a shorter route is found.
7. Repeat until the destination is reached or no reachable vertex remains.
8. Reconstruct the shortest path using the parent array.

If the Safe Zone is unreachable, the algorithm reports that no valid route is available.

### Time Complexity

The project uses an adjacency matrix with a simple Dijkstra implementation.

**Time Complexity:** `O(V²)`

Where `V` is the number of vertices. In this project, `V = 8`.

### Dynamic Route Recalculation

The shortest path is recalculated when:
- The player moves.
- A road collapses.
- A bridge collapses.
- A flood increases a road's cost.
- A temporary flood effect expires.

## 🌪️ Disaster System

The disaster system is implemented in `src/disaster.c`.

It uses Raylib's `GetTime()` and `GetFrameTime()` functions to manage event timing without blocking the main game loop.

### Disaster Timing
- Random events occur at intervals of approximately 6–10 seconds.
- A warning appears 1.8 seconds before an event.
- Road selection and disaster effects are handled dynamically.

### Adaptive Road Blocking

The system checks the player's current shortest path before selecting a road for collapse.

Before blocking a road, it temporarily marks the connection as unavailable and checks whether the Safe Zone remains reachable.

The system allows a road or bridge to be blocked only if another valid route remains available within the player's remaining Life Points.

If no suitable road can be blocked, the system skips the blocking event or uses another disaster effect.

This helps prevent the player from being trapped without a possible route to the Safe Zone.

### Additional Disaster Logic
- Road blocking can also occur when the player attempts to take a road.
- Reactive road events use a 2-second cooldown.
- Up to 3 reactive ambushes can occur during a mission.
- Temporary flood costs return to normal after 10 seconds.

## 🕹️ Game Controls

| Input | Action |
|---|---|
| Arrow Keys | Move to a connected open location |
| WASD | Move to a connected open location |
| Left Mouse Click | Move to a highlighted adjacent location |
| R | Restart the mission |
| M | Return to the Main Menu |
| ESC | Exit the game |

## 🏗️ Project Structure

```text
Disaster-Escape/
│
├── assets/
│   ├── fonts/
│   └── images/
│
├── include/
│   ├── raylib.h
│   ├── raymath.h
│   └── rlgl.h
│
├── lib/
│   ├── libraylib.a
│   ├── libraylibdll.a
│   └── raylib.dll
│
├── src/
│   ├── main.c
│   ├── game.h
│   ├── graph.h
│   ├── graph.c
│   ├── dijkstra.h
│   ├── dijkstra.c
│   ├── player.h
│   ├── player.c
│   ├── disaster.h
│   ├── disaster.c
│   ├── ui.h
│   ├── ui.c
│   ├── menu.h
│   └── menu.c
│
├── DisasterEscape.exe
└── README.md
```

### Source File Description

| File | Responsibility |
|---|---|
| `main.c` | Main game loop and initialization |
| `graph.c / graph.h` | Graph creation and road management |
| `dijkstra.c / dijkstra.h` | Shortest path calculation |
| `player.c / player.h` | Player movement and Life Points |
| `disaster.c / disaster.h` | Random disaster events |
| `ui.c / ui.h` | Game interface and visual elements |
| `menu.c / menu.h` | Main menu and game navigation |
| `game.h` | Shared game definitions and data |

## ⚙️ Build Instructions

### Requirements

Before building the project, make sure you have:

- Windows operating system.
- W64Devkit or MinGW-w64 GCC compiler.
- Raylib 6.2 library.
- Visual Studio Code or another C editor.

### Compile the Project

Open a terminal in the project root directory and run:

```bash
gcc -Wall -Wextra src/main.c src/graph.c src/dijkstra.c src/player.c src/disaster.c src/ui.c src/menu.c -o DisasterEscape.exe -Iinclude -Llib -lraylib -lgdi32 -lwinmm
```

Make sure the compiler can find the Raylib headers and library files.

## ▶️ How to Run

After successful compilation, run the executable from the project root directory.

**PowerShell / Command Prompt:**

```powershell
.\DisasterEscape.exe
```

**Git Bash / W64Devkit Shell:**

```bash
./DisasterEscape.exe
```

You can also double-click `DisasterEscape.exe` in Windows Explorer.

## 📸 Screenshots

Add screenshots of the actual game in this section.

Recommended screenshots:

1. **Main Menu:** Shows the game title and menu options.
2. **Gameplay Screen:** Shows the city graph, locations, roads, and shortest path.
3. **Disaster Alert:** Shows a disaster event and its effect on the map.
4. **Victory Screen:** Shows the mission completion screen.
5. **Game Over Screen:** Shows the survival result.

## 🔗 Project Links

**GitHub Repository:**  
https://github.com/SkSabuj-Web/Disaster-Escape-Game

**YouTube Demonstration:**  
https://youtu.be/RdCei7s-vbo

## 🎓 Academic Information

**Project:** Disaster Escape — A Graph-Based Survival Game  
**Course:** CSE208 — Algorithms Lab  
**Section:** 250D2  
**Student ID:** 250002089

---

<p align="center">
  <strong>Developed as an Algorithms Lab Project</strong>
  <br>
  <strong>Thank You!</strong>
</p>
