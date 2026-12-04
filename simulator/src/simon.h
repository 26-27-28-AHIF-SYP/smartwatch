#ifndef SMARTWATCH_SIMON_H
#define SMARTWATCH_SIMON_H

#include <stdint.h>

struct SimonGame {
  uint8_t seq[64];
  uint8_t len;
  uint8_t inputPos;
};

enum SimonInput : uint8_t {
  SIMON_CONTINUE = 0,
  SIMON_ROUND_DONE = 1,
  SIMON_WRONG = 2
};

void simonReset(SimonGame &game);
void simonNextRound(SimonGame &game, uint32_t randomValue);
SimonInput simonInput(SimonGame &game, uint8_t index);

#endif
