#ifndef CONFIG_H
#define CONFIG_H

#define BOARD_ROWS 25 
#define BOARD_COLS 25 
#define MAX_NAME 20
#define MAX_MINES 50
#define MAX_LIVES 5
#define EXP_FRAMES 6
#define MAX_FPS 60
#define MAX_LEADERBOARD_ENTRIES 30
#define LEADERBOARD_FILE "leaderboard.txt"

// Directions for movement
typedef enum {
    UP, DOWN, LEFT, RIGHT
} Direction;

// Mine modes
typedef enum {
    STATIC, HORIZONTAL, VERTICAL, RANDOM
} MineMode;

// Player modes
typedef enum {
    MANUAL, AI
} PlayerMode;

#endif