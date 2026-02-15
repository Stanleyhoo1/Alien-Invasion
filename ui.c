#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>

#include "raylib.h"
#include "config.h"
#include "classes.h"
#include "logic.h"

// Draws title screen
void draw_title_screen(const char *username) {
    int SCREEN_WIDTH  = GetScreenWidth();
    int SCREEN_HEIGHT = GetScreenHeight();

    ClearBackground((Color){10, 10, 30, 255});  // dark space-like background

    // Dynamic font sizes (I was rescaling a lot)
    int fsTitle  = SCREEN_HEIGHT * 0.06;
    int fsStory  = SCREEN_HEIGHT * 0.032;
    int fsInst   = SCREEN_HEIGHT * 0.028;
    int fsPrompt = SCREEN_HEIGHT * 0.034;
    int fsUser   = SCREEN_HEIGHT * 0.040;
    int fsStart  = SCREEN_HEIGHT * 0.035;

    // Title positions
    int yTitle  = SCREEN_HEIGHT * 0.04;

    // Story positions
    int yStory1 = SCREEN_HEIGHT * 0.20;
    int yStory2 = SCREEN_HEIGHT * 0.25;
    int yStory3 = SCREEN_HEIGHT * 0.30;
    int yStory4 = SCREEN_HEIGHT * 0.35;

    // Instructions positions
    int yInstTitle = SCREEN_HEIGHT * 0.45;
    int yInst1     = SCREEN_HEIGHT * 0.515;
    int yInst2     = SCREEN_HEIGHT * 0.555;
    int yInst3     = SCREEN_HEIGHT * 0.595;
    int yInst4     = SCREEN_HEIGHT * 0.635;
    int yInst5     = SCREEN_HEIGHT * 0.675;
    int yInst6     = SCREEN_HEIGHT * 0.715;
    int yInst7     = SCREEN_HEIGHT * 0.755;

    // Prompt positions
    int yPrompt = SCREEN_HEIGHT * 0.82;
    int yUser   = SCREEN_HEIGHT * 0.87;
    int yStart  = SCREEN_HEIGHT * 0.93;

    // Title bar decoration
    const char *title = "ALIEN INVASION";
    int titleWidth = MeasureText(title, fsTitle);

    int barPaddingX = 40;
    int barPaddingY = 10;
    int barX = (SCREEN_WIDTH - (titleWidth + 2 * barPaddingX)) / 2;
    int barY = yTitle - barPaddingY;
    int barW = titleWidth + 2 * barPaddingX;
    int barH = fsTitle + 2 * barPaddingY;

    // Draws title bar
    DrawRectangle(barX, barY, barW, barH, (Color){25, 25, 60, 200});
    DrawRectangleLines(barX, barY, barW, barH, (Color){0, 230, 118, 255});

    DrawText(title,
             (SCREEN_WIDTH - titleWidth) / 2,
             yTitle,
             fsTitle,
             (Color){0, 255, 180, 255});

    // Draws subtitle
    const char *subtitle = "Humanity's last hope is in your hands.";
    int fsSubtitle = SCREEN_HEIGHT * 0.026;
    DrawText(subtitle,
             (SCREEN_WIDTH - MeasureText(subtitle, fsSubtitle)) / 2,
             yTitle + fsTitle + 40,
             fsSubtitle,
             LIGHTGRAY);

    // Draws story text
    const char *story1 = "It is the year 2140. A rogue alien fleet has descended upon Earth.";
    const char *story2 = "Cities are burning, communication is down, and humanity is on the brink of extinction.";
    const char *story3 = "You pilot the last functional rescue drone. Your mission:";
    const char *story4 = "Find survivors, avoid alien traps, and keep the drone intact.";

    DrawText(story1, (SCREEN_WIDTH - MeasureText(story1, fsStory)) / 2, yStory1, fsStory, LIGHTGRAY);
    DrawText(story2, (SCREEN_WIDTH - MeasureText(story2, fsStory)) / 2, yStory2, fsStory, LIGHTGRAY);
    DrawText(story3, (SCREEN_WIDTH - MeasureText(story3, fsStory)) / 2, yStory3, fsStory, RAYWHITE);
    DrawText(story4, (SCREEN_WIDTH - MeasureText(story4, fsStory)) / 2, yStory4, fsStory, LIGHTGRAY);

    // Draws instructions title
    const char *instTitle = "Controls & Gameplay";
    DrawText(instTitle,
             (SCREEN_WIDTH - MeasureText(instTitle, fsInst)) / 2,
             yInstTitle,
             fsInst,
             (Color){0, 255, 180, 255});

    // Draws instructions
    const char *inst1 = "- Move: W A S D or Arrow Keys";
    const char *inst2 = "- Pause / Resume: P";
    const char *inst3 = "- Quit: Q or ESC";
    const char *inst4 = "- Save survivors to earn points";
    const char *inst5 = "- Rescue 5 humans to level up";
    const char *inst6 = "- Capture aliens for bonus points!";
    const char *inst7 = "- Press M to toggle Manual / AI Drone Mode";

    DrawText(inst1, (SCREEN_WIDTH - MeasureText(inst1, fsInst)) / 2, yInst1, fsInst, RAYWHITE);
    DrawText(inst2, (SCREEN_WIDTH - MeasureText(inst2, fsInst)) / 2, yInst2, fsInst, RAYWHITE);
    DrawText(inst3, (SCREEN_WIDTH - MeasureText(inst3, fsInst)) / 2, yInst3, fsInst, RAYWHITE);
    DrawText(inst4, (SCREEN_WIDTH - MeasureText(inst4, fsInst)) / 2, yInst4, fsInst, GRAY);
    DrawText(inst5, (SCREEN_WIDTH - MeasureText(inst5, fsInst)) / 2, yInst5, fsInst, GRAY);
    DrawText(inst6, (SCREEN_WIDTH - MeasureText(inst6, fsInst)) / 2, yInst6, fsInst, GRAY);
    DrawText(inst7, (SCREEN_WIDTH - MeasureText(inst7, fsInst)) / 2, yInst7, fsInst, (Color){0, 255, 180, 255});

    // Draws username prompt
    const char *prompt = "Enter your callsign:";
    DrawText(prompt,
             (SCREEN_WIDTH - MeasureText(prompt, fsPrompt)) / 2,
             yPrompt,
             fsPrompt,
             (Color){0, 255, 180, 255});

    DrawText(username,
             (SCREEN_WIDTH - MeasureText(username, fsUser)) / 2,
             yUser,
             fsUser,
             RAYWHITE);

    // Draws start message
    const char *startMsg = "Press ENTER to launch mission";
    DrawText(startMsg,
             (SCREEN_WIDTH - MeasureText(startMsg, fsStart)) / 2,
             yStart,
             fsStart,
             (Color){0, 255, 180, 255});
}

