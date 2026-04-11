PROJECT_NAME := brickgame
ROOT_DIR := $(abspath ..)
PREFIX ?= $(CURDIR)/build/install
BUILD_DIR := build
DIST_DIR := dist
DOC_DIR := docs
CLI_SNAKE_BIN := $(BUILD_DIR)/$(PROJECT_NAME)_cli_snake
CLI_TETRIS_BIN := $(BUILD_DIR)/$(PROJECT_NAME)_cli_tetris
TEST_BIN := $(BUILD_DIR)/snake_tests
DESKTOP_BUILD_DIR := $(BUILD_DIR)/desktop
QT_ROOT ?= C:/Qt
QT_VERSION ?= 6.10.1
QT_KIT ?= msvc2022_64
QT_PREFIX ?= $(QT_ROOT)/$(QT_VERSION)/$(QT_KIT)
DESKTOP_CMAKE_ARGS ?= -DCMAKE_PREFIX_PATH="$(QT_PREFIX)"
DESKTOP_CONFIG ?= Release

CC := gcc
CXX := g++
AR := ar
CFLAGS := -Wall -Wextra -Werror -std=c11
CXXFLAGS := -Wall -Wextra -Werror -std=c++20
CPPFLAGS := -I.
ARFLAGS := rcs

SNAKE_SRC := brick_game/snake/snake_api.cc brick_game/snake/snake_game.cc
TETRIS_SRC := brick_game/tetris/field.c brick_game/tetris/figures.c \
              brick_game/tetris/score.c brick_game/tetris/storage.c \
              brick_game/tetris/tetris.c
CLI_SRC := gui/cli/cli.c
TEST_SRC := tests/snake_game_test.cc

SNAKE_OBJ := $(SNAKE_SRC:%.cc=$(BUILD_DIR)/%.o)
TETRIS_OBJ := $(TETRIS_SRC:%.c=$(BUILD_DIR)/%.o)
CLI_OBJ := $(CLI_SRC:%.c=$(BUILD_DIR)/%.o)
TEST_OBJ := $(TEST_SRC:%.cc=$(BUILD_DIR)/%.o)

SNAKE_LIB := $(BUILD_DIR)/libs21_snake.a
TETRIS_LIB := $(BUILD_DIR)/libs21_tetris.a

NCURSES_LIBS := -lncurses
GTEST_LIBS := -lgtest -lgtest_main -pthread
TAR := tar

.PHONY: all install uninstall clean dvi dist test cli desktop cli_snake cli_tetris desktop_snake desktop_tetris

all: cli

cli: cli_snake cli_tetris

cli_snake: $(CLI_SNAKE_BIN)

cli_tetris: $(CLI_TETRIS_BIN)

$(SNAKE_LIB): $(SNAKE_OBJ)
	@mkdir -p $(dir $@)
	$(AR) $(ARFLAGS) $@ $^

$(TETRIS_LIB): $(TETRIS_OBJ)
	@mkdir -p $(dir $@)
	$(AR) $(ARFLAGS) $@ $^

$(CLI_SNAKE_BIN): $(SNAKE_LIB) $(CLI_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -o $@ $(CLI_OBJ) $(SNAKE_LIB) $(NCURSES_LIBS)

$(CLI_TETRIS_BIN): $(TETRIS_LIB) $(CLI_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -o $@ $(CLI_OBJ) $(TETRIS_LIB) $(NCURSES_LIBS)

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(SNAKE_LIB) $(TEST_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -o $@ $(TEST_OBJ) $(SNAKE_LIB) $(GTEST_LIBS)

desktop: desktop_snake desktop_tetris

desktop_snake:
	@mkdir -p $(DESKTOP_BUILD_DIR)
	cmake -S gui/desktop -B $(DESKTOP_BUILD_DIR) $(DESKTOP_CMAKE_ARGS)
	cmake --build $(DESKTOP_BUILD_DIR) --target snake_desktop --config $(DESKTOP_CONFIG)

desktop_tetris:
	@mkdir -p $(DESKTOP_BUILD_DIR)
	cmake -S gui/desktop -B $(DESKTOP_BUILD_DIR) $(DESKTOP_CMAKE_ARGS)
	cmake --build $(DESKTOP_BUILD_DIR) --target tetris_desktop --config $(DESKTOP_CONFIG)

install: all
	@mkdir -p $(PREFIX)/bin
	cp $(CLI_SNAKE_BIN) $(PREFIX)/bin/
	cp $(CLI_TETRIS_BIN) $(PREFIX)/bin/
	@if [ -f "$(DESKTOP_BUILD_DIR)/snake_desktop" ]; then cp "$(DESKTOP_BUILD_DIR)/snake_desktop" "$(PREFIX)/bin/"; fi
	@if [ -f "$(DESKTOP_BUILD_DIR)/tetris_desktop" ]; then cp "$(DESKTOP_BUILD_DIR)/tetris_desktop" "$(PREFIX)/bin/"; fi
	@mkdir -p $(PREFIX)/docs
	cp $(DOC_DIR)/snake_fsm.md $(PREFIX)/docs/

uninstall:
	rm -rf $(PREFIX)

dvi:
	@mkdir -p $(BUILD_DIR)/docs
	cp $(DOC_DIR)/snake_fsm.md $(BUILD_DIR)/docs/
	cp ../README_RUS.md $(BUILD_DIR)/docs/
	@echo "Documentation prepared in $(BUILD_DIR)/docs"

dist: clean
	@mkdir -p $(DIST_DIR)
	$(TAR) -czf $(DIST_DIR)/$(PROJECT_NAME).tar.gz \
		--exclude=$(DIST_DIR) \
		--exclude=$(BUILD_DIR) \
		-C $(dir $(ROOT_DIR)) $$(basename $(ROOT_DIR))

clean:
	rm -rf $(BUILD_DIR) $(DIST_DIR)

$(BUILD_DIR)/%.o: %.cc
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@
