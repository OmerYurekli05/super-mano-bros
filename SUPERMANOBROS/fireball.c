#include "fireball.h"
#include "level.h"

static Texture2D fireballTexture; // Ateş topu sprite'ı

Fireball fireballs[MAX_FIREBALLS]; // Ateş toplarının dizisi

void InitFireballs() {
    for (int i = 0; i < MAX_FIREBALLS; i++) {
        fireballs[i].active = false; // Hepsini pasif yaparak başlat
    }
}

void ShootFireball(Vector2 position, int direction) {
    for (int i = 0; i < 10; i++) {
        if (!fireballs[i].active) { // Kullanılmayan ilk slotu bul
            fireballs[i].position = position;
            fireballs[i].velocity = (Vector2){ 12.0f * direction, 0 }; // Yönüne göre hız ver
            fireballs[i].active = true;
            break; // İlk boş slot kullanıldı, çık
        }
    }
}

void UpdateFireballs() {
    for (int i = 0; i < MAX_FIREBALLS; i++) {
        if (fireballs[i].active) {
            fireballs[i].position.x += fireballs[i].velocity.x; // Ateş topunu hareket ettir

            // Duvarla çarpışıyorsa pasif yap
            if (IsCollidingWithWall(fireballs[i].position.x, fireballs[i].position.y, 20, 20)) {
                fireballs[i].active = false;
                continue; // Devam etme, bu topu artık güncelleme
            }

            // Ekran dışına çıktıysa pasif yap
            if (fireballs[i].position.x < 0 || fireballs[i].position.x > 20000) {
                fireballs[i].active = false;
            }
        }
    }
}

void LoadFireball() {
    fireballTexture = LoadTexture("assets/fire.png"); // Ateş sprite'ını yükle
}

void DrawFireballs() {
    for (int i = 0; i < MAX_FIREBALLS; i++) {
        if (fireballs[i].active) {
            DrawTexture(fireballTexture, fireballs[i].position.x, fireballs[i].position.y, WHITE); // Aktif olanları çiz
        }
    }
}

void CheckFireballEnemyCollision(Fireball* fireball, Enemy* enemies, int enemyCount) {
    Rectangle fireRect = { fireball->position.x, fireball->position.y, 20, 20 }; // Ateşin alanı

    for (int i = 0; i < enemyCount; i++) {
        if (enemies[i].active) {
            Rectangle enemyRect = { enemies[i].position.x, enemies[i].position.y, 40, 40 }; // Düşmanın alanı

            // Çarpışma varsa düşmanı ve ateşi pasif yap
            if (CheckCollisionRecs(fireRect, enemyRect)) {
                fireball->active = false;
                enemies[i].active = false;
                break; // Tek düşmanla çarpışınca dur
            }
        }
    }
}

void UnloadFireball() {
    UnloadTexture(fireballTexture);
}// Bu modüle ait dosyaları bellekten siler.