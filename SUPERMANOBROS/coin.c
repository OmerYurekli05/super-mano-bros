#include "coin.h"
#include "score.h"
#include "audio.h"
#include <stdio.h>

#define TILE_SIZE 40 // Tile boyutu

Rectangle coins[MAX_COINS];     // Coin konum bilgileri
bool collected[MAX_COINS];      // Coin toplanma durumu
int coinCount = 0;              // Toplam coin sayısı
Texture2D coinTexture;          // Coin görseli

void LoadCoinTexture() {
    coinTexture = LoadTexture("assets/coin.png"); // Coin sprite'ını yükler
}

void LoadCoinsFromMap(const char* filename, int tileSize) {
    FILE* file = fopen(filename, "r"); // Dosyayı okuma modunda aç
    if (!file) return; // Dosya açılamazsa çık

    coinCount = 0;
    int row = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file)) { // Satır satır oku
        for (int col = 0; line[col] != '\0'; col++) { // Her satırdaki karakterleri gez
            if (line[col] == 'C' && coinCount < MAX_COINS) { // C karakteri varsa ve sınırı aşmadıysa
                // Tile konumunu ortalamak için x ve y hesapla
                float x = col * tileSize + (tileSize - coinTexture.width) / 2.0f;
                float y = row * tileSize + (tileSize - coinTexture.height) / 2.0f;

                coins[coinCount] = (Rectangle){ x, y, coinTexture.width, coinTexture.height }; // Coin'in alanı
                collected[coinCount] = false; // Başta toplanmamış
                coinCount++; // Bir coin daha eklendi
            }
        }
        row++; // Bir sonraki satıra geç
    }

    fclose(file); // Dosyayı kapat
}

void DrawCoins() {
    for (int i = 0; i < coinCount; i++) { // Tüm coin'leri dolaş
        if (!collected[i]) { // Toplanmamışsa
            DrawTexture(coinTexture, coins[i].x, coins[i].y, WHITE); // Ekrana çiz
        }
    }
}

void CheckCoinCollisions(Player player) {
    Rectangle playerRect = { player.position.x, player.position.y, 40, 40 }; // Oyuncunun kapladığı dikdörtgen

    for (int i = 0; i < coinCount; i++) { // Her coin'i kontrol et
        if (!collected[i] && CheckCollisionRecs(coins[i], playerRect)) { // Çarpışma varsa ve coin toplanmamışsa
            collected[i] = true;  // Coin artık toplandı
            AddScore(1);          // 1 puan ekle
            PlayCoinSound();      // Ses efekti çal
        }
    }
}

int GetCollectedCoinCount() {
    int count = 0;
    for (int i = 0; i < coinCount; i++) { // Tüm coin'leri dolaş
        if (collected[i]) count++; // Toplanmışsa say
    }
    return count;
}
void UnloadCoinTexture() {
    UnloadTexture(coinTexture);
}// Bu modüle ait dosyaları bellekten siler.