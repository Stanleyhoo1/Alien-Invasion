# Alien Invasion – Rescue Drone Game  
## Stanley Hoo
## SN: 25024347

---

## 📌 Overview
**Alien Invasion** is a survival and rescue game written in **C** using **Raylib**.  
You control a rescue drone navigating a hostile alien battlefield, saving survivors while avoiding mines and obstacles.

The game includes:
- Manual + AI movement (A\* pathfinding)
- Mines
- Cross-shaped obstacle generation
- Explosion animation system
- Dynamic difficulty scaling
- Persistent leaderboard system

Note: When starting the game, sometimes the window isn't centered on the screen so you may have to drag it up yourself so you can see it. However, once it gets to the gameplay it will automatically center itself on your screen. Additionally, the full leaderboard may not fit on your screen depending on your monitor size. It fit on mine as I have a big screen but it will not scale down for smaller screens.

---

## 🎮 Gameplay

### **Objective**
Navigate the drone through a grid-based map to rescue humans while avoiding:
- Mines  
- Random-spawning obstacles

### **Scoring & Leveling**
- Saving a human → **+100 × level**
- Capturing an alien → **+300 × level**
- Aliens are spawned once per level and change positions on the map every couple of frames, you must capture them fast before the run away!
- Every **5 humans saved** → Level increases and new alien spawned
- Higher levels increase:
  - Mine count
  - Obstacle count size
  - Game FPS 

---

## 🕹 Controls

| Key | Action |
|-----|--------|
| **W / A / S / D** | Move drone |
| **Arrow Keys** | Move drone |
| **M** | Toggle Manual / AI mode |
| **P** | Pause |
| **ESC / Q** | Quit |

Manual and AI modes can be switched at any time.

---

## 🧠 Game Features

### **A\* Pathfinding AI**
The drone can autonomously navigate toward the human using:
- Manhattan distance heuristic  
- Avoidance of mines & obstacles  
- Parent-pointer path reconstruction  
- Path should always exist as person is spawned such that it is possible for the player to reach them

### **AI Path Display**
The optimal path calculated by the AI algorithm will be display on the grid as highlighted yellow squares.

### **Dynamic Obstacles**
Cross-shaped structures with configurable:
- Positions
- Width  
- Height  

Obstacles scale in size as the player levels up.

### **Mines**
Mines can be:
- Static  
- Random-moving  
- Horizontal  
- Vertical  

I disabled moving mines for this game because they had some issues. Only Static mines are enabled.

### **Explosion Animation**
Triggered on drone collision:
- 6-frame sprite burst  
- Scaled to ~3×3 tiles  
- Smooth animated rendering  

### **Persistent Leaderboard**
Stored in `leaderboard.txt`, tracking:
- Rank  
- Username  
- Score  
- Level  

Sorted by score (then level as tiebreaker).  
The current player is marked in **yellow** on the display screen.

### **Aliens**
Aliens are a way to collect some bonus points in this game. They spawn randomly and change positions every couple of frames (higher the level, lesstime they stay). Players can capture up to 1 alien per level.

---

## ⚙️ Building & Running

### **Requirements**
- GCC
- Git
- Make
- Raylib

### **Installing Make**
```bash
sudo apt update
sudo apt install make
```

### **Installing Raylib**
1. Install Raylib dependencies:
```bash
sudo apt install git build-essential cmake pkg-config \
    libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev \
    libglu1-mesa-dev libasound2-dev libpulse-dev \
    libxinerama-dev libxcursor-dev libxkbcommon-dev
```
2. Clone Raylib (probably in your root/home directory):
```bash
git clone https://github.com/raysan5/raylib.git
cd raylib
```

3. Build Raylib
```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
sudo make install
```

4. Update linker cache
```
sudo ldconfig
```

### **Build game**
Navigate to the game folder and run:
```bash
make all
```

### **Run game**
```bash
./game
```

### **Clean files**
```bash
make clean
```

