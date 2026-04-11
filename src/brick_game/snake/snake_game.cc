#include "snake_game.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>

namespace s21 {

SnakeGame::SnakeGame()
    : field_rows_{},
      next_rows_{},
      info_{},
      field_{},
      next_{},
      snake_{},
      apple_{0, 0},
      direction_(Direction::kRight),
      requested_direction_(Direction::kRight),
      state_(State::kStart),
      accelerate_(false),
      pending_growth_(0),
      score_(0),
      high_score_(0),
      level_(1),
      speed_(0),
      last_tick_(Clock::now()),
      random_engine_(std::random_device{}()) {
  EnsureBuffers();
  LoadHighScore();
  FillGameInfo();
}

SnakeGame::~SnakeGame() { ReleaseBuffers(); }

void SnakeGame::HandleInput(UserAction_t action, bool hold) {
  accelerate_ = hold;
  if (state_ == State::kTerminate) {
    return;
  }

  switch (action) {
    case Start:
      if (state_ == State::kStart || state_ == State::kGameOver ||
          state_ == State::kVictory) {
        ResetForNewSession();
      }
      break;
    case Pause:
      if (state_ == State::kMove || state_ == State::kShift) {
        state_ = State::kPause;
        info_.pause = 1;
      } else if (state_ == State::kPause) {
        state_ = State::kMove;
        info_.pause = 0;
        last_tick_ = Clock::now();
      }
      break;
    case Terminate:
      state_ = State::kTerminate;
      SaveHighScore();
      break;
    case Left:
      requested_direction_ = TurnLeft(direction_);
      break;
    case Right:
      requested_direction_ = TurnRight(direction_);
      break;
    case Up:
      break;
    case Down:
    case Action:
      accelerate_ = true;
      break;
    default:
      break;
  }
}

GameInfo_t SnakeGame::Update() {
  ProcessState();
  FillGameInfo();
  return info_;
}

void SnakeGame::ForceTickForTests() {
  if (state_ == State::kMove) {
    state_ = State::kShift;
  }
}

void SnakeGame::EnsureBuffers() {
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    field_rows_[row] = field_[row].data();
  }
  for (int row = 0; row < 4; ++row) {
    next_rows_[row] = next_[row].data();
  }
  info_.field = field_rows_;
  info_.next = next_rows_;
}

void SnakeGame::ReleaseBuffers() {
  info_.field = nullptr;
  info_.next = nullptr;
}

void SnakeGame::FillGameInfo() {
  for (auto& row : field_) {
    row.fill(0);
  }
  for (auto& row : next_) {
    row.fill(0);
  }

  for (size_t index = 0; index < snake_.size(); ++index) {
    const Point& cell = snake_[index];
    const int y = cell.first;
    const int x = cell.second;
    if (y >= 0 && y < FIELD_HEIGHT && x >= 0 && x < FIELD_WIDTH) {
      field_[y][x] = (index == 0) ? 3 : 2;
    }
  }
  if (apple_.first >= 0 && apple_.first < FIELD_HEIGHT && apple_.second >= 0 &&
      apple_.second < FIELD_WIDTH) {
    field_[apple_.first][apple_.second] = 1;
  }

  if (state_ == State::kVictory) {
    next_[1][1] = 1;
    next_[1][2] = 1;
    next_[2][1] = 1;
    next_[2][2] = 1;
  } else {
    next_[1][1] = 1;
  }

  info_.score = score_;
  info_.high_score = high_score_;
  info_.level = level_;
  info_.speed = speed_;
  info_.pause = (state_ == State::kPause || state_ == State::kGameOver ||
                 state_ == State::kVictory)
                    ? 1
                    : 0;
}

void SnakeGame::ResetForNewSession() {
  snake_.clear();
  score_ = 0;
  level_ = 1;
  speed_ = TickIntervalMs();
  pending_growth_ = 0;
  accelerate_ = false;
  direction_ = Direction::kRight;
  requested_direction_ = Direction::kRight;
  state_ = State::kSpawn;
  last_tick_ = Clock::now();
}

void SnakeGame::SpawnInitialSnake() {
  snake_.clear();
  const int spawn_row = FIELD_HEIGHT / 2;
  const int spawn_col = FIELD_WIDTH / 2 - 2;
  for (int offset = 0; offset < kInitialLength; ++offset) {
    snake_.push_back({spawn_row, spawn_col + offset});
  }
  std::reverse(snake_.begin(), snake_.end());
  direction_ = Direction::kRight;
  requested_direction_ = Direction::kRight;
}

