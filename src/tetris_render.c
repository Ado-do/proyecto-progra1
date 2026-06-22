#include "tetris_render.h"
#include "tetris_assets.h"
#include "tetris_logic.h"
#include <stdio.h>

void renderText(GameState *game, Text *text) {
    if (SDL_RenderCopy(game->renderer, text->texture, NULL, &text->rect) < 0) {
        printf("*** Error renderText \"%s\": %s\n", text->string, SDL_GetError());
    }
}

void renderFPS(GameState *game) {
    if (game->totalFrames % 30 == 0) {
        snprintf(game->textFPS->string + 5, 6, "%.2f", game->FPS);
        loadTextTexture(game, game->textFPS);
    }
    if (game->totalFrames > 30) {
        renderText(game, game->textFPS);
    }
}

void renderBackground(GameState *game) {
    if (SDL_RenderCopy(game->renderer, game->backgrounds[game->currBackground], NULL, NULL) < 0) {
        printf("Error renderBackground(background): %s\n", SDL_GetError());
    }
    if (SDL_RenderCopy(game->renderer, game->gameboardInt, NULL, NULL) < 0) {
        printf("Error renderBackground(gameboardInt): %s\n", SDL_GetError());
    }
}

void renderGameOver(GameState *game) {
    if (game->totalFrames % 20 == 0) game->currGameOverTitle++;
    if (game->currGameOverTitle > 4) game->currGameOverTitle = 1;

    SDL_RenderClear(game->renderer);

    if (SDL_RenderCopy(game->renderer, game->gameOverTextures[0], NULL, NULL) < 0) {
        printf("*** Error renderGameOver(gameOverBackground): %s\n", SDL_GetError());
    }
    if (SDL_RenderCopy(game->renderer, game->gameOverTextures[game->currGameOverTitle], NULL, &game->gameOverRect) <
        0) {
        printf("*** Error renderGameOver(gameOverTitles): %s\n", SDL_GetError());
    }
    renderText(game, game->textRecord);
    renderText(game, game->textScore);

    renderFPS(game);
    SDL_RenderPresent(game->renderer);
}

void renderNextHold(GameState *game) {
    bool errorNext = false, errorHold1 = false, errorHold2 = false;
    int currRectNext = 0, currRectHolder = 0, nextX = 665, nextY = 200, holderX = 90, holderY = 200;
    switch (game->next.shape) {
    case 'O':
        nextX += 20;
        break;
    case 'I':
        nextX -= 20;
        nextY -= 5;
        break;
    default:
        break;
    }
    for (int i = 0; i < game->next.size; i++) {
        for (int j = 0; j < game->next.size; j++) {
            if (game->next.matrix[i][j]) {
                game->next.rects[currRectNext].w = game->next.rects[currRectNext].h = TILE_SIZE + 1;
                game->next.rects[currRectNext].x = (j * (TILE_SIZE + 1)) + nextX;
                game->next.rects[currRectNext].y = (i * (TILE_SIZE + 1)) + nextY;
                if (SDL_RenderCopy(game->renderer, game->blockColors[game->next.nShape], NULL,
                                   &game->next.rects[currRectNext]) < 0) {
                    errorNext = true;
                }
                currRectNext++;
            }
        }
    }
    if (game->firstHold) {
        switch (game->holder.shape) {
        case 'O':
            holderX += 20;
            break;
        case 'I':
            holderX -= 20;
            holderY -= 5;
            break;
        default:
            break;
        }
        for (int i = 0; i < game->holder.size; i++) {
            for (int j = 0; j < game->holder.size; j++) {
                if (game->holder.matrix[i][j]) {
                    game->holder.rects[currRectHolder].w = game->holder.rects[currRectHolder].h = TILE_SIZE + 1;
                    game->holder.rects[currRectHolder].x = (j * (TILE_SIZE + 1)) + holderX;
                    game->holder.rects[currRectHolder].y = (i * (TILE_SIZE + 1)) + holderY;
                    if (game->holded) {
                        if (SDL_RenderCopy(game->renderer, game->lockBlock, NULL, &game->holder.rects[currRectHolder]) <
                            0)
                            errorHold1 = true;
                    } else {
                        if (SDL_RenderCopy(game->renderer, game->blockColors[game->holder.nShape], NULL,
                                           &game->holder.rects[currRectHolder]) < 0)
                            errorHold2 = true;
                    }
                    currRectHolder++;
                }
            }
        }
    }
    if (errorNext) printf("Error renderNextHold(Next): %s\n", SDL_GetError());
    if (errorHold1) printf("Error renderNextHold(HoldLock): %s\n", SDL_GetError());
    if (errorHold2) printf("Error renderNextHold(Hold): %s\n", SDL_GetError());
}

