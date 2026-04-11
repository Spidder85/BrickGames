#include <cstdlib>

#include <gtest/gtest.h>

#include "../brick_game/snake/snake_game.h"

namespace {

class SnakeGameTest : public ::testing::Test {
 protected:
  void SetUp() override {
#ifdef _WIN32
    _putenv_s("BRICKGAME_SNAKE_SCORE_FILE", "snake_test_score.dat");
#else
    setenv("BRICKGAME_SNAKE_SCORE_FILE", "snake_test_score.dat", 1);
#endif
    std::remove("snake_test_score.dat");
  }

  void TearDown() override { std::remove("snake_test_score.dat"); }
};

TEST_F(SnakeGameTest, StartsOnlyAfterStartAction) {
  s21::SnakeGame game;

  EXPECT_EQ(game.GetState(), s21::SnakeGame::State::kStart);

  game.Update();
  EXPECT_EQ(game.GetState(), s21::SnakeGame::State::kStart);

  game.HandleInput(Start, false);
  game.Update();

  EXPECT_EQ(game.GetState(), s21::SnakeGame::State::kMove);
  EXPECT_EQ(game.GetSnakeLength(), 4);
  EXPECT_EQ(game.GetScore(), 0);
}

TEST_F(SnakeGameTest, EatingAppleIncreasesScoreAndLevelProgression) {
  s21::SnakeGame game;

  game.HandleInput(Start, false);
  game.Update();

  for (int points = 1; points <= 5; ++points) {
    const auto head = game.GetHeadForTests();
    game.ForceAppleForTests(head.first, head.second + 1);
    game.ForceTickForTests();
    game.Update();
    game.Update();
    EXPECT_EQ(game.GetScore(), points);
  }

  EXPECT_EQ(game.GetLevel(), 2);
  EXPECT_EQ(game.GetSnakeLength(), 9);
}

TEST_F(SnakeGameTest, HittingWallEndsGame) {
  s21::SnakeGame game;

  game.HandleInput(Start, false);
  game.Update();

  for (int step = 0; step < FIELD_WIDTH; ++step) {
    game.ForceAppleForTests(0, 0);
    game.ForceTickForTests();
    game.Update();
    if (game.GetState() == s21::SnakeGame::State::kGameOver) {
      break;
    }
  }

  EXPECT_EQ(game.GetState(), s21::SnakeGame::State::kGameOver);
}

}  // namespace
