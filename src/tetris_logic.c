#include "tetris_logic.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void printPlayfield(GameState* game) {
    int row = 0, column = 0;
    printf("La matriz de la grilla actual es:\n");
    for (int i = 0; i < BOARD_HEIGHT + 1; i++) {
        if (i == 3) printf("   ---------------------------------------\n");
        if (i == BOARD_HEIGHT) printf("   ---------------------------------------\n");
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (j == 0 && i < BOARD_HEIGHT) printf("%2d | ", row++);
            if (i < BOARD_HEIGHT) printf("%2c ", game->playfield.matrix[i][j]);
            if (j == BOARD_WIDTH - 1 && i < BOARD_HEIGHT) printf("|\n");
            if (i == BOARD_HEIGHT) {
                if (j != 0) printf("%2d ", column++);
                else printf("     %2d ", column++);
            }
        }
    }
    printf("\n");
}

void initPlayfield(GameState *game) {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (j == 0 || j == BOARD_WIDTH - 1) {
                game->playfield.matrix[i][j] = '#';
            } else if (i == BOARD_HEIGHT - 1) {
                game->playfield.matrix[i][j] = '#';
            } else {
                game->playfield.matrix[i][j] = ' ';
            }
        }
    }
    if (game->test) printPlayfield(game);
}

float calculateDifficulty(Uint8 level) { return (pow((0.8 - ((level - 1) * 0.007)), level - 1)) * 60; }

bool checkFallTime(Uint64 totalFrames, float difficulty) {
    if ((totalFrames % lroundf(difficulty) == 0)) return true;
    return false;
}

void newTetromino(GameState *game) {
    if (game->nDrops == 0) {
        game->currBag = 0;
        for (int i = 7 - 1; i >= 0; i--) {
            int j = rand() % (i + 1);
            int aux = game->bags[game->currBag][i];
            game->bags[game->currBag][i] = game->bags[game->currBag][j];
            game->bags[game->currBag][j] = aux;
        }
        game->curr = tetrominoes[game->bags[0][0]];
        game->next = tetrominoes[game->bags[0][1]];
        game->indexBag = 1;
    } else {
        game->indexBag++;
        if (game->indexBag == 7) {
            game->indexBag = 0;
            game->currBag = (game->currBag == 0) ? 1 : 0;
            for (int i = 7 - 1; i >= 0; i--) {
                int j = rand() % (i + 1);
                int aux = game->bags[game->currBag][i];
                game->bags[game->currBag][i] = game->bags[game->currBag][j];
                game->bags[game->currBag][j] = aux;
            }
            game->curr = tetrominoes[game->next.nShape];
            game->next = tetrominoes[game->bags[game->currBag][game->indexBag]];
        } else {
            game->curr = tetrominoes[game->next.nShape];
            game->next = tetrominoes[game->bags[game->currBag][game->indexBag]];
        }
    }
    game->fallDelay = lroundf(game->difficulty);
}

bool collision(GameState *game, Tetromino *curr) {
    for (int i = 0; i < curr->size; i++) {
        for (int j = 0; j < curr->size; j++) {
            if (curr->matrix[i][j] && game->playfield.matrix[i + curr->y][j + curr->x] != ' ') {
                return true;
            }
        }
    }
    return false;
}

void rotateTetromino(Tetromino *curr, const Sint8 sense) {
    Tetromino copy = *curr;
    for (int i = 0; i < curr->size; i++) {
        for (int j = 0; j < curr->size; j++) {
            curr->matrix[i][j] = copy.matrix[j][i];
        }
    }
    copy = *curr;
    switch (sense) {
    case COUNTER_CLOCKWISE:
        for (int i = 0; i < curr->size / 2; i++) {
            for (int j = 0; j < curr->size; j++) {
                bool t = copy.matrix[i][j];
                curr->matrix[i][j] = copy.matrix[curr->size - i - 1][j];
                curr->matrix[curr->size - i - 1][j] = t;
            }
        }
        break;
    case CLOCKWISE:
        for (int i = 0; i < curr->size; i++) {
            for (int j = 0; j < curr->size / 2; j++) {
                bool t = copy.matrix[i][j];
                curr->matrix[i][j] = copy.matrix[i][curr->size - j - 1];
                curr->matrix[i][curr->size - j - 1] = t;
            }
        }
        break;
    case DOUBLE_CLOCKWISE:
        for (int i = 0; i < curr->size; i++) {
            for (int j = 0; j < curr->size / 2; j++) {
                bool t = copy.matrix[i][j];
                curr->matrix[i][j] = copy.matrix[i][curr->size - j - 1];
                curr->matrix[i][curr->size - j - 1] = t;
            }
        }
        rotateTetromino(curr, CLOCKWISE);
        break;
    default:
        break;
    }
}

