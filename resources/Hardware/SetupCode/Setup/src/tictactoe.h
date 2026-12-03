#pragma once
#include <stdint.h>

// Tic Tac Toe Spiellogik ohne LVGL und ohne Hardware, damit sie separat testbar bleibt.
// Felder 0 bis 8, zeilenweise von links oben nach rechts unten.

enum TttCell : uint8_t { TTT_EMPTY = 0, TTT_PLAYER = 1, TTT_AI = 2 };
enum TttResult : uint8_t { TTT_RUNNING = 0, TTT_PLAYER_WINS = 1, TTT_AI_WINS = 2, TTT_DRAW = 3 };

struct TttGame {
  uint8_t cells[9];
};

void tttReset(TttGame &g);
bool tttPlay(TttGame &g, int idx, uint8_t who);   // false, wenn das Feld belegt oder ungueltig ist
TttResult tttResult(const TttGame &g);
int tttAiMove(const TttGame &g);                  // bester Zug der Uhr, -1 wenn kein Feld frei ist
