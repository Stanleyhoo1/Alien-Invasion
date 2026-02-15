#ifndef UI_H
#define UI_H

#include "classes.h"
#include "raylib.h"

// UI Functions
// Draws title screen
void draw_title_screen(const char *username);

// Draws end screen
void draw_end_screen(Player *player);

// Draws drone
void draw_drone(Player *player, int cellW, int cellH, int boardLeft, int boardTop);

// Draws game
BoardGeom draw_game(Player *player, Mine mines[], Obstacle obstacles[], Person *person, int num_mines, int num_obstacles, Alien *alien, Position ai_path[], int path_length, Texture2D mineTexture, Texture2D heartFullTex, Texture2D heartEmptyTex, Texture2D personTexture, Texture2D obstacleTexture, Texture2D alienTexture);

// Explosion animation
void start_explosion(Explosion *e, float x, float y, float w, float h, float scale);
void update_and_draw_explosion(Explosion *e, Texture2D frames[], int numFrames, float frameDuration);

// Draws leaderboard screen
void draw_leaderboard_screen(LeaderboardEntry entries[], int count, Player *currentPlayer);

#endif