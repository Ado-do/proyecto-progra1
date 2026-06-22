#pragma once
#include "tetris_types.h"

void initPlayfield(GameState *game);
void gameUpdate(GameState *game);
void updatePlayfield(GameState *game);
void newTetromino(GameState *game);
bool checkGameOver(GameState *game);
int checkLineState(GameState *game, Uint8 row);
int deleteLines(GameState *game);
bool collision(GameState *game, Tetromino *curr);
void countStackHeight(GameState *game);
void rotateTetromino(Tetromino *curr, const Sint8 sense);
void hardDropTetromino(GameState *game);
void softDropTetromino(GameState *game);
bool checkFallTime(Uint64 totalFrames, float difficulty);
void calculateScore(GameState *game, int linesCleared);
float calculateDifficulty(Uint8 level);
void printPlayfield(GameState* game);
