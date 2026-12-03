#ifndef SMARTWATCH_TICTACTOE_H
#define SMARTWATCH_TICTACTOE_H

#include <stdint.h>

enum TttCell : uint8_t {
  TTT_EMPTY = 0,
  TTT_PLAYER = 1,
  TTT_AI = 2
};

enum TttResult : uint8_t {
  TTT_RUNNING = 0,
  TTT_PLAYER_WINS = 1,
  TTT_AI_WINS = 2,
  TTT_DRAW = 3
};

struct TttGame {
  uint8_t cells[9];
};

void tttReset(TttGame &game);
bool tttPlay(TttGame &game, uint8_t index, TttCell player);
TttResult tttResult(const TttGame &game);
int tttAiMove(const TttGame &game);

#endif
