#ifndef CLASSES_H
#define CLASSES_H

#include "config.h"

// Structs
// Position, holds (x, y) coordinates
typedef struct {
    int x;
    int y;
} Position;

// Player, holds player info
typedef struct {
    char name[MAX_NAME]; // MAX_NAME is defined in config.h
    long long unsigned int score; // score is unsigned int to prevent overflow (can hold up to 2^64 - 1)
    int lives;
    int level;
    int people_saved;
    int aliens_captured;
    Position pos;
    char direction;  // UP, DOWN, LEFT, RIGHT
    PlayerMode mode; // MANUAL or AI
} Player;

// Mine, holds mine info
typedef struct {
    Position pos;
    int speed; // speed of mine movement (in terms of tiles per frame)
    MineMode mode; // STATIC, HORIZONTAL, VERTICAL, RANDOM (set to static for now)
    Direction direction; // UP, DOWN, LEFT, RIGHT (direction of movement)
} Mine;

// Obstacle, holds obstacle info
typedef struct {
    Position pos; // Center coordinates
    int width;
    int height;
} Obstacle;

// Person, holds person coordinates
typedef struct {
    Position pos;
} Person;

// Alien, holds alien info
typedef struct {
    Position pos;
    int points; // bonus points for capturing it (3x regular person for that level)
    int time_left; // time left before it respawns somewhere else
    bool captured; // if player already captured in this level
} Alien;

// Explosion, holds explosion info (for animation purposes)
typedef struct Explosion {
    bool active; // whether the explosion is active
    Position pos;      
    float w, h;        
    int currentFrame; // current frame of animation
    float frameTimer; // timer for frame animation
} Explosion;

// BoardGeom, holds board geometry info (had to recalculate in order to center the board)
typedef struct BoardGeom {
    // top corner of board
    int left;
    int top;
    // height and width of each cell
    int cellHeight;
    int cellWidth;
} BoardGeom;

// AStarNode, holds A* node info
typedef struct {
    // x and y coordinates
    Position pos;
    // cost to reach current node from start node
    int g;          
    // heuristic to goal (manhattan distance)
    int h;          
    // g + h (estimated total cost)
    int f;          
    // index of parent node in nodes[]
    int parent;
    // nodes to explore
    bool inOpen;    
    // nodes already explored
    bool inClosed;  
    // whether player can move here (no mine or obstacle here)
    bool blocked;   
} AStarNode;

typedef struct {
    // rank, name, score, level
    int  rank;
    char name[MAX_NAME];
    long long unsigned int  score;
    int  level;
} LeaderboardEntry;

#endif