// Vibrationsmotor (Muenzmotor 3 V, ERM) ueber MOSFET/Transistor, nicht blockierend.
// Der Motor haengt NIE direkt am GPIO, sondern immer an einem Schalttransistor.
#pragma once
#include <Arduino.h>

void vibInit(int pin, uint8_t strength);               // strength 0-255 (PWM)
void vibSetStrength(uint8_t strength);
void vibPulse(uint16_t ms);                            // ein einzelner Impuls
void vibPattern(const uint16_t *steps, uint8_t count); // an, aus, an, aus ... in ms
void vibStop();
void vibUpdate();                                      // in loop() aufrufen

// Fertige Muster
void vibTick();     // sehr kurz, z. B. Seitenwechsel
void vibClick();    // Tastendruck
void vibDouble();   // zweimal kurz, z. B. gewonnen
void vibError();    // lang, z. B. Fehler / verloren