// Draws end screen
void draw_end_screen(Player *player) {
    int monitor = GetCurrentMonitor();
    int GAME_WIDTH = GetMonitorWidth(monitor);
    int GAME_HEIGHT = GetMonitorHeight(monitor);

    ClearBackground((Color){20, 20, 20, 255}); // dark background

    // Draws GAME OVER title
    const char *title = "GAME OVER";
    int titleFontSize = 120;
    int titleWidth = MeasureText(title, titleFontSize);
    int titleX = (GAME_WIDTH - titleWidth) / 2;
    int titleY = GAME_HEIGHT * 0.25f;

    DrawText(title, titleX, titleY, titleFontSize, RED);

    // Draws score text
    char text[64];
    snprintf(text, sizeof(text), "Final Score: %lld", player->score);

    int scoreFontSize = 30;
    int scoreWidth = MeasureText(text, scoreFontSize);
    int scoreX = (GAME_WIDTH - scoreWidth) / 2;
    int scoreY = titleY + titleFontSize + 40;

    DrawText(text, scoreX, scoreY, scoreFontSize, RAYWHITE);

    // Draws levels passed text
    snprintf(text, sizeof(text), "Levels Passed: %d", player->level-1);

    int levelsPassedFontSize = 30;
    int levelsPassedWidth = MeasureText(text, levelsPassedFontSize);
    int levelsPassedX = (GAME_WIDTH - levelsPassedWidth) / 2;
    int levelsPassedY = scoreY + scoreFontSize + 40;

    DrawText(text, levelsPassedX, levelsPassedY, levelsPassedFontSize, RAYWHITE);

    // Draws people saved text
    snprintf(text, sizeof(text), "People Saved: %d", player->people_saved);

    int peopleSavedFontSize = 30;
    int peopleSavedWidth = MeasureText(text, peopleSavedFontSize);
    int peopleSavedX = (GAME_WIDTH - peopleSavedWidth) / 2;
    int peopleSavedY = levelsPassedY + levelsPassedFontSize + 40;

    DrawText(text, peopleSavedX, peopleSavedY, peopleSavedFontSize, RAYWHITE);

    // Draws aliens captured text
    snprintf(text, sizeof(text), "Aliens Captured: %d", player->aliens_captured);

    int aliensCapturedFontSize = 30;
    int aliensCapturedWidth = MeasureText(text, aliensCapturedFontSize);
    int aliensCapturedX = (GAME_WIDTH - aliensCapturedWidth) / 2;
    int aliensCapturedY = peopleSavedY + peopleSavedFontSize + 40;

    DrawText(text, aliensCapturedX, aliensCapturedY, aliensCapturedFontSize, RAYWHITE);

    // Draws prompt text
    const char *prompt = "Press any key to view the leaderboard";
    int promptFontSize = 24;
    int promptWidth = MeasureText(prompt, promptFontSize);
    int promptX = (GAME_WIDTH - promptWidth) / 2;
    int promptY = aliensCapturedY + aliensCapturedFontSize + 60;

    DrawText(prompt, promptX, promptY, promptFontSize, LIGHTGRAY);
}


