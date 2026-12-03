#include "simon.h"

void simonReset(SimonGame &g) {
  g.len = 0;
  g.inputPos = 0;
}

void simonNextRound(SimonGame &g, uint32_t randomValue) {
  if (g.len < SIMON_MAX) g.seq[g.len++] = randomValue % 4;
  g.inputPos = 0;
}

SimonInput simonInput(SimonGame &g, uint8_t color) {
  if (g.inputPos >= g.len || g.seq[g.inputPos] != color) return SIMON_WRONG;
  g.inputPos++;
  return g.inputPos == g.len ? SIMON_ROUND_DONE : SIMON_OK;
}
