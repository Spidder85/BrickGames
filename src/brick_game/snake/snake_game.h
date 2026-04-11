#ifndef S21_BRICK_GAME_SNAKE_SNAKE_GAME_H_
#define S21_BRICK_GAME_SNAKE_SNAKE_GAME_H_

#include <array>
#include <chrono>
#include <deque>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../common/game_interface.h"

namespace s21 {

class SnakeGame final : public IGame {
 public:
  enum class State {
    kStart,
    kSpawn,
    kMove,
    kShift,
    kPause,
    kGameOver,
    kVictory,
    kTerminate
  };

  enum class Direction { kUp, kDown, kLeft, kRight };

  SnakeGame();
  ~SnakeGame() override;

  void HandleInput(UserAction_t action, bool hold) override;
  GameInfo_t Update() override;

  State GetState() const { return state_; }
  int GetScore() const { return score_; }
  int GetLevel() const { return level_; }
  int GetSnakeLength() const { return static_cast<int>(snake_.size()); }
  std::pair<int, int> GetHeadForTests() const { return snake_.front(); }
  std::pair<int, int> GetAppleForTests() const { return apple_; }
  void ForceAppleForTests(int row, int col) { apple_ = {row, col}; }
  void ForceTickForTests();

 private:
  using Clock = std::chrono::steady_clock;
  using Point = std::pair<int, int>;

  static constexpr int kMaxSnakeLength = FIELD_WIDTH * FIELD_HEIGHT;
  static constexpr int kInitialLength = 4;
  static constexpr int kMinTickMs = 110;
  static constexpr int kMaxLevel = 10;

  void EnsureBuffers();
  void ReleaseBuffers();
  void FillGameInfo();
  void ResetForNewSession();
  void SpawnInitialSnake();
  void SpawnApple();
  void ProcessState();
  void StepForward();
  Direction TurnLeft(Direction direction) const;
  Direction TurnRight(Direction direction) const;
  bool IsOpposite(Direction lhs, Direction rhs) const;
  bool HasCollision(const Point& point) const;
  bool ContainsPoint(const Point& point) const;
  int TickIntervalMs() const;
  void LoadHighScore();
  void SaveHighScore() const;
  std::string HighScorePath() const;

  int* field_rows_[FIELD_HEIGHT];
  int* next_rows_[4];
  GameInfo_t info_;
  std::array<std::array<int, FIELD_WIDTH>, FIELD_HEIGHT> field_;
  std::array<std::array<int, 4>, 4> next_;
  std::deque<Point> snake_;
  Point apple_;
  Direction direction_;
  Direction requested_direction_;
  State state_;
  bool accelerate_;
  int pending_growth_;
  int score_;
  int high_score_;
  int level_;
  int speed_;
  Clock::time_point last_tick_;
  std::mt19937 random_engine_;
};

}  // namespace s21

#endif  // S21_BRICK_GAME_SNAKE_SNAKE_GAME_H_
