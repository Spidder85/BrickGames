#include "tetris.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>  // for srand(time(NULL))

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif

#include "field.h"
#include "figures.h"
#include "score.h"

static TetrisGame game = {0};
static GameInfo_t g_info = {0};
static unsigned long last_drop_time = 0;

// internal functions
static void resetGame(void);
static void spawnTetromino(void);
static void performShiftDown(void);
static void mergeAndProcess(void);
static void handleUserAction(UserAction_t action);

static unsigned long getCurrentTime(void) {
#ifdef _WIN32
  return (unsigned long)GetTickCount64();
#else
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (unsigned long)(tv.tv_sec * 1000UL + tv.tv_usec / 1000UL);
#endif
}

static void freeInfoBuffer(void) {
  if (g_info.field) {
    for (int i = 0; i < FIELD_HEIGHT; i++) {
      free(g_info.field[i]);
      g_info.field[i] = NULL;
    }
    free(g_info.field);
    g_info.field = NULL;
  }
  if (g_info.next) {
    for (int i = 0; i < 4; i++) {
      free(g_info.next[i]);
      g_info.next[i] = NULL;
    }
    free(g_info.next);
    g_info.next = NULL;
  }
}

static void allocInfoBuffer(void) {
  freeInfoBuffer();

  g_info.field = (int**)malloc(sizeof(int*) * FIELD_HEIGHT);
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    g_info.field[i] = (int*)malloc(sizeof(int) * FIELD_WIDTH);
    memset(g_info.field[i], 0, sizeof(int) * FIELD_WIDTH);
  }

  g_info.next = (int**)malloc(sizeof(int*) * 4);
  for (int i = 0; i < 4; i++) {
    g_info.next[i] = (int*)malloc(sizeof(int) * 4);
    memset(g_info.next[i], 0, sizeof(int) * 4);
  }
}

static void initGame(void) {
  freeInfoBuffer();

  memset(&game, 0, sizeof(game));
  game.state = STATE_START;
  game.high_score = getHighScore();

  allocInfoBuffer();

  static bool rand_initialized = false;
  if (!rand_initialized) {
    srand((unsigned int)time(NULL));
    rand_initialized = true;
  }
}

static void resetGame(void) {
  memset(game.field, 0, sizeof(game.field));
  game.score = 0;
  game.level = 1;
  game.speed = 1000;
  game.pause = false;
  game.state = STATE_SPAWN;

  game.next = createTetromino(rand() % TETROMINO_COUNT);
  spawnTetromino();

  last_drop_time = getCurrentTime();
}

static void spawnTetromino(void) {
  game.current = game.next;
  game.current.x = FIELD_WIDTH / 2 - 2;
  game.current.y = -2;
  game.next = createTetromino(rand() % TETROMINO_COUNT);

  game.state = STATE_MOVE;
  game.last_drop_time = getCurrentTime();
}

static void performShiftDown(void) {
  Tetromino_t temp = game.current;
  temp.y++;
  if (canPlace(game.field, &temp, temp.x, temp.y)) {
    game.current.y++;
    game.state = STATE_MOVE;
  } else {
    game.state = STATE_MERGE;
  }
}

static void mergeAndProcess(void) {
  mergeTetromino(game.field, &game.current);

  bool gameOver = false;
  for (int i = 0; i < 4 && !gameOver; i++) {
    for (int j = 0; j < 4 && !gameOver; j++) {
      if (game.current.shape[i][j]) {
        int fieldY = game.current.y + i;
        if (fieldY < 0) gameOver = true;
      }
    }
  }

  if (!gameOver) {
    int lines = clearLines(game.field);
    if (lines > 0) {
      game.score += calculateScore(lines);
      game.level = calculateLevel(game.score);
      game.speed = 1000 - (game.level - 1) * 100;
      if (game.speed < 100) game.speed = 100;
    }
  }

  for (int x = 0; x < FIELD_WIDTH && !gameOver; x++) {
    if (game.field[0][x] != 0) {
      gameOver = true;
    }
  }

  if (gameOver) {
    game.state = STATE_GAMEOVER;
    game.pause = true;
    setHighScore(game.score);
  } else {
    game.state = STATE_SPAWN;
  }
}

static void handleUserAction(UserAction_t action) {
  switch (action) {
    case Start:
      if (game.state == STATE_START || game.state == STATE_GAMEOVER) {
        resetGame();
      }
      break;

    case Pause:
      if (game.state != STATE_PAUSE) {
        game.pause = true;
        game.state = STATE_PAUSE;
      } else {
        game.pause = false;
        game.state = STATE_MOVE;
        game.last_drop_time = getCurrentTime();
      }
      break;

    case Terminate:
      game.state = STATE_TERMINATE;
      break;

    case Left:
      if (game.state == STATE_MOVE &&
          canPlace(game.field, &game.current, game.current.x - 1,
                   game.current.y)) {
        game.current.x--;
      }
      break;

    case Right:
      if (game.state == STATE_MOVE &&
          canPlace(game.field, &game.current, game.current.x + 1,
                   game.current.y)) {
        game.current.x++;
      }
      break;

    case Down:
      if (game.state == STATE_MOVE) {
        while (canPlace(game.field, &game.current, game.current.x,
                        game.current.y + 1)) {
          game.current.y++;
        }
        game.state = STATE_MERGE;
      }
      break;

    case Action:
      if (game.state == STATE_MOVE) {
        Tetromino_t temp = game.current;
        rotateTetromino(&temp);
        if (canPlace(game.field, &temp, temp.x, temp.y)) {
          game.current = temp;
        }
      }
      break;

    case Up:
    default:
      break;
  }
}

static void processStateMachine(void) {
  unsigned long current_time = getCurrentTime();

  switch (game.state) {
    case STATE_START:
      initGame();
      break;
    case STATE_SPAWN:
      spawnTetromino();
      break;
    case STATE_MOVE:
      if (!game.pause &&
          current_time - game.last_drop_time >= (unsigned long)game.speed) {
        game.state = STATE_SHIFT;
        game.last_drop_time = current_time;
      }
      break;
    case STATE_SHIFT:
      performShiftDown();
      break;
    case STATE_MERGE:
      mergeAndProcess();
      break;
    case STATE_PAUSE:
    case STATE_GAMEOVER:
      break;
    case STATE_TERMINATE:
      freeInfoBuffer();
      setHighScore(game.high_score);
      break;
  }
}

void userInput(UserAction_t action, bool hold) {
  (void)hold;
  handleUserAction(action);
}

GameInfo_t updateCurrentState(void) {
  processStateMachine();

  if (game.state != STATE_TERMINATE) {
    for (int i = 0; i < FIELD_HEIGHT; i++) {
      memcpy(g_info.field[i], game.field[i], sizeof(int) * FIELD_WIDTH);
    }

    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (game.current.shape[i][j]) {
          int field_x = game.current.x + j;
          int field_y = game.current.y + i;
          if (field_y >= 0) {
            g_info.field[field_y][field_x] = game.current.color;
          }
        }
      }
    }

    for (int i = 0; i < 4; i++) {
      memcpy(g_info.next[i], game.next.shape[i], sizeof(int) * 4);
    }

    g_info.score = game.score;
    g_info.high_score = game.high_score;
    g_info.level = game.level;
    g_info.speed = game.speed;
    g_info.pause = game.pause ? 1 : 0;
  }
  return g_info;
}
