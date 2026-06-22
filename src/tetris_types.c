#include "tetris_types.h"

const Tetromino tetrominoes[7] = {
    //! L BLOCK
    {'L', 0, 3,
    {
        {0, 0, 1, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    INITIAL_X, INITIAL_Y,
    {{0}, {0}, {0}, {0}}},
    //! Z BLOCK
    {'Z', 1, 3,
    {
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    INITIAL_X, INITIAL_Y,
    {{0}, {0}, {0}, {0}}},
    //! I BLOCK
    {'I', 2, 4,
    {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    INITIAL_X, INITIAL_Y,
    {{0}, {0}, {0}, {0}}},
    //! J BLOCK
    {'J', 3, 3,
    {
        {1, 0, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }, INITIAL_X, INITIAL_Y,
    {{0}, {0}, {0}, {0}}},
    //! O BLOCK
    {'O', 4, 2,
    {
        {1, 1, 0, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    INITIAL_X + 1, INITIAL_Y,
    {{0}, {0}, {0}, {0}}},
    //! S BLOCK
    {'S', 5, 3,
    {
        {0, 1, 1, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }, INITIAL_X, INITIAL_Y,
    {{0}, {0}, {0}, {0}}},
    //! T BLOCK
    {'T', 6, 3,
    {
        {0, 1, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }, INITIAL_X, INITIAL_Y,
    {{0}, {0}, {0}, {0}}}};

const char *blockPaths[] = {"assets/blocks/L.png", "assets/blocks/Z.png",     "assets/blocks/I.png",
                            "assets/blocks/J.png", "assets/blocks/O.png",     "assets/blocks/S.png",
                            "assets/blocks/T.png", "assets/blocks/ghost.png", "assets/blocks/lock.png"};

const char *backgroundsPath[] = {"assets/backgrounds/lvl1.png", "assets/backgrounds/lvl2v2.png",
                                 "assets/backgrounds/lvl3v2.png", "assets/backgrounds/lvl4v2.png"};

const char *gameOverPath[] = {"assets/backgrounds/gameover/game-over.png", "assets/backgrounds/gameover/game-over1.png",
                              "assets/backgrounds/gameover/game-over2.png",
                              "assets/backgrounds/gameover/game-over3.png",
                              "assets/backgrounds/gameover/game-over4.png"};
