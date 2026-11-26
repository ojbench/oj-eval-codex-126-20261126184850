#pragma once

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace life {
inline int rows, columns, stride;
inline std::vector<unsigned char> counts;
inline std::vector<int> live, touched;

inline void AppendRun(std::string &output, int length, char symbol) {
  if (length == 0) return;
  if (length > 1) output += std::to_string(length);
  output += symbol;
}
}  // namespace life

inline void Initialize() {
  using namespace life;
  std::cin >> columns >> rows;
  stride = columns + 2;
  counts.assign((rows + 2) * stride, 0);
  live.clear();
  touched.clear();
  int y = 1, x = 1, run = 0;
  char symbol;
  while (std::cin.get(symbol)) {
    if (symbol == '!') {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      break;
    }
    if (symbol >= '0' && symbol <= '9') {
      run = run * 10 + symbol - '0';
      continue;
    }
    if (symbol != 'b' && symbol != 'o' && symbol != '$') continue;
    const int length = run == 0 ? 1 : run;
    run = 0;
    if (symbol == '$') {
      y += length;
      x = 1;
    } else {
      if (symbol == 'o') {
        for (int i = 0; i < length; ++i) live.push_back(y * stride + x + i);
      }
      x += length;
    }
  }
}

inline void Tick() {
  using namespace life;
  if (live.empty()) return;
  touched.clear();
  // Each live cell contributes at most nine distinct candidates.
  const std::size_t bound = std::min(counts.size(), live.size() * 9);
  if (touched.capacity() < bound) {
    std::vector<int>().swap(touched);
    touched.reserve(bound);
  }
  for (int cell : live) {
    counts[cell] = 16;  // The high bit records the previous generation.
    touched.push_back(cell);
  }
  for (int cell : live) {
    for (int dy = -1; dy <= 1; ++dy) {
      for (int dx = -1; dx <= 1; ++dx) {
        if (dy == 0 && dx == 0) continue;
        const int neighbor = cell + dy * stride + dx;
        if (counts[neighbor] == 0) touched.push_back(neighbor);
        ++counts[neighbor];
      }
    }
  }
  live.clear();
  for (int cell : touched) {
    const unsigned char value = counts[cell];
    counts[cell] = 0;
    if (value != 3 && value != 18 && value != 19) continue;
    const int y = cell / stride, x = cell % stride;
    // The padded border is always dead, even if it has three neighbors.
    if (y >= 1 && y <= rows && x >= 1 && x <= columns) live.push_back(cell);
  }
}

inline int GetLiveCell() {
  return static_cast<int>(life::live.size());
}

inline void PrintGame() {
  using namespace life;
  std::sort(live.begin(), live.end());
  std::string output;
  int previous_row = 1, next_column = 1;
  for (std::size_t i = 0; i < live.size();) {
    const int y = live[i] / stride, x = live[i] % stride;
    if (y != previous_row) {
      AppendRun(output, y - previous_row, '$');
      previous_row = y;
      next_column = 1;
    }
    AppendRun(output, x - next_column, 'b');
    std::size_t end = i + 1;
    while (end < live.size() && live[end] == live[end - 1] + 1) ++end;
    AppendRun(output, static_cast<int>(end - i), 'o');
    next_column = x + static_cast<int>(end - i);
    i = end;
  }
  std::cout << columns << ' ' << rows << '\n' << output << "!\n";
}
