#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>

#include "logic.h"
#include "raylib.h"
#include "classes.h"
#include "config.h"
#include "ui.h"

// Macros
#define IDX(x, y) ((y) * BOARD_COLS + (x)) // quick function to get index of node in list

// Initializes game
void init_game(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int *num_obstacles, char *username, Person *person, Alien *alien) {
    // Initialize random seed
    srand(time(NULL));

    // Initialize player, makes sure not in center or edge of board
    do {
        player->pos.x = rand() % (BOARD_COLS - 2) + 1;
        player->pos.y = rand() % (BOARD_ROWS - 2) + 1;
    } while (player->pos.x == BOARD_ROWS / 2 && player->pos.y == BOARD_COLS / 2);
    // Initialize player direction (random)
    player->direction = rand() % 4;
    // Initialize player score, lives, level, mode (default to manual), and name
    player->score = 0;
    player->lives = MAX_LIVES;
    player->level = 1;
    player->mode = MANUAL;
    strcpy(player->name, username);

    // Initialize Obstacles
    spawn_obstacles(&obstacles, num_obstacles, player, person, alien);

    // Initialize Mines
    spawn_mines(mines, num_mines, obstacles, *num_obstacles, player, person, alien);

    // Initialize Person
    spawn_person(person, player, mines, num_mines, obstacles, *num_obstacles);

    // Initialize Alien
    spawn_alien(alien, player, mines, num_mines, obstacles, *num_obstacles, person);
}

// Moves player 1 tile in the direction they are facing (no need to check boundaries, collisions will do that for us and subtract life)
void move_player(Player *player) {
    switch (player->direction) {
        case UP:
            player->pos.y--;
            break;
        case DOWN:
            player->pos.y++;
            break;
        case LEFT:
            player->pos.x--;
            break;
        case RIGHT:
            player->pos.x++;
            break;
    }
}

// Checks for collision between player and mines or board boundaries
bool is_collision(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles) {
    // Check for mine collisions
    if (is_mine_at(player->pos.x, player->pos.y, mines, num_mines)) {
        return true;
    };

    // Check for board boundaries
    if (player->pos.x < 0 || player->pos.x >= BOARD_COLS || player->pos.y < 0 || player->pos.y >= BOARD_ROWS) {
        return true;
    }

    // Check for obstacle collisions
    if (is_obstacle_at(player->pos.x, player->pos.y, obstacles, num_obstacles)){
        return true;
    }

    return false;
}

// Checks if mine can move in its current direction
bool valid_mine_move(Mine *mine, Person *person, Player *player) {
    int s = abs(mine->speed);
    int newX = mine->pos.x;
    int newY = mine->pos.y;

    // Simulate moving mine in its current direction
    switch (mine->direction) {
        case UP:    newY -= s; break;
        case DOWN:  newY += s; break;
        case LEFT:  newX -= s; break;
        case RIGHT: newX += s; break;
        default:
            return false;
    }

    // Board bounds check
    if (newX < 0 || newX >= BOARD_COLS ||
        newY < 0 || newY >= BOARD_ROWS) {
        return false;
    }

    // Person collision check
    if (newX == person->pos.x && newY == person->pos.y) {
        return false;
    }

    // Player collision check
    if (newX == player->pos.x && newY == player->pos.y) {
        return false;
    }
    switch (player->direction) {
        case UP:
            if (newX == player->pos.x && newY == player->pos.y+1) {
                return false;
            }
            break;
        case DOWN:
            if (newX == player->pos.x && newY == player->pos.y-1) {
                return false;
            }
            break;
        case LEFT:
            if (newX == player->pos.x+1 && newY == player->pos.y) {
                return false;
            }
            break;
        case RIGHT:
            if (newX == player->pos.x-1 && newY == player->pos.y) {
                return false;
            }
            break;
    }

    return true;
}


