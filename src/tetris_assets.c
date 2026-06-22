#include "tetris_assets.h"
#include <SDL2/SDL_image.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool initTetris(GameState *game) {
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        printf("*** Error initializing SDL2: %s\n", SDL_GetError());
        return false;
    }
    if (SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "best") == SDL_FALSE) {
        printf("*** Error assigning scaling hint: %s\n", SDL_GetError());
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("*** Error initializing SDL_Image: %s\n", IMG_GetError());
        return false;
    }
    if (TTF_Init() == -1) {
        printf("*** Error initializing SDL_TTF: %s\n", TTF_GetError());
        return false;
    }
    game->window = SDL_CreateWindow("Intento de tetris", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                                    SCREEN_HEIGHT, 0);
    if (game->window == NULL) {
        printf("*** Error creating window: %s\n", SDL_GetError());
        return false;
    }
    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (game->renderer == NULL) {
        printf("*** Error creating renderer: %s\n", SDL_GetError());
        return false;
    }
    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
    return true;
}

void openFont(GameState *game, FontInfo *info) {
    (void)game;
    info->font = TTF_OpenFont(info->path, info->size);
    if (info->font == NULL) {
        printf("*** Error openFont: %s\n", TTF_GetError());
        exit(1);
    }
}

void loadTetrominoesTextures(GameState *game) {
    bool error = false;
    for (int nShape = 0; nShape < 9; nShape++) {
        switch (nShape) {
        case 7:
            game->ghostBlock = IMG_LoadTexture(game->renderer, blockPaths[nShape]);
            if (game->ghostBlock == NULL) error = true;
            break;
        case 8:
            game->lockBlock = IMG_LoadTexture(game->renderer, blockPaths[nShape]);
            if (game->lockBlock == NULL) error = true;
            break;
        default:
            game->blockColors[nShape] = IMG_LoadTexture(game->renderer, blockPaths[nShape]);
            if (game->blockColors[nShape] == NULL) error = true;
            break;
        }
    }
    if (error) {
        printf("Error loadTetrominoesTextures: %s\n", SDL_GetError());
        exit(1);
    }
}

void loadBackgroundsTextures(GameState *game) {
    bool error = false;
    for (int i = 0; i < 4; i++) {
        game->backgrounds[i] = IMG_LoadTexture(game->renderer, backgroundsPath[i]);
        if (game->backgrounds[i] == NULL) error = true;
    }
    if (error) {
        printf("Error loadBackgroundsTextures: %s\n", SDL_GetError());
        exit(1);
    }
}

void loadGameOverTextures(GameState *game) {
    bool error = false;
    for (int i = 0; i < 5; i++) {
        game->gameOverTextures[i] = IMG_LoadTexture(game->renderer, gameOverPath[i]);
        if (game->gameOverTextures[i] == NULL) error = true;
    }
    if (error) {
        printf("Error loadGameOverTextures(LoadTextures): %s\n", SDL_GetError());
        exit(1);
    } else {
        if (SDL_QueryTexture(game->gameOverTextures[1], NULL, NULL, &game->gameOverRect.w, &game->gameOverRect.h) < 0) {
            printf("Error loadGameOverTextures(QueryTexture): %s\n", SDL_GetError());
        } else {
            game->gameOverRect.x = SCREEN_WIDTH / 2 - game->gameOverRect.w / 2;
            game->gameOverRect.y = 300;
        }
    }
}

void loadTextTexture(GameState *game, Text *text) {
    if (text->texture != NULL) SDL_DestroyTexture(text->texture);

    SDL_Surface *textSurface = TTF_RenderText_Solid(text->font, text->string, text->color);
    if (textSurface == NULL) {
        printf("*** Error loadTextTexture (Surface): %s\n", TTF_GetError());
    } else {
        text->rect.w = textSurface->w * text->size;
        text->rect.h = textSurface->h * text->size;
    }
    text->texture = SDL_CreateTextureFromSurface(game->renderer, textSurface);
    if (text->texture == NULL) {
        printf("*** Error loadTextTexture (Texture): %s\n", SDL_GetError());
        exit(1);
    }
    SDL_FreeSurface(textSurface);
}

void updateTextTexture(GameState *game, Text *text, int number) {
    size_t i;
    for (i = 0; i < strlen(text->string); i++) {
        if (isdigit(text->string[i]) != 0) break;
    }
    snprintf(text->string + i, 10, "%d", number);
    loadTextTexture(game, text);
}

Text *initText(const char *str, FontInfo *fontInfo, SDL_Color color, int x, int y, float size) {
    Text *text = (Text *)malloc(sizeof(Text) + sizeof(char) * 100);
    *text = (Text){
        .string = "", .font = fontInfo->font, .color = color, .texture = NULL, .rect = {x, y, 0, 0}, .size = size};
    strcpy(text->string, str);
    if (text->font == NULL) printf("*** Error initText \"%s\": %s\n", text->string, TTF_GetError());
    return text;
}

void destroyText(Text *text) {
    if (text && text->texture) SDL_DestroyTexture(text->texture);
    if (text) free(text);
}

void quitTetris(GameState *game) {
    bool error = false;
    if (*SDL_GetError() != '\0') {
        printf("*** LAST SDL ERROR: %s\n", SDL_GetError());
        error = true;
    }
    if (*TTF_GetError() != '\0') {
        printf("*** LAST SDL_TTF ERROR: %s\n", TTF_GetError());
        error = true;
    }
    if (*IMG_GetError() != '\0') {
        printf("*** LAST SDL_IMG ERROR: %s\n", IMG_GetError());
        error = true;
    }
    if (error) SDL_Delay(3000);

    TTF_Quit();
    IMG_Quit();
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    SDL_Quit();
}
