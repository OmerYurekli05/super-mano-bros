#ifndef ANIM_H
#define ANIM_H

#include "raylib.h"
#include "player.h"

void LoadPlayerSprites(void);           // Oyuncu sprite'larını yükler
void UpdateAnimation(Player* player);   // Animasyon durumunu günceller(idle / running / jumping)
void DrawAnimatedPlayer(Player player); // Oyuncuyu çizer(çizim pozisyonu position'dan alınır)
void UnloadPlayerSprites();				// Bu modüle ait dosyaları bellekten siler.

#endif