// Spawns a mine at a random location
void spawn_mine(Mine *mine, Obstacle obstacles[], int num_obstacles, Player *player, Person *person, Alien *alien, MineMode mode, int speed) {
    bool valid_placement = false;
    // Find a valid placement for the mine
    while (!valid_placement) {
        bool pass = true;
        // Find a random location for the mine
        mine->pos.x = rand() % BOARD_COLS;
        mine->pos.y = rand() % BOARD_ROWS;
        // Check if the mine is too close to the player or center
        if (((abs(player->pos.x - mine->pos.x) <= 1 && abs(player->pos.y - mine->pos.y) <= 1)) ||
            (abs(BOARD_COLS/2 - mine->pos.x) <= 1 && abs(BOARD_ROWS/2 - mine->pos.y) <= 1) ||
            (person->pos.x == mine->pos.x && person->pos.y == mine->pos.y)) {
                pass = false;
        }
        // Check for obstacle collisions
        if (is_obstacle_at(mine->pos.x, mine->pos.y, obstacles, num_obstacles)) {
            pass = false;
        }
        // Check for alien collisions
        if (alien->captured == false){
            if (mine->pos.x == alien->pos.x && mine->pos.y == alien->pos.y) {
                pass = false;
            }
        }
        // If it passes all checks mine is valid
        if (pass) {
            valid_placement = true;
        }
    }
    // Set mine mode and speed
    mine->mode = mode;
    if (mode != STATIC) {
        // Set mine direction based on mode
        if (mode == RANDOM) {
            mine->direction = rand() % 4;
        } else if (mode == HORIZONTAL) {
            mine->direction = rand() % 2 + 2;
        } else if (mode == VERTICAL) {
            mine->direction = rand() % 2;
        }
        // Set mine speed
        mine->speed = speed;
    } else {
        // Set mine speed to 0 if static
        mine->speed = 0;
    }
}

// Spawns mines based on player level
void spawn_mines(Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Player *player, Person *person, Alien *alien) {
    // Switch case based on player level (it does allow mines to move but I turned it off for now)
    switch (0) { // player->level
        // Static mines
        case 0:
            for (int i = 0; i < num_mines; i++) {
                spawn_mine(&mines[i], obstacles, num_obstacles, player, person, alien, STATIC, 0);
            }
            break;
        // Horizontal, vertical, and static mines
        case 1:
            for (int i = 0; i < num_mines; i++) {
                int mode = rand() % 3;
                spawn_mine(&mines[i], obstacles, num_obstacles, player, person, alien, mode, 1);
            }
            break;
        // Horizontal and vertical mines
        case 2:
            for (int i = 0; i < num_mines; i++) {
                int mode = rand() % 2 + 1;
                spawn_mine(&mines[i], obstacles, num_obstacles, player, person, alien, mode, 1);
            }
            break;
        // Horizontal and vertical mines with random speed
        case 3:
            for (int i = 0; i < num_mines; i++) {
                int mode = rand() % 2 + 1;
                int speed = rand() % 2 + 1;
                spawn_mine(&mines[i], obstacles, num_obstacles, player, person, alien, mode, speed);
            }
            break;
        // Horizontal, vertical, and random mines with random speed
        case 4:
            for (int i = 0; i < num_mines; i++) {
                int mode = rand() % 3 + 1;
                int speed = rand() % 2 + 1;
                spawn_mine(&mines[i], obstacles, num_obstacles, player, person, alien, mode, speed);
            }
            break;
        // Horizontal, vertical, and random mines with more random speed
        case 5:
            for (int i = 0; i < num_mines; i++) {
                int mode = rand() % 3 + 1;
                int speed = rand() % 3 + 1;
                spawn_mine(&mines[i], obstacles, num_obstacles, player, person, alien, mode, speed);
            }
            break;
    }
}

