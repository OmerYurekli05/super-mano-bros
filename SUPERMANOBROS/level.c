#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>       // Dosya işlemleri
#include <stdlib.h>      // exit() fonksiyonu
#include <string.h>      // String işlemleri
#include "raylib.h"
#include "player.h"
#include "level.h"

char level[MAX_ROWS][MAX_COLS];   // Harita dizisi (karakter bazlı 2D dizi)
int levelWidth = 0;               // Harita sütun sayısı (genişlik)
int levelHeight = 0;              // Harita satır sayısı (yükseklik)

// Blok görselleri
static Texture2D blockTexture;        // Duvar
static Texture2D questionTexture;     // Soru kutusu
static Texture2D grass1Texture;       // Çim 1
static Texture2D grass2Texture;       // Çim 2
static Texture2D stoneTexture;        // Taş
static Texture2D bushTexture;         // Çalı
static Texture2D cloudTexture;        // Bulut
static Texture2D pipeTexture;         // Boru
static Texture2D glassTexture;        // Cam
static Texture2D princessTexture;     // Prenses
static Texture2D backgroundTexture;   // Arka plan
static Texture2D finishTexture;       // Bitiş bloğu

void LoadLevelTextures() {
    blockTexture = LoadTexture("assets/block.png");
    questionTexture = LoadTexture("assets/question1.png");
    grass1Texture = LoadTexture("assets/grass1.png");
    grass2Texture = LoadTexture("assets/grass2.png");
    stoneTexture = LoadTexture("assets/stone.png");
    bushTexture = LoadTexture("assets/bush.png");
    cloudTexture = LoadTexture("assets/cloud.png");
    pipeTexture = LoadTexture("assets/pipe.png");
    glassTexture = LoadTexture("assets/glass.png");
    princessTexture = LoadTexture("assets/princess2.png");
    backgroundTexture = LoadTexture("assets/bg_tile.png");
    finishTexture = LoadTexture("assets/finish.png");
}

void DrawLevel() {
    for (int y = 0; y < levelHeight; y++) {            // Satırları dolaş
        for (int x = 0; x < levelWidth; x++) {         // Sütunları dolaş
            char tile = level[y][x];                   // Haritadaki karakter
            int px = x * TILE_SIZE;                    // Piksel pozisyonu X
            int py = y * TILE_SIZE;                    // Piksel pozisyonu Y

            switch (tile) {
            case '#': DrawTexture(blockTexture, px, py, WHITE); break; // Blok
            case '.': DrawTexture(backgroundTexture, px, py, WHITE); break; // Boşluk
            case 'N': // Prenses
                DrawTexture(backgroundTexture, px, py, WHITE);
                DrawTexture(princessTexture, px - 10, py -5 , WHITE); break;
            case 'M': DrawTexture(grass2Texture, px, py, WHITE); break; // Çim 2
            case 'G': DrawTexture(grass1Texture, px, py, WHITE); break; // Çim 1
            case 'B': // Bitiş bloğu
                DrawTexture(backgroundTexture, px, py, WHITE);
                DrawTexture(finishTexture, px, py, WHITE); break;
            case 'K': case 'P': case 'E': case 'C': // Arkaplan karakterleri
                DrawTexture(backgroundTexture, px, py, WHITE); break;
            case 'X': DrawTexture(questionTexture, px, py, WHITE); break; // Soru kutusu
            case 'S': DrawTexture(stoneTexture, px, py, WHITE); break; // Taş
            case 'I': // Çalı
                DrawTexture(backgroundTexture, px, py, WHITE);
                DrawTexture(bushTexture, px, py + 20, WHITE); break;
            case 'D': // Bulut
                DrawTexture(backgroundTexture, px, py, WHITE);
                DrawTexture(cloudTexture, px, py, WHITE); break;
            case 'V': // Cam
                DrawTexture(backgroundTexture, px, py, WHITE);
                DrawTexture(glassTexture, px, py, WHITE); break;
            case 'T': case 'U': // Borular
                DrawTexture(backgroundTexture, px, py, WHITE);
                DrawTexture(pipeTexture, px, py, WHITE); break;
            }
        }
    }
}

