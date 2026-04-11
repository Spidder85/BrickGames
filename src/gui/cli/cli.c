#define _POSIX_C_SOURCE 199309L  // Для nanosleep

#include "cli.h"

#include <ncurses.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define GAME_WIDTH 10
#define GAME_HEIGHT 20
#define INFO_WIDTH 18

#define FPS 60

static WINDOW *game_win;
static WINDOW *info_win;
static bool game_running = true;
static Cli_GState_t g_State = Cl_None;
static int curFPS = 0;

static unsigned long getCurrentTime(void) {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (unsigned long)(tv.tv_sec * 1000UL + tv.tv_usec / 1000UL);
}

static void sleep_ms(unsigned long ms) {
  struct timespec ts;
  ts.tv_sec = ms / 1000;
  ts.tv_nsec = (ms % 1000) * 1000000;
  nanosleep(&ts, NULL);
}

void draw_controls() {
  WINDOW *control_win = newwin(10, 25, 0, GAME_WIDTH * 2 + INFO_WIDTH + 4);
  werase(control_win);
  box(control_win, 0, 0);
  mvwprintw(control_win, 0, 4, " Controls ");
  mvwprintw(control_win, 2, 3, "Left/Right - Move");
  mvwprintw(control_win, 3, 3, "Down - Action/Boost");
  mvwprintw(control_win, 4, 3, "Space - Action");
  mvwprintw(control_win, 5, 3, "P - Pause");
  mvwprintw(control_win, 6, 3, "S - Start/Restart");
  mvwprintw(control_win, 7, 3, "Q - Quit");
  wrefresh(control_win);

  delwin(control_win);
}

void init_cli(void) {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
  timeout(0);

  if (has_colors()) {
    start_color();
    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    init_color(101, 1000, 600, 796);
    init_pair(3, 101, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_color(COLOR_GREEN, 0, 506, 12);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_color(COLOR_MAGENTA, 506, 0, 498);
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
    init_color(102, 1000, 500, 0);
    init_pair(7, 102, COLOR_BLACK);
    init_pair(8, COLOR_YELLOW, COLOR_BLACK);
    init_pair(9, COLOR_WHITE, COLOR_BLACK);
  }

  game_win = newwin(GAME_HEIGHT + 2, GAME_WIDTH * 2 + 2, 0, 0);
  info_win = newwin(GAME_HEIGHT + 2, INFO_WIDTH + 2, 0, GAME_WIDTH * 2 + 2);

  box(game_win, 0, 0);
  box(info_win, 0, 0);

  refresh();
}

void cleanup_cli(void) {
  delwin(game_win);
  delwin(info_win);
  endwin();
}

void draw_pause_field() {
  WINDOW *pause_win =
      subwin(game_win, 6, GAME_WIDTH * 2 - 2, GAME_HEIGHT / 2 - 3, 2);
  box(pause_win, 0, 0);
  mvwprintw(pause_win, 0, 2, " GAME PAUSED ");
  mvwprintw(pause_win, 1, 2, "'P' - play");
  mvwprintw(pause_win, 2, 2, "'Q' - quit");
  mvwprintw(pause_win, 4, 2, "'S' - restart");
  wrefresh(pause_win);
  delwin(pause_win);
}

void draw_gameover_field() {
  WINDOW *g_over_win =
      subwin(game_win, 4, GAME_WIDTH * 2 - 4, GAME_HEIGHT / 2 - 3, 3);
  box(g_over_win, 0, 0);
  mvwprintw(g_over_win, 0, 4, "GAME OVER");
  mvwprintw(g_over_win, 1, 2, "'Q' - quit");
  mvwprintw(g_over_win, 2, 2, "'S' - restart");
  wrefresh(g_over_win);
  delwin(g_over_win);
}

void draw_cell(WINDOW *win, int x, int y, int cell) {
  int color_pair = (cell >= 1 && cell <= 8) ? cell : 9;

  wattron(win, COLOR_PAIR(color_pair));
  mvwprintw(win, y, x, "[]");
  wattroff(win, COLOR_PAIR(color_pair));
}

void draw_game_field(const GameInfo_t *g_info) {
  werase(game_win);
  box(game_win, 0, 0);

  if (g_info->pause) {
    if (g_State == Cl_Pause)
      draw_pause_field();
    else
      draw_gameover_field();
  }
  if (g_State == Cl_Start)
    mvwprintw(game_win, FIELD_HEIGHT / 2,
              (FIELD_WIDTH - 5) < 0 ? 0 : (FIELD_WIDTH - 5), "Press Start");
  for (int y = 0; !g_info->pause && y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      if (g_info->field && g_info->field[y] && g_info->field[y][x]) {
        draw_cell(game_win, x * 2 + 1, y + 1, g_info->field[y][x]);
      }
    }
  }
}