// Updates mines positions
void update_mines(Mine mines[], int num_mines, Person *person, Player *player) {
    for (int i = 0; i < num_mines; i++) {
        if (mines[i].mode != STATIC) {
            // Handle RANDOM mode
            if (mines[i].mode == RANDOM) {
                bool valid = false;
                while (!valid) {
                    mines[i].direction = rand() % 4;
                    valid = valid_mine_move(&mines[i], person, player);
                }
            }
            
            // Apply movement based on direction (works for all non-static modes)
            if (valid_mine_move(&mines[i], person, player)) {
                int s = abs(mines[i].speed);
                switch (mines[i].direction) {
                    case UP:    mines[i].pos.y -= s; break;
                    case DOWN:  mines[i].pos.y += s; break;
                    case LEFT:  mines[i].pos.x -= s; break;
                    case RIGHT: mines[i].pos.x += s; break;
                }
            } else {
                switch (mines[i].direction) {
                    case UP:    mines[i].direction = DOWN; break;
                    case DOWN:  mines[i].direction = UP; break;
                    case LEFT:  mines[i].direction = RIGHT; break;
                    case RIGHT: mines[i].direction = LEFT; break;
                }
                if (valid_mine_move(&mines[i], person, player)) {
                    int s = abs(mines[i].speed);
                    switch (mines[i].direction) {
                        case UP:    mines[i].pos.y -= s; break;
                        case DOWN:  mines[i].pos.y += s; break;
                        case LEFT:  mines[i].pos.x -= s; break;
                        case RIGHT: mines[i].pos.x += s; break;
                    }
                } else {
                    mines[i].mode = STATIC;
                }
            }
        }
    }
}

// Spawns obstacle based on person level
void spawn_obstacle(Obstacle *obstacle, Player *player, Person *person, Alien *alien, int width, int height) {
    bool valid_placement = false;
    // While placement is invalid
    while (!valid_placement){
        bool pass = true;
        // Randomly places obstacle
        obstacle->pos.x = rand() % (BOARD_COLS-width) + width/2;
        obstacle->pos.y = rand() % (BOARD_ROWS-height) + height/2;
        
        // Checks for person or player
        // Horizontal check
        for (int x = obstacle->pos.x-width/2; x <= obstacle->pos.x+width/2; x++){
            // Checks for person
            if (x == person->pos.x && obstacle->pos.y == person->pos.y){
                pass = false;
                break;
            }
            // Checks for player in 3x3 radius or if cell is center of board
            if (((abs(player->pos.x - x) <= 1) &&
                (abs(player->pos.y - obstacle->pos.y) <= 1)) ||
                ((abs(BOARD_COLS/2 - x) <= 1) &&
                (abs(BOARD_ROWS/2 - obstacle->pos.y) <= 1))){
                pass = false;
                break;
            }

            // Checks for alien
            if (alien->captured == false){
                if (obstacle->pos.x == alien->pos.x && obstacle->pos.y == alien->pos.y){
                    pass = false;
                    break;
                }
            }
        }
        // Vertical check
        for (int y = obstacle->pos.y-height/2; y <= obstacle->pos.y+height/2; y++){
            // Checks for person
            if (y == person->pos.y && obstacle->pos.x == person->pos.x){
                pass = false;
                break;
            }
            // Checks for player in 3x3 radius or if cell is center of board
            if (((abs(player->pos.x - obstacle->pos.x) <= 1) &&
                (abs(player->pos.y - y) <= 1)) || 
                ((abs(BOARD_COLS/2 - obstacle->pos.x) <= 1) &&
                (abs(BOARD_ROWS/2 - y) <= 1))){
                pass = false;
                break;
            }

            // Checks for alien
            if (alien->captured == false){
                if (obstacle->pos.x == alien->pos.x && obstacle->pos.y == alien->pos.y){
                    pass = false;
                    break;
                }
            }
        }

        // If passes, valid placement
        if (pass){
            valid_placement = true;
        }
    }
    // Sets obstacle dimensions
    obstacle->width = width;
    obstacle->height = height;
}