// Draws the drone facing the direction it is moving
void draw_drone(Player *player, int cellW, int cellH, int boardLeft, int boardTop) {
    int px = player->pos.x;
    int py = player->pos.y;

    // HEAD coordinates are always on the player's current position
    int hx = px;
    int hy = py;

    // BODY coordinates depend on direction
    int bx = px;
    int by = py;

    // Adjusts body coordinates based on direction
    switch (player->direction) {
        // Body is above the head
        case UP:
            by = py + 1;  
            break;
        // Body is below the head
        case DOWN:
            by = py - 1;  
            break;
        // Body is to the right of the head
        case LEFT:
            bx = px + 1;  
            break;
        // Body is to the left of the head
        case RIGHT:
            bx = px - 1;
            break;
    }

    // Draws drone body
    DrawRectangle(bx * cellW + boardLeft, by * cellH + boardTop, cellW, cellH, BLUE);

    // Draws drone head
    DrawRectangle(hx * cellW + boardLeft, hy * cellH + boardTop, cellW, cellH, SKYBLUE);

    // Draws small arrow to show direction clearly
    DrawCircle(hx * cellW + cellW/2 + boardLeft, hy * cellH + cellH/2 + boardTop, cellW*0.2, DARKBLUE);
}

// Draws game board
BoardGeom draw_game(Player *player, Mine mines[], Obstacle obstacles[], Person *person, int num_mines, int num_obstacles, Alien *alien, Position ai_path[], int path_length, Texture2D mineTexture, Texture2D heartFullTex, Texture2D heartEmptyTex, Texture2D personTexture, Texture2D obstacleTexture, Texture2D alienTexture) {
    // Gets monitor dimensions
    int monitor = GetCurrentMonitor();
    int monitorW = GetMonitorWidth(monitor);
    int monitorH = GetMonitorHeight(monitor);

    // Gets game dimensions (square based on monitor size)
    int GAME_HEIGHT = (int)(monitorW < monitorH ? monitorW : monitorH);
    int GAME_WIDTH = GAME_HEIGHT;
    
    // Space-like background
    ClearBackground((Color){10, 10, 30, 255});

    // Board layout
    const int boardPaddingSide = 60;   // left/right padding from window edges
    const int boardPaddingTop  = 100;  // top padding (leave room for UI)
    const int boardPaddingBot  = 40;   // bottom padding

    // Board dimensions
    int boardWidth  = GAME_WIDTH - 2 * boardPaddingSide;
    int boardHeight = GAME_HEIGHT - boardPaddingTop - boardPaddingBot;

    // Board position
    int boardLeft = monitorW/2-GAME_WIDTH/2 + boardPaddingSide;
    int boardTop  = boardPaddingTop;

    // Cell dimensions
    int cellWidth  = boardWidth  / BOARD_COLS;
    int cellHeight = boardHeight / BOARD_ROWS;

    // Board background + boundary
    Color boardFill   = (Color){15, 15, 45, 255};
    Color boardBorder = (Color){0, 255, 180, 255};   // same neon green as title

    // Draws board background and boundary
    DrawRectangle(boardLeft, boardTop, boardWidth, boardHeight, boardFill);
    DrawRectangleLines(boardLeft, boardTop, boardWidth, boardHeight, boardBorder);

    // Grid lines color (subtle)
    Color gridColor = (Color){40, 40, 80, 255};

    int x_padding = boardLeft - cellWidth;

    // Draws grid lines
    // Vertical lines
    for (int c = 1; c < BOARD_COLS + 1; c++) {
        int x = boardLeft + c * cellWidth;
        DrawLine(x, boardTop, x, boardTop + boardHeight, gridColor);
    }

    // Horizontal lines
    for (int r = 1; r < BOARD_ROWS + 1; r++) {
        int y = boardTop + r * cellHeight;
        DrawLine(boardLeft, y, boardLeft + boardWidth, y, gridColor);
    }

    // Draw mines inside board
    for (int i = 0; i < num_mines; i++) {
        int x = mines[i].pos.x;
        int y = mines[i].pos.y;

        // Source rectangle for mine texture
        Rectangle src = { 0, 0, (float)mineTexture.width, (float)mineTexture.height };

        // Destination rectangle for mine texture
        Rectangle dest = {
            boardLeft + x * cellWidth,
            boardTop  + y * cellHeight,
            (float)cellWidth,
            (float)cellHeight
        };

        // Draws mine texture
        DrawTexturePro(mineTexture, src, dest, (Vector2){0,0}, 0.0f, WHITE);
    }

    // Draw obstacles (cross of wall tiles)
    for (int i = 0; i < num_obstacles; i++) {
        int cx = obstacles[i].pos.x;   // center in grid coords
        int cy = obstacles[i].pos.y;

        // Source rectangle for obstacle texture
        Rectangle wallSrc = { 0, 0, (float)obstacleTexture.width, (float)obstacleTexture.height };

        // Horizontal arm
        for (int x = cx - obstacles[i].width/2; x <= cx + obstacles[i].width/2; x++) {
            Rectangle dest = {
                boardLeft + x * cellWidth,
                boardTop  + cy * cellHeight,
                (float)cellWidth,
                (float)cellHeight
            };

            // Draws obstacle texture
            DrawTexturePro(obstacleTexture, wallSrc, dest, (Vector2){0,0}, 0.0f, WHITE);
        }

        // Vertical arm
        for (int y = cy - obstacles[i].height/2; y <= cy + obstacles[i].height/2; y++) {
            Rectangle dest = {
                boardLeft + cx * cellWidth,
                boardTop  + y * cellHeight,
                (float)cellWidth,
                (float)cellHeight
            };

            // Draws obstacle texture
            DrawTexturePro(obstacleTexture, wallSrc, dest, (Vector2){0,0}, 0.0f, WHITE);
        }
    }

    // Draw player (drone) on board
    draw_drone(player, cellWidth, cellHeight, boardLeft, boardTop);

    // Draw person (rescued human) on board
    if (person != NULL) {
        int gx = person->pos.x;
        int gy = person->pos.y;

        // Person dimensions
        float drawW = cellWidth * 3;
        float drawH = cellHeight;

        // Source rectangle for person texture
        Rectangle src = { 0, 0, (float)personTexture.width, (float)personTexture.height };

        // Destination rectangle for person texture
        float destX = boardLeft + gx * cellWidth + (cellWidth - drawW) / 2.0f;
        float destY = boardTop  + gy * cellHeight;

        Rectangle dest = { destX, destY, drawW, drawH };

        // Draws person texture
        DrawTexturePro(personTexture, src, dest, (Vector2){0,0}, 0.0f, WHITE);
    }

    // Draws alien on board
    if (alien != NULL && alien->captured == false) {
        int gx = alien->pos.x;
        int gy = alien->pos.y;

        // Alien dimensions
        float drawW = cellWidth;
        float drawH = cellHeight;

        // Source rectangle for alien texture
        Rectangle src = { 0, 0, (float)alienTexture.width, (float)alienTexture.height };

        // Destination rectangle for alien texture
        float destX = boardLeft + gx * cellWidth + (cellWidth - drawW) / 2.0f;
        float destY = boardTop  + gy * cellHeight;

        Rectangle dest = { destX, destY, drawW, drawH };

        // Draws alien texture
        DrawTexturePro(alienTexture, src, dest, (Vector2){0,0}, 0.0f, WHITE);
    }

    // Draw AI path
    for (int i = 0; i < path_length; i++) {
        int gx = ai_path[i].x;  // grid x
        int gy = ai_path[i].y;  // grid y

        int x = boardLeft + gx * cellWidth;
        int y = boardTop  + gy * cellHeight;

        // semi-transparent yellow overlay
        DrawRectangle(x, y, cellWidth, cellHeight, (Color){255, 255, 0, 80});
        DrawRectangleLines(x, y, cellWidth, cellHeight, YELLOW);
    }

    // UI: Hearts (top-right) with dark strip behind
    const int maxLives  = MAX_LIVES;
    const int heartSize = 32;
    const int padding   = 10;
    const int spacing   = 4;

    // Total width of hearts + spacing
    int totalHeartsWidth = maxLives * heartSize + (maxLives - 1) * spacing;

    // Hearts start position
    int heartsStartX = x_padding + GAME_WIDTH - padding - totalHeartsWidth;
    int heartsY      = padding;

    // Background bar for hearts + level/score
    int uiBarHeight = heartSize * 2 + 20;

    // Draws background bar for hearts + level/score
    DrawRectangle(0, 0, monitorW, uiBarHeight, (Color){15, 15, 40, 220});
    DrawLine(0, uiBarHeight, monitorW, uiBarHeight, (Color){0, 255, 180, 100});

    for (int i = 0; i < maxLives; i++) {
        // Heart texture
        Texture2D tex = (i < player->lives) ? heartFullTex : heartEmptyTex;

        // Source rectangle for heart texture
        Rectangle src  = { 0, 0, (float)tex.width, (float)tex.height };

        // Destination rectangle for heart texture
        Rectangle dest = {
            heartsStartX + i * (heartSize + spacing),
            heartsY,
            (float)heartSize,
            (float)heartSize
        };

        // Draws heart texture
        DrawTexturePro(tex, src, dest, (Vector2){0,0}, 0.0f, WHITE);
    }

    // UI: Username (top center)
    if (player->name[0] != '\0') {
        int fontSize  = 24;

        // Text width of username
        int textWidth = MeasureText(player->name, fontSize);

        // Username position
        int x = x_padding + (GAME_WIDTH - textWidth) / 2;
        int y = heartsY + heartSize / 4;

        // Draws username
        DrawText(player->name, x, y, fontSize, LIGHTGRAY);
    }

    // UI: Player mode (top-left)
    int modeFontSize = 20;

    // Player mode text
    const char *modeText = (player->mode == MANUAL)
        ? "Mode: Manual"
        : "Mode: AI";

    // Draws player mode
    DrawText(modeText,
             x_padding + 30,
             heartsY + heartSize / 4,
             modeFontSize,
             (Color){0, 255, 180, 255});  // neon green to match theme

    // UI: Score & Level (top-right under hearts)
    int uiFontSize = 20;
    int rightMargin = padding;

    // Buffer for score and level text
    char buf[64];

    // Level
    snprintf(buf, sizeof(buf), "Level: %d", player->level);

    // Level position
    int levelX = x_padding + GAME_WIDTH - rightMargin - MeasureText(buf, uiFontSize);
    int levelY = heartsY + heartSize + 4;

    // Draws level
    DrawText(buf, levelX, levelY, uiFontSize, RAYWHITE);

    // Score
    snprintf(buf, sizeof(buf), "Score: %lld", player->score); 

    // Score position
    int scoreX = x_padding + GAME_WIDTH - rightMargin - MeasureText(buf, uiFontSize);
    int scoreY = levelY + uiFontSize + 2;

    // Draws score
    DrawText(buf, scoreX, scoreY, uiFontSize, LIGHTGRAY);

    // Returns board geometry
    BoardGeom g = (BoardGeom){ boardLeft, boardTop, cellWidth, cellHeight };
    return g;
}

