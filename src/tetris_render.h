#pragma once
#include "tetris_types.h"

void renderText(GameState *game, Text *text);
void renderFPS(GameState *game);
void renderBackground(GameState *game);
void renderNextHold(GameState *game);
void renderCurrTetromino(GameState *game);
void renderGhostTetromino(GameState *game);
void renderPlayfield(GameState *game);
void renderGameOver(GameState *game);