// Spawns obstacles based on player level
void spawn_obstacles(Obstacle **obstacles, int *num_obstacles, Player *player, Person *person, Alien *alien) {
    // Changes obstacles every 5 levels
    switch (player->level/5) {
        case 0:
            // Spawns 2 3x3 obstacles
            *num_obstacles = 2;
            // Reallocates memory for obstacles
            *obstacles = realloc(*obstacles, *num_obstacles * sizeof(Obstacle));
            // Spawns obstacles
            for (int i = 0; i < *num_obstacles; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 3, 3);
            }
            break;
        case 1:
            // Spawns 2 5x5 obstacles
            *num_obstacles = 2;
            // Reallocates memory for obstacles
            *obstacles = realloc(*obstacles, *num_obstacles * sizeof(Obstacle));
            // Spawns obstacles
            for (int i = 0; i < *num_obstacles; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 5, 5);
            }
            break;
        case 2:
            // Spawns 4 5x5 obstacles
            *num_obstacles = 4;
            // Reallocates memory for obstacles
            *obstacles = realloc(*obstacles, *num_obstacles * sizeof(Obstacle));
            // Spawns obstacles
            for (int i = 0; i < *num_obstacles; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 5, 5);
            }
            break;
        case 3:
            // Spawns 4 7x7 obstacles
            *num_obstacles = 4;
            // Reallocates memory for obstacles
            *obstacles = realloc(*obstacles, *num_obstacles * sizeof(Obstacle));
            // Spawns obstacles
            for (int i = 0; i < *num_obstacles; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 7, 7);
            }
            break;
        case 4:
            // Spawns 6 7x7 obstacles
            *num_obstacles = 6;
            // Reallocates memory for obstacles
            *obstacles = realloc(*obstacles, *num_obstacles * sizeof(Obstacle));
            // Spawns obstacles
            for (int i = 0; i < *num_obstacles; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 7, 7);
            }
            break;
        default:
            // Spawns 8 obstacles of different sizes
            *num_obstacles = 8;
            // Reallocates memory for obstacles
            *obstacles = realloc(*obstacles, *num_obstacles * sizeof(Obstacle));
            // Spawns obstacles
            // 2 3x3 obstacles
            for (int i = 0; i < 2; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 3, 3);
            }
            // 2 5x5 obstacles
            for (int i = 2; i < 4; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 5, 5);
            }
            // 2 7x7 obstacles
            for (int i = 4; i < 6; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 7, 7);
            }
            // 2 9x9 obstacles
            for (int i = 6; i < 8; i++) {
                spawn_obstacle(&(*obstacles)[i], player, person, alien, 9, 9);
            }
            break;
    }
}

// Spawns person
void spawn_person(Person *person, Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles) {
    bool valid;

    // Loops until valid placement (does at least once so they have position to check)
    do {
        valid = true;

        // Randomly spawns person
        person->pos.x = rand() % BOARD_COLS;
        person->pos.y = rand() % BOARD_ROWS;

        // Don't spawn on the player
        if (person->pos.x == player->pos.x && person->pos.y == player->pos.y) {
            valid = false;
            continue;
        }

        // Don't spawn on any mine
        for (int i = 0; i < num_mines; i++) {
            if (person->pos.x == mines[i].pos.x && person->pos.y == mines[i].pos.y) {
                valid = false;
                break;
            }
        }

        // Don't spawn on any obstacle
        if (is_obstacle_at(person->pos.x, person->pos.y, obstacles, num_obstacles)) {
            valid = false;
        }

        // Make sure it's possible to get to person
        Position *tmp = malloc(sizeof(Position));
        Position *tmp_path = malloc(sizeof(Position) * BOARD_COLS * BOARD_ROWS);
        int *path_length = malloc(sizeof(int));
        if(!astar_next_step(player->pos, person->pos, mines, num_mines, obstacles, num_obstacles, tmp, tmp_path, path_length)){
            valid = false;
        }
        // Free memory
        free(tmp_path);
        free(path_length);
        free(tmp);
    } while (!valid);
}

