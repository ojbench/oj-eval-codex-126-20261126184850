#include "../game_of_life.hpp"

int main(int argc, char **) {
  Initialize();
  int rounds;
  std::cin >> rounds;
  if (argc > 1) {
    while (rounds--) Tick();
    PrintGame();
    return 0;
  }
  for (int round = 0; round <= rounds; ++round) {
    PrintGame();
    std::cout << round << ' ' << GetLiveCell() << '\n';
    if (round < rounds) Tick();
  }
}