void draw_info(const GameInfo_t *g_info) {
  werase(info_win);
  box(info_win, 0, 0);

  mvwprintw(info_win, 1, 2, "== BRICK GAME ==");
  mvwprintw(info_win, 2, 4, "GAME INFO");

  mvwprintw(info_win, 4, 3, "SCORE");
  mvwprintw(info_win, 5, 10, "%07d", g_info->score);
  mvwprintw(info_win, 6, 3, "HI-SCORE");
  mvwprintw(info_win, 7, 10, "%07d", g_info->high_score);
  mvwprintw(info_win, 8, 3, "LEVEL");
  mvwprintw(info_win, 9, 10, "%7d", g_info->level);

  mvwprintw(info_win, 10, 3, "PREVIEW");

  if (g_info->next) {
    for (int y = 0; y < 4; y++) {
      for (int x = 0; x < 4; x++) {
        if (g_info->next[y] && g_info->next[y][x]) {
          draw_cell(info_win, 3 + x * 2, y + 11, g_info->next[y][x]);
        }
      }
    }
  }

  mvwprintw(info_win, 20, 2, "FPS: %d", curFPS);
}

void draw_game(const GameInfo_t *g_info) {
  draw_game_field(g_info);
  draw_info(g_info);

  wnoutrefresh(game_win);
  wnoutrefresh(info_win);
  doupdate();
}

void handle_input(void) {
  int ch = getch();

  if (ch != ERR) {
    switch (ch) {
      case 'q':
      case 'Q':
        userInput(Terminate, false);
        game_running = false;
        break;
      case ' ':
        userInput(Action, false);
        break;
      case 'p':
      case 'P':
        userInput(Pause, false);
        if (g_State == Cl_Play)
          g_State = Cl_Pause;
        else if (g_State == Cl_Pause)
          g_State = Cl_Play;
        break;
      case KEY_LEFT:
        userInput(Left, false);
        break;
      case KEY_RIGHT:
        userInput(Right, false);
        break;
      case KEY_DOWN:
        userInput(Down, false);
        break;
      case KEY_UP:
        userInput(Up, false);
        break;
      case 's':
      case 'S':
        userInput(Start, false);
        g_State = Cl_Play;
        break;
    }
  }
}

int main(void) {
  init_cli();
  g_State = Cl_Start;

  const unsigned long frame_delay = 1000 / FPS;
  unsigned long last_draw_time = getCurrentTime();
  unsigned long sec_tick = last_draw_time;
  int frames_this_second = 0;

  draw_controls();

  while (game_running) {
    handle_input();

    GameInfo_t g_info = updateCurrentState();

    if (g_info.field != NULL) {
      unsigned long current_time = getCurrentTime();
      if (current_time - last_draw_time >= frame_delay) {
        draw_game(&g_info);
        last_draw_time = current_time;

        if (current_time - sec_tick >= 1000) {
          curFPS = frames_this_second;
          frames_this_second = 0;
          sec_tick = current_time;
        }
        frames_this_second++;
      }
    }

    unsigned long elapsed = getCurrentTime() - last_draw_time;
    if (elapsed < frame_delay) {
      sleep_ms(frame_delay - elapsed);
    }
  }

  cleanup_cli();

  return 0;
}
