#include "tictactoe.h"

static const uint8_t LINES[8][3] = {
  {0, 1, 2}, {3, 4, 5}, {6, 7, 8},   // Zeilen
  {0, 3, 6}, {1, 4, 7}, {2, 5, 8},   // Spalten
  {0, 4, 8}, {2, 4, 6}               // Diagonalen
};

void tttReset(TttGame &g) {
  for (int i = 0; i < 9; i++) g.cells[i] = TTT_EMPTY;
}

bool tttPlay(TttGame &g, int idx, uint8_t who) {
  if (idx < 0 || idx > 8 || g.cells[idx] != TTT_EMPTY) return false;
  g.cells[idx] = who;
  return true;
}

TttResult tttResult(const TttGame &g) {
  for (const auto &l : LINES) {
    uint8_t a = g.cells[l[0]];
    if (a != TTT_EMPTY && a == g.cells[l[1]] && a == g.cells[l[2]]) {
      return a == TTT_PLAYER ? TTT_PLAYER_WINS : TTT_AI_WINS;
    }
  }
  for (int i = 0; i < 9; i++) {
    if (g.cells[i] == TTT_EMPTY) return TTT_RUNNING;
  }
  return TTT_DRAW;
}

// Feld, mit dem "who" sofort eine Reihe vollendet, sonst -1
static int winningMove(const TttGame &g, uint8_t who) {
  for (const auto &l : LINES) {
    int mine = 0, empty = -1;
    for (int k = 0; k < 3; k++) {
      if (g.cells[l[k]] == who) mine++;
      else if (g.cells[l[k]] == TTT_EMPTY) empty = l[k];
    }
    if (mine == 2 && empty >= 0) return empty;
  }
  return -1;
}

int tttAiMove(const TttGame &g) {
  int m = winningMove(g, TTT_AI);          // 1. selbst gewinnen
  if (m >= 0) return m;
  m = winningMove(g, TTT_PLAYER);          // 2. Sieg des Spielers verhindern
  if (m >= 0) return m;
  if (g.cells[4] == TTT_EMPTY) return 4;   // 3. Mitte
  const int order[8] = {0, 2, 6, 8, 1, 3, 5, 7};   // 4. Ecken, dann Kanten
  for (int i : order) {
    if (g.cells[i] == TTT_EMPTY) return i;
  }
  return -1;
}