void renderCurrTetromino(GameState *game) {
    int currRect = 0;
    for (int i = 0; i < game->curr.size; i++) {
        for (int j = 0; j < game->curr.size; j++) {
            if (game->curr.matrix[i][j]) {
                game->curr.rects[currRect].w = game->curr.rects[currRect].h = TILE_SIZE + TILE_MARGIN;
                game->curr.rects[currRect].x = ((game->curr.x - 1 + j) * (TILE_SIZE + 1)) + BOARD_X_ORIGIN;
                game->curr.rects[currRect].y = ((game->curr.y + i) * (TILE_SIZE + 1)) + BOARD_Y_ORIGIN;
                SDL_RenderCopy(game->renderer, game->blockColors[game->curr.nShape], NULL,
                               &(game->curr.rects[currRect]));
                currRect++;
            }
        }
    }
}

void renderGhostTetromino(GameState *game) {
    bool noFitting = false;
    int currRect = 0;
    Tetromino currGhost = game->curr;
    while (!noFitting) {
        if (collision(game, &currGhost)) {
            currGhost.y--;
            for (int i = 0; i < currGhost.size; i++) {
                for (int j = 0; j < currGhost.size; j++) {
                    if (currGhost.matrix[i][j]) {
                        currGhost.rects[currRect].w = currGhost.rects[currRect].h = TILE_SIZE;
                        currGhost.rects[currRect].x = ((currGhost.x - 1 + j) * (TILE_SIZE + 1)) + BOARD_X_ORIGIN;
                        currGhost.rects[currRect].y = ((currGhost.y + i) * (TILE_SIZE + 1)) + BOARD_Y_ORIGIN;
                        SDL_RenderCopy(game->renderer, game->ghostBlock, NULL, &currGhost.rects[currRect]);
                        currRect++;
                    }
                }
            }
            noFitting = true;
        } else
            currGhost.y++;
    }
}

void renderPlayfield(GameState *game) {
    for (int row = BOARD_HEIGHT - 2; row >= game->lastStackRow; row--) {
        for (int column = 1; column < BOARD_WIDTH - 1; column++) {
            if (game->playfield.matrix[row][column] != ' ') {
                SDL_Rect tmpRect;
                int nShape = 0;
                tmpRect.w = tmpRect.h = TILE_SIZE + TILE_MARGIN;
                tmpRect.x = ((column - 1) * (TILE_SIZE + 1)) + BOARD_X_ORIGIN;
                tmpRect.y = (row * (TILE_SIZE + 1)) + BOARD_Y_ORIGIN;
                switch (game->playfield.matrix[row][column]) {
                case 'L':
                    nShape = 0;
                    break;
                case 'Z':
                    nShape = 1;
                    break;
                case 'I':
                    nShape = 2;
                    break;
                case 'J':
                    nShape = 3;
                    break;
                case 'O':
                    nShape = 4;
                    break;
                case 'S':
                    nShape = 5;
                    break;
                case 'T':
                    nShape = 6;
                    break;
                default:
                    break;
                }
                if (SDL_RenderCopy(game->renderer, game->blockColors[nShape], NULL, &tmpRect) < 0) {
                    printf("*** Error renderPlayfield: %s\n", SDL_GetError());
                }
            }
        }
    }
}
