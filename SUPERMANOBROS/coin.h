#ifndef COIN_H
#define COIN_H

#include "player.h"
#include "raylib.h"

#define MAX_COINS 100  // Maksimum coin sayısı

extern Rectangle coins[MAX_COINS];      // Coin konumları
extern bool collected[MAX_COINS];       // Toplanma durumu
extern int coinCount;                   // Yüklenen coin sayısı

void LoadCoinsFromMap(const char* filename, int tileSize); // Haritadan coin yükler
void DrawCoins();                    // Coinleri çizer
void LoadCoinTexture();              // Coin görselini yükler
void CheckCoinCollisions(Player player); // Oyuncu ile çarpışmayı kontrol eder
int GetCollectedCoinCount();        // Toplanan coin sayısını döner
void UnloadCoinTexture();           // Bu modüle ait dosyaları bellekten siler.
extern Texture2D coinTexture;       // Coin görseli 

#endif
