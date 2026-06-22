#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdlib.h>

#define SCREEN_WIDTH 870
#define SCREEN_HEIGHT 950
#define SCREEN_FPS 60
#define SCREEN_TICKS_PER_FRAME 1000 / SCREEN_FPS
#define TILE_SIZE 37
#define TILE_MARGIN 0
#define INITIAL_X 4
#define INITIAL_Y 0
#define BOARD_WIDTH 12
#define BOARD_HEIGHT 24
#define BOARD_X_ORIGIN 246
#define BOARD_Y_ORIGIN 19

enum sense { COUNTER_CLOCKWISE = -1, CLOCKWISE = 1, DOUBLE_CLOCKWISE = 2 };

typedef enum { STATE_MENU, STATE_PLAYING, STATE_PAUSED, STATE_GAMEOVER } GamePhase;

typedef struct Texto {
    char string[100];
    TTF_Font *font;
    SDL_Color color;
    SDL_Texture *texture;
    SDL_Rect rect;
    float size;
} Text;

typedef struct Fuentes {
    TTF_Font *font;
    char *path;
    Uint8 size;
} FontInfo;

typedef struct Piezas {
    char shape;
    Uint8 nShape;
    Uint8 size;
    bool matrix[4][4];
    Sint8 x, y;
    SDL_Rect rects[4];
} Tetromino;

typedef struct Tablero {
    char matrix[BOARD_HEIGHT][BOARD_WIDTH];
} Playfield;

typedef struct GameState {
    GamePhase phase;
    bool running;
    bool restart;
    bool gameOver;

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event events;

    Playfield playfield;
    Tetromino curr, next, holder;

    FontInfo upheavalFont;
    Text *textFPS, *textIntruc, *textScore, *textLevel, *textLines, *textRecord;

    SDL_Texture *gameboardInt, *gameboardExt;
    SDL_Texture *blockColors[7], *ghostBlock, *lockBlock;
    SDL_Texture *backgrounds[4], *gameOverTextures[9];
    SDL_Rect gameOverRect;

    size_t currBackground;
    size_t currGameOverTitle;

    bool up, right, left, softDrop, hardDrop, fall, hold;
    Sint8 rotation;
    bool rotated, shifted;

    Uint8 bags[2][7];
    size_t currBag;
    size_t indexBag;
    Uint8 nDrops;
    bool droped;
    bool holded, firstHold;
    Uint8 lastDropedRow, lastDropedSize;
    Uint8 lastStackRow;
    bool lock_delay;
    Uint8 countLocks;
    Uint32 fallDelay;

    bool nextLevel;
    bool newScore;
    Uint8 clearedLines;
    Uint8 level, combo;
    Uint32 totalCleared, currentLines;
    Sint32 score;
    float difficulty;

    float FPS;
    Uint64 totalFrames;
    Uint64 start_time, current_time, capTimer, frame_time, lock_timer;

    bool test;
} GameState;

extern const Tetromino tetrominoes[7];
extern const char *blockPaths[9];
extern const char *backgroundsPath[4];
extern const char *gameOverPath[5];