void LoadLevel(const char* filename) {
    FILE* file = fopen(filename, "r"); // Dosyayı aç
    if (!file) {
        printf("Dosya bulunamadı: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_COLS];
    levelHeight = 0;
    levelWidth = 0;

    while (fgets(line, sizeof(line), file) && levelHeight < MAX_ROWS) {
        int len = strlen(line);
        if (line[len - 1] == '\n') line[len - 1] = '\0'; // Satır sonunu sil
        strcpy(level[levelHeight], line);                // Satırı diziye kopyala
        if (len > levelWidth) levelWidth = len - 1;      // En uzun satıra göre genişlik    
        levelHeight++;                                   // Yeni satıra geç
    }

    fclose(file); // Dosyayı kapat
}

Position GetPlayerSpawn(void) {
    Position spawn = { -1, -1 }; // Bulunamazsa dönecek pozisyon

    for (int y = 0; y < levelHeight; y++) {
        for (int x = 0; x < levelWidth; x++) {
            if (level[y][x] == 'P') { // Oyuncu başlangıcı
                spawn.x = x * TILE_SIZE;
                spawn.y = y * TILE_SIZE;
                return spawn;
            }
        }
    }

    return spawn; // Bulunamazsa {-1, -1}
}

char GetTileAt(int tileX, int tileY) {
    if (tileX < 0 || tileX >= levelWidth || tileY < 0 || tileY >= levelHeight) return ' '; // Sınır dışı kontrolü
    return level[tileY][tileX]; // Haritadaki karakteri döndür
}

void SetTileAt(int tileX, int tileY, char tile) {
    if (tileX < 0 || tileX >= levelWidth || tileY < 0 || tileY >= levelHeight) return;
    level[tileY][tileX] = '#'; // Dolu alanı boş yap
}

int IsCollidingWithWall(float x, float y, int width, int height) {
    int left = x / TILE_SIZE;
    int right = (x + width - 1) / TILE_SIZE;
    int top = y / TILE_SIZE;
    int bottom = (y + height - 1) / TILE_SIZE;

    for (int row = top; row <= bottom; row++) {
        for (int col = left; col <= right; col++) {
            char tile = level[row][col];
            if (tile == '#' || tile == 'G' || tile == 'M' || tile == 'X' || tile == 'T' || tile == 'U' || tile == 'S'|| tile == 'V') {
                return true; // Sert blok varsa çarpışma
            }
        }
    }

    return false; // Serbest geçiş
}

float GetGroundYAt(float x) {
    int tileX = (int)(x / TILE_SIZE);
    if (tileX < 0 || tileX >= levelWidth) return (levelHeight - 1) * TILE_SIZE; // Ekran dışıysa en alt döner

    for (int y = levelHeight - 1; y >= 0; y--) {
        if (level[y][tileX] == '#') return y * TILE_SIZE; // İlk zemin bulundu
    }

    return (levelHeight - 1) * TILE_SIZE; // Zemin yoksa en alt
}

int IsEnemyCollidingWithWall(float x, float y, int width, int height) {
    int left = x / TILE_SIZE;
    int right = (x + width - 1) / TILE_SIZE;
    int top = y / TILE_SIZE;
    int bottom = (y + height - 1) / TILE_SIZE;

    for (int row = top; row <= bottom; row++) {
        for (int col = left; col <= right; col++) {
            char tile = level[row][col];
            if (tile == '#' || tile == 'K' || tile == 'T' || tile == 'U' || tile == 'X' || tile == 'S') {
                return true; // Düşmana çarptıran blok
            }
        }
    }

    return false; // Temiz yol
}

Rectangle GetFinishArea() {
    for (int y = 0; y < levelHeight; y++) {
        for (int x = 0; x < levelWidth; x++) {
            if (level[y][x] == 'B') { // Bitiş bloğu
                return (Rectangle) { x* TILE_SIZE, y* TILE_SIZE, TILE_SIZE, TILE_SIZE };
            }
        }
    }
    return (Rectangle) { -100, -100, 0, 0 }; // Yoksa sahte alan
}

Rectangle GetPipeRect() {
    for (int y = 0; y < levelHeight; y++) {
        for (int x = 0; x < levelWidth; x++) {
            if (level[y][x] == 'T') { // Giriş borusu
                return (Rectangle) { x* TILE_SIZE, y* TILE_SIZE, TILE_SIZE, TILE_SIZE };
            }
        }
    }
    return (Rectangle) { -100, -100, 0, 0 }; // Yoksa sahte alan
}

Rectangle GetExitPipeRect() {
    for (int y = 0; y < levelHeight; y++) {
        for (int x = 0; x < levelWidth; x++) {
            if (level[y][x] == 'U') { // Çıkış borusu
                return (Rectangle) { x* TILE_SIZE, y* TILE_SIZE, TILE_SIZE, TILE_SIZE };
            }
        }
    }
    return (Rectangle) { -100, -100, 0, 0 }; // Yoksa sahte alan
}

void UnloadLevelTextures() {
    UnloadTexture(blockTexture);
    UnloadTexture(questionTexture);
    UnloadTexture(grass1Texture);
    UnloadTexture(grass2Texture);
    UnloadTexture(stoneTexture);
    UnloadTexture(bushTexture);
    UnloadTexture(cloudTexture);
    UnloadTexture(glassTexture);
    UnloadTexture(princessTexture);
    UnloadTexture(pipeTexture);
    UnloadTexture(backgroundTexture);
    UnloadTexture(finishTexture);
}// Bu modüle ait dosyaları bellekten siler.