void spawn_alien(Alien *alien, Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Person *person) {
    bool valid;

    // Loops until valid placement (does at least once so they have position to check)
    do {
        valid = true;

        // Randomly spawns alien
        alien->pos.x = rand() % BOARD_COLS;
        alien->pos.y = rand() % BOARD_ROWS;

        // Don't spawn on the player
        if (person->pos.x == alien->pos.x && person->pos.y == alien->pos.y) {
            valid = false;
        }

        // Don't spawn on any mine
        if (is_mine_at(alien->pos.x, alien->pos.y, mines, num_mines)) {
            valid = false;
        }

        // Don't spawn on any obstacle
        if (is_obstacle_at(alien->pos.x, alien->pos.y, obstacles, num_obstacles)) {
            valid = false;
        }

        // Don't spawn on any person
        if (person->pos.x == alien->pos.x && person->pos.y == alien->pos.y) {
            valid = false;
        }

        // Make sure it's possible to get to alien
        Position *tmp = malloc(sizeof(Position));
        Position *tmp_path = malloc(sizeof(Position) * BOARD_COLS * BOARD_ROWS);
        int *path_length = malloc(sizeof(int));
        if(!astar_next_step(player->pos, alien->pos, mines, num_mines, obstacles, num_obstacles, tmp, tmp_path, path_length)){
            valid = false;
        }
        // Free memory
        free(tmp_path);
        free(path_length);
        free(tmp);
    } while (!valid);

    alien->points = player->level * 100 * 3;
    alien->time_left = fmax((int) (15 - (player->level * 0.4)), 5);
    alien->captured = false;
}

// Respawns player
void respawn_player(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Person *person, Alien *alien) {
    // Respawns player
    player->pos.x = BOARD_COLS / 2;
    player->pos.y = BOARD_ROWS / 2;

    // Sets direction to up
    player->direction = UP;

    // Spawns mines
    spawn_mines(mines, num_mines, obstacles, num_obstacles, player, person, alien);

    // Respawns Person
    spawn_person(person, player, mines, num_mines, obstacles, num_obstacles);
}

// Checks if mine is at position
bool is_mine_at(int x, int y, Mine mines[], int num_mines) {
    for (int i = 0; i < num_mines; i++) {
        if (mines[i].pos.x == x && mines[i].pos.y == y) return true;
    }
    return false;
}

// Checks if obstacle is at position
bool is_obstacle_at(int x, int y, Obstacle obstacles[], int num_obstacles) {
    for (int i = 0; i < num_obstacles; i++) {
        // Check for horizontal collisions
        for (int obs_x = obstacles[i].pos.x-obstacles[i].width/2; obs_x <= obstacles[i].pos.x + obstacles[i].width/2; obs_x++) {
            if (x == obs_x && y == obstacles[i].pos.y) {
                return true;
            }
        }
        // Check for vertical collisions
        for (int obs_y = obstacles[i].pos.y-obstacles[i].height/2; obs_y <= obstacles[i].pos.y + obstacles[i].height/2; obs_y++) {
            if (x == obstacles[i].pos.x && y == obs_y) {
                return true;
            }
        }
    }
    return false;
}

// Gets distance between two positions
int get_distance(Position pos1, Position pos2) {
    return abs(pos1.x - pos2.x) + abs(pos1.y - pos2.y);   
}

