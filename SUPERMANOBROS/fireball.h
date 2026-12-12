#ifndef FIREBALL_H
#define FIREBALL_H

#include "raylib.h"
#include "enemy.h"

#define MAX_FIREBALLS 10  // Maksimum ateş topu sayısı

typedef struct {
    Vector2 position;   // Ateş topunun konumu
    Vector2 velocity;   // Ateş topunun hızı
    bool active;        // Aktiflik durumu
} Fireball;

void InitFireballs(); // Ateş toplarını başlatır
void ShootFireball(Vector2 position, int direction); // Yeni ateş topu oluşturur
void UpdateFireballs(); // Ateş toplarını hareket ettirir
void DrawFireballs(); // Ateş toplarını çizer
void CheckFireballEnemyCollision(Fireball* fireball, Enemy* enemies, int enemyCount); // Düşmanla çarpışmayı kontrol eder
void LoadFireball(); // Ateş topu görselini yükler
void UnloadFireball();// Bu modüle ait dosyaları bellekten siler.
extern Fireball fireballs[MAX_FIREBALLS]; // Ateş topu dizisi

#endif