void hardDropTetromino(GameState *game) {
    if (game->nDrops < 3) game->nDrops++;
    if (game->curr.y < game->lastStackRow - 4) {
        game->curr.y = game->lastStackRow - 4;
    }
    while (!collision(game, &game->curr))
        game->curr.y++;
    game->curr.y--;
    game->droped = true;
}

void softDropTetromino(GameState *game) {
    game->curr.y++;
    if (collision(game, &game->curr)) {
        game->curr.y--;
        game->droped = true;
        if (game->nDrops < 3) game->nDrops++;
    }
}

void gameUpdate(GameState *game) {
    if (game->rotation) {
        game->rotated = true;
        rotateTetromino(&game->curr, game->rotation);
        if (collision(game, &game->curr)) {
            switch (game->rotation) {
            case CLOCKWISE:
                rotateTetromino(&game->curr, COUNTER_CLOCKWISE);
                break;
            case COUNTER_CLOCKWISE:
                rotateTetromino(&game->curr, CLOCKWISE);
                break;
            case DOUBLE_CLOCKWISE:
                rotateTetromino(&game->curr, DOUBLE_CLOCKWISE);
                break;
            }
            game->rotated = false;
        }
        game->rotation = 0;
    }
    if (game->hardDrop) {
        if (game->holded) game->holded = false;
        hardDropTetromino(game);
        game->hardDrop = false;
    }
    if (game->softDrop) {
        softDropTetromino(game);
        game->softDrop = false;
    }
    if (game->hold) {
        if (game->lock_delay) {
            game->countLocks = 0;
            game->rotated = game->shifted = false;
            game->lock_delay = false;
        }
        if (!game->firstHold) {
            game->holder = tetrominoes[game->curr.nShape];
            newTetromino(game);
            game->firstHold = true;
            game->holded = true;
        } else {
            if (!game->holded) {
                int aux = game->curr.nShape;
                game->curr = game->holder;
                game->holder = tetrominoes[aux];
                game->holded = true;
            }
        }
        game->hold = false;
    }
    if (game->right) {
        game->shifted = true;
        game->curr.x++;
        if (collision(game, &game->curr)) {
            game->curr.x--;
            game->shifted = false;
        }
        game->right = false;
    }
    if (game->left) {
        game->shifted = true;
        game->curr.x--;
        if (collision(game, &game->curr)) {
            game->curr.x++;
            game->shifted = false;
        }
        game->left = false;
    }
    if (game->fall) {
        game->curr.y++;
        if (collision(game, &game->curr)) {
            game->curr.y--;
            if (!game->lock_delay) {
                game->countLocks = 0;
                game->lock_timer = game->totalFrames + 30;
                game->lock_delay = true;
                if (game->test) printf("LOCK DELAY INICIADO\n");
            }
        } else {
            if (game->lock_delay) {
                game->countLocks = 0;
                game->rotated = game->shifted = false;
                game->lock_delay = false;
            }
        }
        game->fall = false;
    }

    if (game->lock_delay) {
        if ((game->shifted || game->rotated) && game->countLocks < 5) {
            game->lock_timer = game->totalFrames + 30;
            game->rotated = game->shifted = false;
            if (game->test) printf("LOCK DELAY RESET\n");
            game->countLocks++;
        }
        if (game->totalFrames > game->lock_timer) {
            game->countLocks = 0;
            game->lock_delay = false;
            game->droped = true;
        }
    }

    if (game->restart) {
        if (game->currBackground < 3)
            game->currBackground++;
        else
            game->currBackground = 0;
        initPlayfield(game);
        game->restart = false;
    }
}

int checkLineState(GameState *game, Uint8 row) {
    int countBlocks = 0;
    for (int column = 1; column < BOARD_WIDTH - 1; column++) {
        if (game->playfield.matrix[row][column] == '#') return -1;
        if (game->playfield.matrix[row][column] != ' ') countBlocks++;
    }
    if (countBlocks == 10)
        return 2;
    else if (countBlocks == 0)
        return 0;
    else
        return 1;
}

