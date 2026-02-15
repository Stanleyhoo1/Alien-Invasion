#ifndef LOGIC_H
#define LOGIC_H

#include "classes.h"

// Game Logic Functions
// Initializes game
void init_game(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int *num_obstacles, char *username, Person *person, Alien *alien);

// Moves player based on direction they are facing
void move_player(Player *player);

// Checks for collision with mines or obstacles or wall
bool is_collision(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles);

// Checks if mine can move in a direction
bool valid_mine_move(Mine *mine, Person *person, Player *player);

// Updates mines positions
void update_mines(Mine mines[], int num_mines, Person *person, Player *player);

// Spawns person at random position
void spawn_person(Person *person, Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles);

// Respawns player at center of board when they die
void respawn_player(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Person *person, Alien *alien);

// Spawns mines
// Logic for spawning indivdual mine
void spawn_mine(Mine *mine, Obstacle obstacles[], int num_obstacles, Player *player, Person *person, Alien *alien, MineMode mode, int speed);
// Spawns multiple mines, mode and speed based on level (disabled for now)
void spawn_mines(Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Player *player, Person *person, Alien *alien);

// Spawns obstacles
// Logic for spawning individual obstacle
void spawn_obstacle(Obstacle *obstacle, Player *player, Person *person, Alien *alien, int width, int height);
// Spawns multiple obstacles based on level (varies size and number)
void spawn_obstacles(Obstacle **obstacles, int *num_obstacles, Player *player, Person *person, Alien *alien);

// Spawns alien
void spawn_alien(Alien *alien, Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Person *person);

// Gets manhattan distance between two points
int get_distance(Position pos1, Position pos2);

// Find path using A* algorithm
bool astar_next_step(Position start, Position goal, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Position *outNext, Position *ai_path, int *path_length);

// Moves AI player based on next step in path
void ai_move(Player *player, Mine mines[], int num_mines, Obstacle obstacles[], int num_obstacles, Person *person, Alien *alien, Position *ai_path, int *path_length);

// Loads leaderboard from file
int  load_leaderboard(LeaderboardEntry *entries, int *count);

// Saves leaderboard to file
void save_leaderboard(LeaderboardEntry *entries, int count);

// Updates leaderboard with player
bool update_leaderboard_with_player(LeaderboardEntry *entries, int *count, Player *player);

// Checks if mine occupies a position
bool is_mine_at(int x, int y, Mine mines[], int num_mines);

// Checks if obstacle occupies a position
bool is_obstacle_at(int x, int y, Obstacle obstacles[], int num_obstacles);

#endif 