// Starts explosion animation at given position
void start_explosion(Explosion *e, float x, float y, float w, float h, float scale) {
    e->active = true;

    // Explosion position
    e->pos.x = x;
    e->pos.y = y;

    // Explosion size
    e->w = w*scale;
    e->h = h*scale;

    // Explosion frame
    e->currentFrame = 0;
    e->frameTimer = 0.0f;
}

// Updates and draws explosion animation
void update_and_draw_explosion(Explosion *e, Texture2D frames[], int numFrames, float frameDuration) {
    // If explosion is not active, return
    if (!e->active) return;

    // Update frame timer
    e->frameTimer += GetFrameTime();

    // If frame timer is greater than frame duration, update frame
    if (e->frameTimer >= frameDuration) {
        e->frameTimer -= frameDuration;
        e->currentFrame++;

        // If current frame is greater than number of frames, reset
        if (e->currentFrame >= numFrames) {
            e->active = false;
            return;
        }
    }

    // Get current frame
    Texture2D tex = frames[e->currentFrame];

    // Source rectangle for current frame
    Rectangle src = { 0, 0, (float)tex.width, (float)tex.height };

    // Destination rectangle for current frame
    Rectangle dest = {
        e->pos.x,
        e->pos.y,
        e->w,          // cellWidth
        e->h           // cellHeight
    };

    // Origin for rotation
    Vector2 origin = { e->w / 2.0f, e->h / 2.0f };

    // Draw texture
    DrawTexturePro(tex, src, dest, origin, 0.0f, WHITE);
}