void SnakeGame::SpawnApple() {
  std::vector<Point> free_cells;
  free_cells.reserve(kMaxSnakeLength - snake_.size());
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      Point candidate{row, col};
      if (!ContainsPoint(candidate)) {
        free_cells.push_back(candidate);
      }
    }
  }

  if (free_cells.empty()) {
    state_ = State::kVictory;
    if (score_ > high_score_) {
      high_score_ = score_;
      SaveHighScore();
    }
    return;
  }

  std::uniform_int_distribution<size_t> distribution(0, free_cells.size() - 1);
  apple_ = free_cells[distribution(random_engine_)];
  state_ = State::kMove;
}

void SnakeGame::ProcessState() {
  switch (state_) {
    case State::kStart:
      break;
    case State::kSpawn:
      if (snake_.empty()) {
        SpawnInitialSnake();
      }
      SpawnApple();
      speed_ = TickIntervalMs();
      break;
    case State::kMove: {
      const auto now = Clock::now();
      const int interval_ms = accelerate_ ? std::max(45, TickIntervalMs() / 3)
                                          : TickIntervalMs();
      speed_ = interval_ms;
      if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last_tick_)
              .count() >= interval_ms) {
        state_ = State::kShift;
      }
      break;
    }
    case State::kShift:
      StepForward();
      last_tick_ = Clock::now();
      break;
    case State::kPause:
    case State::kGameOver:
    case State::kVictory:
    case State::kTerminate:
      break;
  }
}

void SnakeGame::StepForward() {
  direction_ = requested_direction_;

  Point next_head = snake_.front();
  switch (direction_) {
    case Direction::kUp:
      --next_head.first;
      break;
    case Direction::kDown:
      ++next_head.first;
      break;
    case Direction::kLeft:
      --next_head.second;
      break;
    case Direction::kRight:
      ++next_head.second;
      break;
  }

  const Point tail = snake_.back();
  if (next_head != tail || pending_growth_ > 0) {
    if (HasCollision(next_head)) {
      state_ = State::kGameOver;
      if (score_ > high_score_) {
        high_score_ = score_;
      }
      SaveHighScore();
      return;
    }
  }

  snake_.push_front(next_head);
  if (next_head == apple_) {
    ++score_;
    if (score_ > high_score_) {
      high_score_ = score_;
      SaveHighScore();
    }
    level_ = std::min(kMaxLevel, 1 + score_ / 5);
    if (snake_.size() == static_cast<size_t>(kMaxSnakeLength)) {
      state_ = State::kVictory;
      return;
    }
    state_ = State::kSpawn;
  } else {
    snake_.pop_back();
    state_ = State::kMove;
  }
}

bool SnakeGame::IsOpposite(Direction lhs, Direction rhs) const {
  return (lhs == Direction::kUp && rhs == Direction::kDown) ||
         (lhs == Direction::kDown && rhs == Direction::kUp) ||
         (lhs == Direction::kLeft && rhs == Direction::kRight) ||
         (lhs == Direction::kRight && rhs == Direction::kLeft);
}

SnakeGame::Direction SnakeGame::TurnLeft(Direction direction) const {
  Direction result = direction;
  switch (direction) {
    case Direction::kUp:
      result = Direction::kLeft;
      break;
    case Direction::kDown:
      result = Direction::kRight;
      break;
    case Direction::kLeft:
      result = Direction::kDown;
      break;
    case Direction::kRight:
      result = Direction::kUp;
      break;
  }
  return result;
}

SnakeGame::Direction SnakeGame::TurnRight(Direction direction) const {
  Direction result = direction;
  switch (direction) {
    case Direction::kUp:
      result = Direction::kRight;
      break;
    case Direction::kDown:
      result = Direction::kLeft;
      break;
    case Direction::kLeft:
      result = Direction::kUp;
      break;
    case Direction::kRight:
      result = Direction::kDown;
      break;
  }
  return result;
}

bool SnakeGame::HasCollision(const Point& point) const {
  if (point.first < 0 || point.first >= FIELD_HEIGHT || point.second < 0 ||
      point.second >= FIELD_WIDTH) {
    return true;
  }
  return ContainsPoint(point);
}

bool SnakeGame::ContainsPoint(const Point& point) const {
  return std::find(snake_.begin(), snake_.end(), point) != snake_.end();
}

int SnakeGame::TickIntervalMs() const {
  const int level_penalty = (level_ - 1) * 70;
  return std::max(kMinTickMs, 420 - level_penalty);
}

void SnakeGame::LoadHighScore() {
  std::ifstream input(HighScorePath());
  if (input.good()) {
    input >> high_score_;
    if (high_score_ < 0) {
      high_score_ = 0;
    }
  }
}

void SnakeGame::SaveHighScore() const {
  std::ofstream output(HighScorePath(), std::ios::trunc);
  if (output.good()) {
    output << high_score_;
  }
}

std::string SnakeGame::HighScorePath() const {
  const char* env = std::getenv("BRICKGAME_SNAKE_SCORE_FILE");
  return (env != nullptr && *env != '\0') ? env : "snake_high_score.dat";
}

}  // namespace s21
