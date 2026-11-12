#pragma once
#include <stdint.h>

// Simon (Farben merken) Spiellogik ohne LVGL und ohne Hardware, damit sie separat testbar bleibt.
// Farben 0 bis 3. Der Zufallswert kommt von aussen, damit Tests reproduzierbar sind.

static const uint8_t SIMON_MAX = 64;

enum SimonInput : uint8_t { SIMON_OK = 0, SIMON_ROUND_DONE = 1, SIMON_WRONG = 2 };

struct SimonGame {
  uint8_t seq[SIMON_MAX];
  uint8_t len;        // Laenge der aktuellen Folge = Runde
  uint8_t inputPos;   // wie viele Farben der Spieler in dieser Runde schon richtig hat
};

void simonReset(SimonGame &g);
void simonNextRound(SimonGame &g, uint32_t randomValue);   // haengt eine Farbe an
SimonInput simonInput(SimonGame &g, uint8_t color);
