#ifndef SCORE_H
#define SCORE_H

#include "player.h"
#include "raylib.h"

void InitScore();                // Skoru sıfırlar
void AddScore(int amount);       // Skora puan ekler
void DrawScore();                // Skoru ekrana yazar
int GetScore();                  // Skoru döner
void DrawTopScores();			// En yüksek 5 skoru yazar
#endif
