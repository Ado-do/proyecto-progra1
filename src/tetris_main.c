#include "tetris_assets.h"
#include "tetris_logic.h"
#include "tetris_render.h"
#include "tetris_types.h"
#include <stdio.h>
#include <time.h>

void gameInput(GameState *game) {
    while (SDL_PollEvent(&game->events)) {
        if (game->events.type == SDL_QUIT) {
            game->running = false;
            break;
        }
        if (game->events.type == SDL_KEYDOWN) {
            switch (game->events.key.keysym.sym) {
            case SDLK_UP:
                if (!game->events.key.repeat) game->rotation = COUNTER_CLOCKWISE;
                break;
            case SDLK_DOWN:
                game->softDrop = true;
                break;
            case SDLK_RIGHT:
                game->right = true;
                break;
            case SDLK_LEFT:
                game->left = true;
                break;
            case SDLK_z:
                if (!game->events.key.repeat) game->rotation = COUNTER_CLOCKWISE;
                break;
            case SDLK_x:
                if (!game->events.key.repeat) game->rotation = CLOCKWISE;
                break;
            case SDLK_a:
                if (!game->events.key.repeat) game->rotation = DOUBLE_CLOCKWISE;
                break;
            case SDLK_c:
                game->hold = true;
                break;
            case SDLK_SPACE:
                if (!game->events.key.repeat) game->hardDrop = true;
                break;
            case SDLK_r:
                if (!game->events.key.repeat) game->restart = true;
                break;
            case SDLK_ESCAPE:
                game->gameOver = true;
                break;
            default:
                break;
            }
        }
    }
}

void tetrisGameplay(GameState *game) {
    gameInput(game);

    if (game->fallDelay > 0) game->fallDelay--;
    if (checkFallTime(game->totalFrames, game->difficulty)) game->fall = true;

    gameUpdate(game);

    if (game->droped) {
        updatePlayfield(game);
        calculateScore(game, game->clearedLines);
        if (game->test) {
            printf("Level %d (caida cada %.2f (%ld) frames)\n", game->level, game->difficulty,
                   lroundf(game->difficulty));
            printf("Score: %d, Combo: %d\n", game->score, game->combo);
        }
        game->droped = false;
    }

    if (game->gameOver) {
        game->textScore->rect.x = SCREEN_WIDTH / 2 - game->textScore->rect.w / 2;
        game->textScore->rect.y = SCREEN_HEIGHT / 2 + 100;
    }

    if (game->clearedLines > 0) {
        updateTextTexture(game, game->textLines, game->totalCleared);
        updateTextTexture(game, game->textScore, game->score);
        game->clearedLines = 0;
    }
    if (game->nextLevel) {
        updateTextTexture(game, game->textLevel, game->level);
        game->nextLevel = false;
    }

    SDL_RenderClear(game->renderer);

    renderBackground(game);
    renderNextHold(game);
    renderFPS(game);

    renderText(game, game->textScore);
    renderText(game, game->textLines);
    renderText(game, game->textLevel);
    renderText(game, game->textIntruc);

    renderPlayfield(game);
    renderGhostTetromino(game);
    renderCurrTetromino(game);

    SDL_RenderCopy(game->renderer, game->gameboardExt, NULL, NULL);
    SDL_RenderPresent(game->renderer);
}

void tetrisGameOverState(GameState *game) {
    while (SDL_PollEvent(&game->events)) {
        if (game->events.type == SDL_QUIT) {
            game->running = false;
            break;
        }
        if (game->events.type == SDL_KEYDOWN) {
            if (game->events.key.keysym.sym == SDLK_ESCAPE) {
                game->running = false;
                break;
            }
        }
    }
    renderGameOver(game);
}

void framesControl(GameState *game) {
    game->totalFrames++;
    game->frame_time = SDL_GetTicks64() - game->capTimer;
    if (game->frame_time < 1000 / 60) SDL_Delay(1000 / 60 - game->frame_time);
    game->current_time = SDL_GetTicks64() - game->start_time;
    if (game->current_time > 0) {
        game->FPS = game->totalFrames / (game->current_time / 1000.f);
    }
}

bool setupGame(GameState *game) {
    game->test = true;
    game->currBackground = 1;
    game->currGameOverTitle = 1;
    game->phase = STATE_PLAYING;

    for (int i = 0; i < 7; i++) {
        game->bags[0][i] = i;
        game->bags[1][i] = i;
    }

    if (!initTetris(game)) {
        printf("Error inicializando SDL: %s\n", SDL_GetError());
        SDL_Delay(3000);
        return false;
    }

    game->upheavalFont.path = "assets/fonts/upheaval.ttf";
    game->upheavalFont.size = 20;
    openFont(game, &game->upheavalFont);

    game->textFPS = initText("FPS: 60", &game->upheavalFont, (SDL_Color){255, 255, 255, 200}, 10, 1, 1);
    game->textIntruc =
        initText("Press R to restart game", &game->upheavalFont, (SDL_Color){255, 255, 255, 200}, 610, 1, 1);
    game->textLevel = initText("Level: 0", &game->upheavalFont, (SDL_Color){255, 255, 255, 255}, 50, 700, 1.3);
    game->textScore = initText("Score: 0", &game->upheavalFont, (SDL_Color){255, 255, 255, 255}, 50, 730, 1.3);
    game->textLines = initText("Lines: 0", &game->upheavalFont, (SDL_Color){255, 255, 255, 255}, 50, 760, 1.3);
    game->textRecord = initText("New Record!", &game->upheavalFont, (SDL_Color){255, 255, 255, 255}, 320, 530, 2);

    loadBackgroundsTextures(game);
    loadGameOverTextures(game);
    loadTetrominoesTextures(game);

    game->gameboardExt = IMG_LoadTexture(game->renderer, "assets/gameboards/gameboardExt.png");
    game->gameboardInt = IMG_LoadTexture(game->renderer, "assets/gameboards/gameboardInt.png");
    if (game->gameboardExt == NULL || game->gameboardInt == NULL) {
        printf("Error cargando texturas del tablero: %s\n", SDL_GetError());
        exit(1);
    }

    loadTextTexture(game, game->textIntruc);
    loadTextTexture(game, game->textScore);
    loadTextTexture(game, game->textLines);
    loadTextTexture(game, game->textRecord);
    updateTextTexture(game, game->textLevel, game->level);

    initPlayfield(game);

    game->level = 1;
    game->difficulty = calculateDifficulty(game->level);

    newTetromino(game);

    game->running = true;
    game->start_time = SDL_GetTicks64();

    return true;
}

void cleanupGame(GameState *game) {
    destroyText(game->textRecord);
    destroyText(game->textLines);
    destroyText(game->textScore);
    destroyText(game->textLevel);
    destroyText(game->textIntruc);
    destroyText(game->textFPS);
    if (game->upheavalFont.font) TTF_CloseFont(game->upheavalFont.font);

    quitTetris(game);
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    srand(time(NULL));

    GameState game = {0};

    if (!setupGame(&game)) {
        return -1;
    }

    while (game.running) {
        game.capTimer = SDL_GetTicks64();

        if (!game.gameOver) {
            tetrisGameplay(&game);
        } else {
            tetrisGameOverState(&game);
        }

        framesControl(&game);
    }

    cleanupGame(&game);
    return 0;
}
