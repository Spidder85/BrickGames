#ifndef CLI_H
#define CLI_H

#include "../../brick_game/common/brick_game.h"

typedef enum {
  Cl_None,
  Cl_Init,
  Cl_Start,
  Cl_Play,
  Cl_Pause,
  Cl_GameOver
} Cli_GState_t;

void init_cli(void);
void cleanup_cli(void);
void draw_game(const GameInfo_t *g_info);
void handle_input(void);

#endif