// Gets next step using A* algorithm, returns true if found, false if not possible to reach goal, outNext is set to next step if found
bool astar_next_step(Position start, Position goal, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Position *outNext, Position *ai_path, int *path_length) {
    // Array of nodes (essentially will be storing scores for each tile here)
    AStarNode nodes[BOARD_ROWS*BOARD_COLS];

    // Initialize nodes
    for (int y = 0; y < BOARD_ROWS; y++) {
        for (int x = 0; x < BOARD_COLS; x++) {
            int k = IDX(x, y);
            nodes[k].pos.x = x; // X coordinate
            nodes[k].pos.y = y; // Y coordinate
            nodes[k].g = 0; // Initialize to 0
            nodes[k].h = 0; // Initialize to 0
            nodes[k].f = 0; // Initialize to 0
            nodes[k].parent = -1; // No parent yet
            nodes[k].inOpen = false; // Not in open set (to explore)
            nodes[k].inClosed = false; // Not in closed set (already explored)
            // Checks if node is blocked (mine or obstacle)
            nodes[k].blocked = is_mine_at(x, y, mines, num_mines) || is_obstacle_at(x, y, obstacles, num_obstacles);
        }
    }

    // Get indices of start and goal in the node list
    int startIdx = IDX(start.x, start.y);
    int goalIdx  = IDX(goal.x, goal.y);

    // Set to store indexes of nodes to explore
    int openSet[BOARD_ROWS*BOARD_COLS];
    int openCount = 0;

    // Init start node
    nodes[startIdx].g = 0;
    nodes[startIdx].h = get_distance(start, goal);
    nodes[startIdx].f = nodes[startIdx].h;
    nodes[startIdx].inOpen = true;

    // Add start node to open set to explore
    openSet[openCount] = startIdx;
    // Increment open count
    openCount++;

    // A* main loop
    // Continue until open set is empty
    while (openCount > 0) {
        // Initializes indexes of best node to explore in open set
        int bestIdxInOpen = 0;
        int bestNodeIdx = openSet[0];
        // Iterate through open set to find node with lowest f
        for (int i = 1; i < openCount; i++) {
            int idx = openSet[i];
            // Updates best node if current node has lower f
            if (nodes[idx].f < nodes[bestNodeIdx].f) {
                bestNodeIdx = idx;
                bestIdxInOpen = i;
            }
        }

        // Sets current node to best node to explore 
        int currentIdx = bestNodeIdx;
        AStarNode *current = &nodes[currentIdx];

        // Replaces best node with last node in open set (basically removes it)
        openCount--;
        openSet[bestIdxInOpen] = openSet[openCount];
        current->inOpen = false;
        current->inClosed = true;

        // Goal reached
        if (currentIdx == goalIdx) {
            break;
        }

        // Neighbors (4-directional)
        const Position neighbors[4] = {
            {1, 0},
            {-1, 0},
            {0, 1},
            {0, -1}
        };

        // Iterate through neighbors
        for (int i = 0; i < 4; i++) {
            // Gets neighbor position
            int nx = current->pos.x + neighbors[i].x;
            int ny = current->pos.y + neighbors[i].y;

            // Bounds check
            if (nx < 0 || nx >= BOARD_COLS || ny < 0 || ny >= BOARD_ROWS) {
                continue;
            } 

            // Gets neighbor index in node list
            int n_idx = IDX(nx, ny);
            AStarNode *neighbor = &nodes[n_idx];

            // Skip blocked or already explored nodes
            if (neighbor->blocked || neighbor->inClosed) continue;

            // Cost to move to neighbor
            int cost = current->g + 1;  // cost to move one tile

            // If neighbor is not in open set, add it
            if (!neighbor->inOpen) {
                neighbor->inOpen = true;
                openSet[openCount++] = n_idx;
            } 
            // If neighbor is in open set, check if this path is better
            else if (cost >= neighbor->g) {
                continue;   // not a better path
            }

            // This path is better
            neighbor->parent = currentIdx;
            neighbor->g = cost;
            neighbor->h = get_distance((Position){nx, ny}, goal); // Estimated remaining distance to goal
            neighbor->f = neighbor->g + neighbor->h; // Total estimated cost
        }
    }

    // Path length, initialized to 0
    *path_length = 0;

    // If we never reached the goal, no path (should never happen because of how I place people but just in case)
    if (!nodes[goalIdx].inClosed) {
        return false;
    }

    // Reconstruct path backwards
    int pathIdx = goalIdx;
    int prevIdx = -1;
    while (pathIdx != startIdx) {
        prevIdx = pathIdx;
        // Add node to path
        ai_path[*path_length].x = nodes[pathIdx].pos.x;
        ai_path[*path_length].y = nodes[pathIdx].pos.y;
        // Move to parent node
        pathIdx = nodes[pathIdx].parent;
        // Increment path length
        (*path_length)++;
    }

    // same start and end goal
    if (prevIdx == -1) {
        return false;
    }

    // Set next step
    outNext->x = nodes[prevIdx].pos.x;
    outNext->y = nodes[prevIdx].pos.y;
    return true;    
}

