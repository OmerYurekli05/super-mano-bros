#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "player.h"

#define MAX_ENEMIES 100 // Maksimum düşman sayısı
#define TILE_SIZE 40    // Tile boyutu

typedef struct Enemy {
    Vector2 position;  // Düşmanın konumu
    Vector2 velocity;  // Düşmanın hızı
    bool active;       // Düşman aktif mi?
    int type;          // Düşman türü (0, 1, 2, 3)
} Enemy;

void InitEnemies(Enemy enemies[], int count);                             // Düşmanları başlatır
void CreateEnemiesFromMap(const char* filename, Enemy enemies[], int maxEnemies); // Haritadan düşman oluşturur
void SpawnEnemy(Enemy enemies[], int count, Vector2 position);           // Belirtilen konuma düşman ekler
void UpdateEnemies(Enemy enemies[], int count);                          // Düşmanları günceller
void DrawEnemies(Enemy enemies[], int count);                            // Düşmanları çizer
bool CheckEnemyCollision(Player player, Enemy enemy);                    // Oyuncuyla çarpışmayı kontrol eder
void LoadEnemyTextures();                                                // Düşman görsellerini yükler
void UnloadEnemyTextures();                                              // Bu modüle ait dosyaları bellekten siler.

#endif
