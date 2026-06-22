#pragma once
#include "tetris_types.h"

bool initTetris(GameState *game);
void openFont(GameState *game, FontInfo *info);
void loadTetrominoesTextures(GameState *game);
void loadBackgroundsTextures(GameState *game);
void loadGameOverTextures(GameState *game);
void loadTextTexture(GameState *game, Text *text);
void updateTextTexture(GameState *game, Text *text, int number);
Text *initText(const char *str, FontInfo *fontInfo, SDL_Color color, int x, int y, float size);
void destroyText(Text *text);
void quitTetris(GameState *game);
