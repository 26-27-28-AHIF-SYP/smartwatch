#include "tictactoe.h"

void tttReset(TttGame &game) {
  for (uint8_t i = 0; i < 9; i++) game.cells[i] = TTT_EMPTY;
}

bool tttPlay(TttGame &game, uint8_t index, TttCell player) {
  if (index >= 9 || game.cells[index] != TTT_EMPTY) return false;
  game.cells[index] = player;
  return true;
}

TttResult tttResult(const TttGame &game) {
  static const uint8_t lines[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
  };
  for (uint8_t i = 0; i < 8; i++) {
    uint8_t a = game.cells[lines[i][0]];
    if (a != TTT_EMPTY &&
        a == game.cells[lines[i][1]] &&
        a == game.cells[lines[i][2]]) {
      return a == TTT_PLAYER ? TTT_PLAYER_WINS : TTT_AI_WINS;
    }
  }
  for (uint8_t i = 0; i < 9; i++) {
    if (game.cells[i] == TTT_EMPTY) return TTT_RUNNING;
  }
  return TTT_DRAW;
}

static int findMove(const TttGame &game, TttCell player) {
  for (uint8_t i = 0; i < 9; i++) {
    if (game.cells[i] != TTT_EMPTY) continue;
    TttGame trial = game;
    trial.cells[i] = player;
    TttResult result = tttResult(trial);
    if ((player == TTT_AI && result == TTT_AI_WINS) ||
        (player == TTT_PLAYER && result == TTT_PLAYER_WINS)) return i;
  }
  return -1;
}

int tttAiMove(const TttGame &game) {
  int move = findMove(game, TTT_AI);
  if (move >= 0) return move;
  move = findMove(game, TTT_PLAYER);
  if (move >= 0) return move;
  if (game.cells[4] == TTT_EMPTY) return 4;
  static const uint8_t corners[] = {0, 2, 6, 8};
  for (uint8_t i = 0; i < 4; i++) {
    if (game.cells[corners[i]] == TTT_EMPTY) return corners[i];
  }
  for (uint8_t i = 0; i < 9; i++) {
    if (game.cells[i] == TTT_EMPTY) return i;
  }
  return -1;
}