// AI move logic
void ai_move(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Person *person, Alien *alien, Position *ai_path, int *path_length) {
    bool found;
    // If player is at person, do nothing
    if (player->pos.x == person->pos.x && player->pos.y == person->pos.y) {
        return; 
    }

    // Gets next step in temp variable
    Position *next = malloc(sizeof(Position));

    // If player can reach alien to go alien
    if (alien->captured==false && get_distance(player->pos, alien->pos) < alien->time_left) {
        found = astar_next_step(player->pos, alien->pos, mines, num_mines, obstacles, num_obstacles, next, ai_path, path_length);
    } else {
        found = astar_next_step(player->pos, person->pos, mines, num_mines, obstacles, num_obstacles, next, ai_path, path_length);
    }

    // If no path found, move randomly
    if (!found) {
        player->direction = rand() % 4;
        return;
    }

    // Move in direction of next step
    if (next->x > player->pos.x)      player->direction = RIGHT;
    else if (next->x < player->pos.x) player->direction = LEFT;
    else if (next->y > player->pos.y) player->direction = DOWN;
    else if (next->y < player->pos.y) player->direction = UP;

    // Free memory
    free(next);
}

// Load leaderboard from text file
int load_leaderboard(LeaderboardEntry *entries, int *count) {
    // Reset count
    *count = 0;

    // Open file
    FILE *f = fopen(LEADERBOARD_FILE, "r");
    // If file doesn't exist, return 0
    if (!f) {
        return 0;
    }

    char line[256];
    // Read file line by line
    while (fgets(line, sizeof(line), f) && *count < MAX_LEADERBOARD_ENTRIES) {
        // Create leaderboard entry
        LeaderboardEntry e;
        // Parse line
        if (sscanf(line, "%d %s %lld %d",
                   &e.rank, e.name, &e.score, &e.level) == 4) {
            // Add to leaderboard
            entries[(*count)++] = e;
        }
    }

    // Close file
    fclose(f);

    return 0;
}

// Save leaderboard to text file
void save_leaderboard(LeaderboardEntry *entries, int count) {
    // Open file
    FILE *f = fopen(LEADERBOARD_FILE, "w");
    // If file doesn't exist, return
    if (!f) return;

    // For each leaderboard entry
    for (int i = 0; i < count; i++) {
        // Write leaderboard entry to file
        fprintf(f, "%d %s %lld %d\n",
                entries[i].rank,
                entries[i].name,
                entries[i].score,
                entries[i].level);
    }

    // Close file
    fclose(f);
}

// Insert current player in leaderboard
bool update_leaderboard_with_player(LeaderboardEntry *entries, int *count, Player *player)
{
    // Number of entries
    int n = *count;

    // Find insertion position based on score (and level as tie-break)
    int insertPos = 0;
    while (insertPos < n) {
        if (player->score > entries[insertPos].score) {
            break;  // insert before a lower score
        }
        if (player->score == entries[insertPos].score &&
            player->level > entries[insertPos].level) {
            break;  // same score, higher level goes first
        }
        insertPos++;
    }

    // If leaderboard is full and the new result is worse than everyone, ignore
    if (insertPos >= MAX_LEADERBOARD_ENTRIES) {
        return false;
    }

    // If there is room, increase count; if full, last entry will be dropped
    if (n < MAX_LEADERBOARD_ENTRIES) {
        n++;
    }

    // Shift entries down from the end to make room at insertPos
    // Start from n-1 and copy from i-1 to i.
    for (int i = n - 1; i > insertPos; i--) {
        entries[i] = entries[i - 1];
    }

    // Insert new entry at insertPos
    LeaderboardEntry *e = &entries[insertPos];
    // Will recompute below
    e->rank = 0;
    // Copy player name
    strncpy(e->name, player->name, MAX_NAME - 1);
    // Null-terminate
    e->name[MAX_NAME - 1] = '\0';
    // Copy player score
    e->score = player->score;
    // Copy player level
    e->level = player->level;

    // Recompute ranks
    for (int i = 0; i < n; i++) {
        entries[i].rank = i + 1;
    }

    // Set count
    *count = n;

    // Save to disk
    save_leaderboard(entries, *count);

    return insertPos < 10;
}