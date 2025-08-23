#include "maze_stuff.hpp"

template <typename T> struct Vector2 {
  T x;
  T y;

  Vector2<T> operator+(Vector2<T> rhs) {
    return Vector2<T>{.x = x + rhs.x, .y = y + rhs.y};
  }
  bool operator==(const Vector2<T> rhs) const {
    return x == rhs.x && y == rhs.y;
  }
};

template <> struct std::hash<Vector2<S32>> {
  std::size_t operator()(const Vector2<S32> hashing) const {
    U64 hash = 0;
    hash |= hashing.x;
    hash <<= 32;
    hash |= hashing.y;

    return hash;
  }
};

const std::vector<Vector2<S32>> neighbors{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

std::forward_list<Vector2<S32>> maze_generate(const Vector2<S32> &size) {
  auto pending_cells = std::vector<Vector2<S32>>{};
  for (auto i = 0; i < (size.x << 1); i += 2) {
    for (auto j = 0; j < (size.y << 1); j += 2) {
      pending_cells.push_back({i, j});
    }
  }

  std::random_device rd;
  std::mt19937 gen(rd());

  std::shuffle(pending_cells.begin(), pending_cells.end(), gen);

  auto old_walls = std::unordered_set<Vector2<S32>>{};
  for (auto i = 1; i < (size.x << 1) + 1; i += 2) {
    for (auto j = 1; j < (size.y << 1) + 1; j += 2) {
      old_walls.insert({i, j});
    }
  }

  auto new_walls = std::forward_list<Vector2<S32>>{};

  std::uniform_int_distribution pick_wall(0, 3);

  while (!pending_cells.empty()) {
    auto &cell = pending_cells.back();

    std::vector<Vector2<S32>> cell_walls{};
    for (const auto neighbor : neighbors) {
      const auto here = cell + neighbor;

      cell_walls.emplace_back(here);
      old_walls.erase(here);
    }

    new_walls.emplace_front(cell_walls.at(pick_wall(gen)));
    new_walls.emplace_front(cell);
    pending_cells.pop_back();
  }

  return new_walls;
}

void maze_print(const std::forward_list<Vector2<S32>> &maze,
                const Vector2<S32> &size) {
  wchar_t walls_rendered[(size.y << 1) + 3][(size.x << 1) + 3];
  for (auto i = 0; i < ((size.y << 1) + 3); i++) {
    for (auto j = 0; j < ((size.x << 1) + 3); j++) {
        walls_rendered[i][j] = L' ';
    }
  }

  for (const auto wall : maze) {
    walls_rendered[wall.y + 2][wall.x + 2] = L'█';
  }

  for (auto i = 0; i < (size.y << 1) + 3; i++) {
    walls_rendered[i][0] = L'█';
    walls_rendered[i][(size.x << 1) + 2] = L'█';
  }
  for (auto i = 0; i < (size.x << 1) + 3; i++) {
    walls_rendered[0][i] = L'█';
    walls_rendered[(size.y << 1) + 2][i] = L'█';
  }

  for (auto i = 0; i < ((size.y << 1) + 3); i++) {
    for (auto j = 0; j < ((size.x << 1) + 3); j++) {
      std::printf("%lc", walls_rendered[i][j]);
    }
    std::printf("\n");
  }
}

int main(int argc, char const *argv[]) {
  try {
    auto size = Vector2<S32>{.x = 16, .y = 8};
    auto maze = maze_generate(size);

    std::setlocale(LC_ALL, "");
    maze_print(maze, size);

    return EXIT_SUCCESS;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    
    return EXIT_FAILURE;
  }
}
