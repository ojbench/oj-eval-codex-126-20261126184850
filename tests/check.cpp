#include "../game_of_life.hpp"

#include <cassert>
#include <random>
#include <sstream>

int main() {
  std::mt19937 random(2378);
  for (int test = 0; test < 1000; ++test) {
    const int height = 1 + random() % 25, width = 1 + random() % 25;
    std::vector<std::vector<int>> grid(height, std::vector<int>(width));
    std::ostringstream input;
    input << width << ' ' << height << '\n';
    for (auto &line : grid) {
      for (int &cell : line) {
        cell = random() % 2;
        input << (cell ? 'o' : 'b');
      }
      input << "$\n";
    }
    input << "! ignored suffix\n42\n";
    std::istringstream stream(input.str());
    auto *original_input = std::cin.rdbuf(stream.rdbuf());
    Initialize();
    int sentinel;
    std::cin >> sentinel;
    assert(sentinel == 42);
    std::cin.rdbuf(original_input);
    for (int generation = 0; generation < 30; ++generation) {
      std::vector<std::vector<int>> actual(height, std::vector<int>(width));
      for (int cell : life::live) {
        actual[cell / life::stride - 1][cell % life::stride - 1] = 1;
      }
      assert(actual == grid);
      int population = 0;
      for (auto &line : grid) for (int cell : line) population += cell;
      assert(GetLiveCell() == population);

      std::ostringstream encoded;
      auto *original_output = std::cout.rdbuf(encoded.rdbuf());
      PrintGame();
      std::cout.rdbuf(original_output);
      // Reparse output to test both compressed runs and skipped rows.
      std::istringstream roundtrip(encoded.str());
      original_input = std::cin.rdbuf(roundtrip.rdbuf());
      Initialize();
      std::cin.rdbuf(original_input);
      actual.assign(height, std::vector<int>(width));
      for (int cell : life::live) {
        actual[cell / life::stride - 1][cell % life::stride - 1] = 1;
      }
      assert(actual == grid);
      auto next = grid;
      for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
          int neighbors = 0;
          for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
              if ((dx || dy) && y + dy >= 0 && y + dy < height &&
                  x + dx >= 0 && x + dx < width) neighbors += grid[y + dy][x + dx];
            }
          }
          next[y][x] = neighbors == 3 || (grid[y][x] && neighbors == 2);
        }
      }
      grid.swap(next);
      Tick();
    }
  }
  std::cout << "Passed 30,000 random generations and RLE round trips.\n";
}