int deleteLines(GameState *game) {
    Uint8 deletedLines = 0;
    Uint8 rowInterval = game->lastDropedRow + game->lastDropedSize;
    if (rowInterval > BOARD_HEIGHT - 2) rowInterval = BOARD_HEIGHT - 2;

    for (int row = game->lastDropedRow; row <= rowInterval; row++) {
        if (checkLineState(game, row) == 2) {
            for (int column = 1; column < BOARD_WIDTH - 1; column++) {
                game->playfield.matrix[row][column] = ' ';
            }
            deletedLines++;
        }
    }

    for (int mainRow = rowInterval; mainRow > game->lastStackRow; mainRow--) {
        if (checkLineState(game, mainRow) == 0) {
            int secondRow = mainRow - 1;
            while (checkLineState(game, secondRow) == 0 && secondRow > game->lastStackRow)
                secondRow--;
            for (int column = 1; column < BOARD_WIDTH - 1; column++) {
                game->playfield.matrix[mainRow][column] = game->playfield.matrix[secondRow][column];
                game->playfield.matrix[secondRow][column] = ' ';
            }
        }
    }
    return deletedLines;
}

void countStackHeight(GameState *game) {
    for (int row = 0; row < BOARD_HEIGHT - 1; row++) {
        if (checkLineState(game, row) == 1) {
            game->lastStackRow = row;
            break;
        }
    }
}

bool checkGameOver(GameState *game) {
    bool isGameOver = false;
    int countBlocks = 0;
    for (int i = 0; i < game->curr.size; i++) {
        for (int j = 0; j < game->curr.size; j++) {
            int coordY = i + game->curr.y;
            if (game->curr.matrix[i][j] && coordY <= 2) countBlocks++;
        }
    }
    switch (countBlocks) {
    case 3:
        if (game->clearedLines == 0) {
            isGameOver = true;
            if (game->test) printf("GAME OVER!!!!\n");
        }
        break;
    case 4:
        isGameOver = true;
        if (game->test) printf("GAME OVER!!!!\n");
        break;
    default:
        break;
    }
    return isGameOver;
}

void calculateScore(GameState *game, int linesCleared) {
    if (linesCleared > 0) {
        switch (linesCleared) {
        case 1: {
            game->score += 100 * (game->level + game->combo);
            break;
        }
        case 2: {
            game->score += 300 * (game->level + game->combo);
            break;
        }
        case 3: {
            game->score += 500 * (game->level + game->combo);
            break;
        }
        case 4: {
            game->score += 1000 * (game->level + game->combo);
            break;
        }
        default:
            break;
        }
        game->combo++;
    } else
        game->combo = 0;

    Uint8 nLinesRequired = 10;
    if (game->totalCleared >= nLinesRequired * game->level) {
        if (game->level == 15) {
            return;
        } else {
            game->nextLevel = true;
            game->level++;
            game->difficulty = calculateDifficulty(game->level);
            game->currBackground = (game->currBackground < 3) ? (game->currBackground + 1) : 0;
        }
    }
}

void updatePlayfield(GameState *game) {
    if (game->lock_delay) {
        game->countLocks = 0;
        game->rotated = game->shifted = false;
        game->lock_delay = false;
    }
    game->lastDropedRow = game->curr.y;
    game->lastDropedSize = game->curr.size;

    for (int i = 0; i < game->curr.size; i++) {
        for (int j = 0; j < game->curr.size; j++) {
            if (game->curr.matrix[i][j]) {
                game->playfield.matrix[i + game->curr.y][j + game->curr.x] = game->curr.shape;
            }
        }
    }

    countStackHeight(game);

    if (game->nDrops >= 3) game->clearedLines = deleteLines(game);
    game->totalCleared += game->clearedLines;
    if (game->lastStackRow <= 5) game->gameOver = checkGameOver(game);
    if (!game->gameOver) newTetromino(game);

    if (game->test) {
        printPlayfield(game);
        printf("lastDropedRow: %d, lastDropedSize: %d!!!!!!!!!!\n", game->lastDropedRow, game->lastDropedSize);
    }
}