// Draw leaderboard screen with current player highlighted in yellow
void draw_leaderboard_screen(LeaderboardEntry entries[], int count, Player *currentPlayer) {
    int monitor = GetCurrentMonitor();
    int monitorW = GetMonitorWidth(monitor);
    int monitorH = GetMonitorHeight(monitor);

    int GAME_WIDTH = (int)(monitorW < monitorH ? monitorW : monitorH);
    int GAME_HEIGHT = GAME_WIDTH;

    int x_padding = abs(monitorW - GAME_WIDTH) / 2;
    
    // Dark background
    ClearBackground((Color){15, 15, 25, 255});

    // Title
    const char *title = "LEADERBOARD";
    int titleSize = 50;

    // Title position
    int titleWidth = MeasureText(title, titleSize);
    int titleX = x_padding + (GAME_WIDTH - titleWidth) / 2;
    int titleY = 40;

    // Draws title
    DrawText(title, titleX, titleY, titleSize, RAYWHITE);

    // Column headers
    int headerY = titleY + titleSize + 30;
    int fontSize = 22;

    // Column positions
    int colRankX  = x_padding + 80;
    int colNameX  = x_padding + 160;
    int colScoreX = x_padding + GAME_WIDTH - 280;
    int colLevelX = x_padding + GAME_WIDTH - 120;

    // Draws column headers
    DrawText("Rank",  colRankX,  headerY, fontSize, LIGHTGRAY);
    DrawText("Name",  colNameX,  headerY, fontSize, LIGHTGRAY);
    DrawText("Score", colScoreX, headerY, fontSize, LIGHTGRAY);
    DrawText("Level", colLevelX, headerY, fontSize, LIGHTGRAY);

    // Row positions
    int rowY = headerY + fontSize + 10;
    int rowHeight = fontSize + 6;

    // Draws leaderboard entries
    for (int i = 0; i < count; i++) {
        LeaderboardEntry *e = &entries[i];

        // Current player check
        bool isCurrent = false;
        if (currentPlayer && currentPlayer->name[0] != '\0') {
            // Match by name, score, and level
            if (strcmp(e->name, currentPlayer->name) == 0 &&
                e->score == currentPlayer->score &&
                e->level == currentPlayer->level) {
                isCurrent = true;
            }
        }

        // Text colors
        Color textColor = RAYWHITE;
        Color bgColor   = (Color){0, 0, 0, 0};

        // Current player highlight
        if (isCurrent) {
            bgColor   = YELLOW;
            textColor = BLACK;
        }

        // Highlight row background for current player
        if (isCurrent) {
            DrawRectangle(x_padding + 50, rowY - 2,
                          GAME_WIDTH - 100,
                          rowHeight + 4,
                          bgColor);
        }

        // Row data
        char buf[64];

        // Rank
        snprintf(buf, sizeof(buf), "%d", e->rank);
        DrawText(buf, colRankX, rowY, fontSize, textColor);

        // Name
        DrawText(e->name, colNameX, rowY, fontSize, textColor);

        // Score
        snprintf(buf, sizeof(buf), "%lld", e->score);
        DrawText(buf, colScoreX, rowY, fontSize, textColor);

        // Level
        snprintf(buf, sizeof(buf), "%d", e->level);
        DrawText(buf, colLevelX, rowY, fontSize, textColor);

        // Next row
        rowY += rowHeight + 4;
    }

    // Prompt to close
    const char *prompt = "Press any key to close the game";
    int promptSize = 20;
    int promptWidth = MeasureText(prompt, promptSize);
    int promptX = x_padding + (GAME_WIDTH - promptWidth) / 2;
    int promptY = GAME_HEIGHT - 60;

    // Draws prompt
    DrawText(prompt, promptX, promptY, promptSize, LIGHTGRAY);
}