#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"

void InitAudio();         // Sesleri başlatır ve yükler
void UpdateMainMusic();   // Ana müziği günceller
void PlayJumpSound();     // Zıplama sesi
void PlayCoinSound();     // Coin toplama sesi
void PlayDeathSound();    // Ölüm sesi
void PlayGOverSound();    // Game over sesi
void PlayFireSound();     // Ateş sesi
void UnloadAudio();	      // Bu modüle ait dosyaları bellekten siler.

#endif
