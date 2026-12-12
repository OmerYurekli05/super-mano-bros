#ifndef LEVEL_H
#define LEVEL_H

#include "raylib.h"

#define MAX_ROWS 100           // Maksimum satır sayısı
#define MAX_COLS 600           // Maksimum sütun sayısı
#define TILE_SIZE 40           // Bir tile'ın piksel boyutu
#define LEVEL_COUNT 6   // Level sayısı

extern char level[MAX_ROWS][MAX_COLS]; // Harita verisi
extern int levelWidth;                 // Harita genişliği (tile cinsinden)
extern int levelHeight;                // Harita yüksekliği

typedef struct {
    int x; // X koordinatı (tile)
    int y; // Y koordinatı (tile)
} Position;

void LoadLevel(const char* filename);                        // Harita dosyasını yükler
void DrawLevel(void);                                       // Haritayı ekrana çizer
Position GetPlayerSpawn(void);                              // Oyuncunun başlangıç konumunu döner
int IsCollidingWithWall(float x, float y, int width, int height); // Duvarla çarpışma kontrolü
float GetGroundYAt(float x);                                // X noktasındaki yer seviyesi
int IsEnemyCollidingWithWall(float x, float y, int width, int height); // Düşman çarpışma kontrolü
Rectangle GetFinishArea();                                  // Bitiriş alanını döner
void LoadLevelTextures();                                   // Harita görsellerini yükler
char GetTileAt(int tileX, int tileY);                       // Tile karakterini döner
void SetTileAt(int tileX, int tileY, char tile);            // Tile karakterini değiştirir
Rectangle GetPipeRect();                                    // Giriş borusunun alanı
Rectangle GetExitPipeRect();                                // Çıkış borusunun alanı
void UnloadLevelTextures();                                 // Bu modüle ait dosyaları bellekten siler.
#endif
