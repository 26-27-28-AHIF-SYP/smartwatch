#include "simon.h"

void simonReset(SimonGame &game) {
  game.len = 0;
  game.inputPos = 0;
  for (uint8_t i = 0; i < 64; i++) game.seq[i] = 0;
}

void simonNextRound(SimonGame &game, uint32_t randomValue) {
  if (game.len < 64) {
    game.seq[game.len++] = randomValue & 3U;
  }
  game.inputPos = 0;
}

SimonInput simonInput(SimonGame &game, uint8_t index) {
  if (index != game.seq[game.inputPos]) return SIMON_WRONG;
  game.inputPos++;
  if (game.inputPos >= game.len) return SIMON_ROUND_DONE;
  return SIMON_CONTINUE;
}
