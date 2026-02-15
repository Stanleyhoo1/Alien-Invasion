#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>

// Imports raylib
#include "raylib.h" 

// Imports constants and enums in env setup
#include "config.h"

// Imports the structs
#include "classes.h"

// Imports the UI Functions
#include "ui.h"

// Imports the Logic Functions
#include "logic.h"

int main(){
    // Allocate memory for username
    char *username = calloc(MAX_NAME, sizeof(char));
    // Check if memory allocation failed
    if (!username) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Initialize variables
    int index = 0;
    bool title_screen = true;
    bool game_over = false;
    bool end_screen = false;
    bool on_leaderboard = false;
    bool wait_input = false;
    bool pause = false;
    bool die = false;
    bool win = false; // Win is if player places top 10 on leaderboard
    int fps = 5;

    // Initialize game variables
    int num_mines = 5;
    int num_obstacles = 2;
    int saved_people = 0;
    Explosion explosion = {0};
    BoardGeom geom;

    // Allocate memory for obstacles
    Obstacle *obstacles = malloc(num_obstacles * sizeof(Obstacle));
    if (!obstacles) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Allocate memory for leaderboard
    LeaderboardEntry *leaderboard = malloc(MAX_LEADERBOARD_ENTRIES * sizeof(LeaderboardEntry));
    int leaderboardCount = 0;

    // Allocate memory for player, person, mines, and AI path and checks if allocation failed
    Player *player = malloc(sizeof(Player));
    if (!player) {
        printf("Memory allocation failed\n");
        return 1;
    }
    Person *person = malloc(sizeof(Person));
    if (!person) {
        printf("Memory allocation failed\n");
        return 1;
    }
    Mine *mines = calloc(num_mines, sizeof(Mine));
    if (!mines) {
        printf("Memory allocation failed\n");
        return 1;
    }
    Alien *alien = malloc(sizeof(Alien));
    if (!alien) {
        printf("Memory allocation failed\n");
        return 1;
    }
    Position *ai_path = calloc(BOARD_ROWS * BOARD_COLS, sizeof(Position));
    if (!ai_path) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Initialize path length (for displaying AI path)
    int path_length = 0;

    // Gets monitor size
    int monitor = GetCurrentMonitor();
    int SCREEN_WIDTH = GetMonitorWidth(monitor);
    int SCREEN_HEIGHT = GetMonitorHeight(monitor);

    int GAME_HEIGHT = (int)(SCREEN_WIDTH < SCREEN_HEIGHT ? SCREEN_WIDTH : SCREEN_HEIGHT);
    int GAME_WIDTH = GAME_HEIGHT;

    // Screen dimensions for display, same dimesnions for the actual game

    // Initialize window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Alien Invasion");

    // Centers window on screen center coordinates
    int x = (SCREEN_WIDTH - GAME_WIDTH) / 2;
    int y = (SCREEN_HEIGHT - GAME_HEIGHT) / 2;
    SetWindowPosition(x, y);
    
    // Load leaderboard
    load_leaderboard(leaderboard, &leaderboardCount);
    
    // Set target FPS
    SetTargetFPS(fps);

    // Load textures
    Texture2D mineTexture = LoadTexture("assets/mine.png");
    Texture2D heartFullTex = LoadTexture("assets/heart_full.png");
    Texture2D heartEmptyTex = LoadTexture("assets/heart_empty.png");
    Texture2D personTexture = LoadTexture("assets/person.png");
    Texture2D obstacleTexture = LoadTexture("assets/obstacle.png");
    Texture2D alienTexture = LoadTexture("assets/alien.png");
    
    // Load explosion frames
    Texture2D explosionTex[EXP_FRAMES];
    explosionTex[0] = LoadTexture("assets/explosion_1.png");
    explosionTex[1] = LoadTexture("assets/explosion_2.png");
    explosionTex[2] = LoadTexture("assets/explosion_3.png");
    explosionTex[3] = LoadTexture("assets/explosion_4.png");
    explosionTex[4] = LoadTexture("assets/explosion_5.png");
    explosionTex[5] = LoadTexture("assets/explosion_6.png");

    // Audio initialization
    InitAudioDevice();

    // Background music
    Music musicTitle = LoadMusicStream("assets/audio/title_screen.mp3");
    Music musicGame  = LoadMusicStream("assets/audio/gameplay_audio.mp3");
    Music musicWin   = LoadMusicStream("assets/audio/winner.mp3");
    Music musicLose  = LoadMusicStream("assets/audio/loser.mp3");

    // Sound effects
    Sound sPoint     = LoadSound("assets/audio/point.ogg");
    Sound sLevelUp   = LoadSound("assets/audio/level_up.ogg");
    Sound sGameOver  = LoadSound("assets/audio/game_over.ogg");
    Sound sExplosion = LoadSound("assets/audio/explosion.ogg");
    Sound sType      = LoadSound("assets/audio/typing.ogg");

    // Start playing title music
    PlayMusicStream(musicTitle);

    // Set volumes
    SetMusicVolume(musicGame, 0.1f);
    SetMusicVolume(musicWin, 0.3f);
    SetMusicVolume(musicLose, 0.3f);
    SetSoundVolume(sPoint, 0.3f);
    SetSoundVolume(sLevelUp, 0.3f);
    SetSoundVolume(sType, 0.8f);

    // Main game loop
    while (!WindowShouldClose()) {
        // Title screen
        if (title_screen) {
            // Continues playing title music
            UpdateMusicStream(musicTitle);

            // Get input
            int key = GetCharPressed();

            // Accept only printable characters
            if (key >= 32 && key <= 126 && index < MAX_NAME - 1) {
                // Add character to username
                username[index++] = (char)key;
                username[index] = '\0';
                PlaySound(sType);
            }

            // Backspace
            if (IsKeyPressed(KEY_BACKSPACE) && index > 0) {
                // Remove character from username
                username[--index] = '\0';
                PlaySound(sType);
            }

            // Draw title screen
            BeginDrawing();
            draw_title_screen(username);
            EndDrawing();

            // Enter to start game
            if (IsKeyPressed(KEY_ENTER) && index > 0) {
                title_screen = false;

                // Initializes game
                init_game(player, mines, num_mines, obstacles, &num_obstacles, username, person, alien);

                // Waits for input
                wait_input = true;

                // Free username memory and sets pointer to NULL
                free(username);
                username = NULL;

                // Center window on screen
                SetWindowPosition(x, y);

                // Stop title music and play game music
                StopMusicStream(musicTitle);
                PlayMusicStream(musicGame);   
            }
        // Game loop
        } else if (!game_over) {
            // Continues playing game music
            UpdateMusicStream(musicGame);

            // Quit when pressing Q or ESC
            if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) {
                game_over = true;
                // Updates leaderboard with player
                win = update_leaderboard_with_player(leaderboard, &leaderboardCount, player);
                // Sets end screen to true so we know to display end screen next
                end_screen = true;
                // Stops game music and plays game over sound
                StopMusicStream(musicGame);
                PlaySound(sGameOver);
            }

            // Toggle pause on P
            if (IsKeyPressed(KEY_P)) {
                pause = !pause;
            }

            // Toggle player mode on M
            if (IsKeyPressed(KEY_M)) {
                player->mode = (player->mode == MANUAL) ? AI : MANUAL;
                // Set path length to 0 so it doesn't display path when toggling
                if (player->mode == MANUAL) {
                    path_length = 0;
                }
            }

            // If player runs out of lives
            if (player->lives <= 0) {
                game_over = true;
                // Updates leaderboard with player
                win = update_leaderboard_with_player(leaderboard, &leaderboardCount, player);
                // Sets end screen to true so we know to display end screen next
                end_screen = true;
                // Stops game music and plays game over sound
                StopMusicStream(musicGame);
                PlaySound(sGameOver);
            }

            // Changes direction of player based on input if mode is MANUAL and not paused
            if (!pause && player->mode == MANUAL) {
                // If player presses W or UP arrow key
                if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
                    player->direction = UP;
                    // Sets wait_input to false so we know player had made input and can start animating
                    wait_input = false;
                }
                // If player presses S or DOWN arrow key
                if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
                    player->direction = DOWN;
                    wait_input = false;
                }
                // If player presses A or LEFT arrow key
                if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
                    player->direction = LEFT;
                    wait_input = false;
                }
                // If player presses D or RIGHT arrow key
                if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
                    player->direction = RIGHT;
                    wait_input = false;
                }
            }

            // AI logic (not paused and player is in AI mode)
            if (!pause && player->mode == AI) {
                // Optimal AI move for player (prioritizes aliens if possible)
                ai_move(player, mines, num_mines, obstacles, num_obstacles, person, alien, ai_path, &path_length);
            }

            // Updates mines and moves player (not paused not dead and player has made input or is in AI mode)
            if (!pause && !die && (!wait_input || player->mode == AI)) {
                // Updates mines positions (does nothing for now since I set all mines to static)
                update_mines(mines, num_mines, person, player);
                // Moves player
                move_player(player);
            }

            // Respawns player (not paused and player is dead and explosion animation is over)
            if (!pause && die && !explosion.active) {
                // Respawns player
                respawn_player(player, mines, num_mines, obstacles, num_obstacles, person, alien);
                die = false;
                // Sets wait_input to true if player is in manual mode so we know player can make input
                if (player->mode == MANUAL) wait_input = true;
            }

            // Respawns alien when timer reaches 0
            if (!pause && !die && alien->time_left == 0 && !alien->captured && (!wait_input || player->mode == AI)) {
                // Respawns alien
                spawn_alien(alien, player, mines, num_mines, obstacles, num_obstacles, person);
            } else if (!pause && !die && alien->time_left > 0 && !alien->captured && (!wait_input || player->mode == AI)) {
                // Decreases alien timer
                alien->time_left--;
            }

            // Checks if player has saved a person
            if (player->pos.x == person->pos.x && player->pos.y == person->pos.y) {
                // Increases saved people counter
                saved_people++;
                player->people_saved++;
                
                // Increases player score (points per person saved scale up per level)
                player->score+=100*player->level;

                // Plays point sound
                PlaySound(sPoint);

                // If player has saved 5 people (goes to next level)
                if (saved_people >= 5) {
                    // Increases player level
                    player->level++;
                    
                    // Resets saved people counter
                    saved_people = 0;
                    
                    // Increases number of mines by 2
                    num_mines += 2;
                    
                    // Ensures number of mines does not exceed maximum mines
                    if (num_mines > MAX_MINES) num_mines = MAX_MINES;
                    
                    // Reallocates memory for mines
                    mines = realloc(mines, num_mines * sizeof(Mine));
                    
                    // If memory allocation fails
                    if (!mines) {
                        fprintf(stderr, "Memory allocation failed\n");
                        return 1;
                    }
                    
                    // Increases FPS by 2
                    fps += 2;
                    
                    // Ensures FPS does not exceed maximum FPS
                    if (fps > MAX_FPS) fps = MAX_FPS;
                    
                    // Sets target FPS with new fps
                    SetTargetFPS(fps);
                    
                    // Spawns new obstacles
                    spawn_obstacles(&obstacles, &num_obstacles, player, person, alien);
                    
                    // Respawns alien
                    spawn_alien(alien, player, mines, num_mines, obstacles, num_obstacles, person);

                    // Plays level up sound
                    PlaySound(sLevelUp);
                }

                // Spawns new mines
                spawn_mines(mines, num_mines, obstacles, num_obstacles, player, person, alien);
                
                // Spawns new person
                spawn_person(person, player, mines, num_mines, obstacles, num_obstacles);
            }

            // Checks if player has captured an alien
            if (player->pos.x == alien->pos.x && player->pos.y == alien->pos.y && !alien->captured) {
                // Increases aliens captured counter
                player->aliens_captured++;

                // Increases player score
                player->score += alien->points;
                
                // Sets alien as captured
                alien->captured = true;
                
                // Plays point sound
                PlaySound(sPoint);
            }

            // Draws game
            BeginDrawing();
                // draw_game returns game geometry (like the scale of tiles and where they are placed) for THIS frame (will be same for all frames)
                geom = draw_game(player, mines, obstacles, person, num_mines, num_obstacles, alien, ai_path, path_length,
                                 mineTexture, heartFullTex, heartEmptyTex, personTexture, obstacleTexture, alienTexture);

                // Collision check
                if (!pause && is_collision(player, mines, num_mines, obstacles, num_obstacles) && !die) {
                    // Decreases player lives by 1
                    player->lives--;

                    // Gets coordinates of explosion animation
                    int px = geom.left + player->pos.x * geom.cellWidth  + geom.cellWidth  / 2;
                    int py = geom.top  + player->pos.y * geom.cellHeight + geom.cellHeight / 2;

                    // Starts explosion animation
                    start_explosion(&explosion, px, py, geom.cellWidth, geom.cellHeight, 3.0f);
                    die = true;

                    // Plays explosion sound
                    PlaySound(sExplosion);
                }


                // Animates and draws explosion, early returns if not active
                update_and_draw_explosion(&explosion, explosionTex, EXP_FRAMES, 0.1f);

                // Draws pause screen if paused
                if (pause) {
                    // Gets text for pause screen
                    const char *pausedText = "PAUSED";
                    
                    // Gets font size
                    int fontSize = 40;
                    
                    // Gets text width
                    int tw = MeasureText(pausedText, fontSize);
                    
                    // Gets x and y coordinates for text
                    int x = (GAME_WIDTH - tw) / 2;
                    int y = GAME_HEIGHT / 2 - fontSize / 2;
                    
                    // Draws text
                    DrawText(pausedText, x, y, fontSize, RED);
                }
            EndDrawing();
        // Draws end screen if end screen is active
        } else if (end_screen) {
            // Draws end screen
            BeginDrawing();
            draw_end_screen(player);
            EndDrawing();

            // Press any key to go to leaderboard
            if (GetKeyPressed() != 0) {
                end_screen = false;
                // Sets leaderboard to true to tell us to display leaderboard screen
                on_leaderboard = true;
                // Stops game music and plays win/lose music
                StopMusicStream(musicGame);
                PlaySound(sType);

                // Plays win/lose music based on if they made top 10
                if (win) {
                    PlayMusicStream(musicWin);
                } else {
                    PlayMusicStream(musicLose);
                }
            }
        // Draws leaderboard screen if leaderboard is active
        } else if (on_leaderboard) {
            // Updates music
            if (win) {
                UpdateMusicStream(musicWin);
            } else {
                UpdateMusicStream(musicLose);
            }

            // Draws leaderboard screen
            BeginDrawing();
            draw_leaderboard_screen(leaderboard, leaderboardCount, player);
            EndDrawing();

            // Press any key to exit program
            if (GetKeyPressed() != 0) {
                // Sets leaderboard to false to tell us to exit leaderboard screen, will now exit while loop
                on_leaderboard = false;
                // Stops win/lose music
                if (win) {
                    StopMusicStream(musicWin);
                } else {
                    StopMusicStream(musicLose);
                }
            }
        // If none of the above are true, break out of loop, already displayed everything
        } else {
            break;
        }
    }

    // Free allocated memory
    free(mines);
    free(obstacles);
    free(person);
    free(player);
    free(leaderboard);
    free(alien);

    // Sets pointers to NULL to prevent memory leaks
    mines = NULL;
    obstacles = NULL;
    person = NULL;
    player = NULL;
    leaderboard = NULL;

    // Unloads textures
    UnloadTexture(mineTexture);
    UnloadTexture(heartFullTex);
    UnloadTexture(heartEmptyTex);
    UnloadTexture(personTexture);
    UnloadTexture(obstacleTexture);

    // Unloads explosion frames
    for (int i = 0; i < EXP_FRAMES; i++) {
        UnloadTexture(explosionTex[i]);
    }

    // Unloads music
    UnloadMusicStream(musicTitle);
    UnloadMusicStream(musicGame);
    UnloadMusicStream(musicWin);
    UnloadMusicStream(musicLose);

    // Unloads sounds
    UnloadSound(sPoint);
    UnloadSound(sType);
    UnloadSound(sLevelUp);
    UnloadSound(sGameOver);
    UnloadSound(sExplosion);
    
    // Closes audio device
    CloseAudioDevice();

    // Closes window
    CloseWindow();
    return 0;
}