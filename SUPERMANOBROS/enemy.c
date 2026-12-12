#include "enemy.h"
#include <stdio.h>
#include "level.h"

static Texture2D enemyTextures[5]; // 5 farklı düşman görseli

void LoadEnemyTextures() {
    enemyTextures[0] = LoadTexture("assets/enemy1.png");
    enemyTextures[1] = LoadTexture("assets/enemy2.png");
    enemyTextures[2] = LoadTexture("assets/enemy3.png");
    enemyTextures[3] = LoadTexture("assets/enemy4.png");
    enemyTextures[4] = LoadTexture("assets/enemy5.png");
}

void UnloadEnemyTextures() {
    for (int i = 0; i < 5; i++) {
        UnloadTexture(enemyTextures[i]);
    }
}// Bu modüle ait dosyaları bellekten siler.

void CreateEnemiesFromMap(const char* filename, Enemy enemies[], int maxEnemies) {
    FILE* file = fopen(filename, "r");
    if (!file) return; // Dosya açılamazsa çık

    int x = 0, y = 0;
    int enemyCount = 0;
    char ch;

    // Dosyayı karakter karakter oku
    while ((ch = fgetc(file)) != EOF && enemyCount < maxEnemies) {
        if (ch == 'E') { // E karakteri düşmanı temsil eder
            Vector2 pos = { x * TILE_SIZE, y * TILE_SIZE };
            SpawnEnemy(enemies, maxEnemies, pos);
            enemyCount++;
        }

        // Satır sonu kontrolü
        if (ch == '\n' || ch == '\r') {
            if (ch == '\r' && fgetc(file) != '\n') {
                fseek(file, -1, SEEK_CUR); // CRLF düzeltmesi
            }
            y++;    // Yeni satıra geç
            x = 0;  // Satır başına dön
        }
        else {
            x++; // Aynı satırda bir sonraki sütuna geç
        }
    }

    fclose(file);
}

void InitEnemies(Enemy enemies[], int count) {
    for (int i = 0; i < count; i++) {
        enemies[i].active = false; // Tüm düşmanları pasif yap
    }
}

void SpawnEnemy(Enemy enemies[], int count, Vector2 position) {
    for (int i = 0; i < count; i++) {
        if (!enemies[i].active) { // Boş slot bulunduysa
            enemies[i].position = position; // Pozisyon ata
            enemies[i].velocity = (Vector2){ -12.5f, 0 }; // Sola doğru hareket
            enemies[i].active = true;
            enemies[i].type = GetRandomValue(0, 4); // Rastgele düşman türü
            break;
        }
    }
}

void UpdateEnemies(Enemy enemies[], int count) {
    for (int i = 0; i < count; i++) {
        if (!enemies[i].active) continue; // Pasif düşmanları atla

        float newX = enemies[i].position.x + enemies[i].velocity.x; // Yeni x konumu
        float checkY = enemies[i].position.y + TILE_SIZE / 2;       // Yerden kontrol noktası

        // Duvarla ya da görünmez blokla çarpışma varsa yön değiştir
        if (IsEnemyCollidingWithWall(newX, checkY, TILE_SIZE, 1)) {
            enemies[i].velocity.x *= -1; // Yön tersine çevrilir
        }
        else {
            enemies[i].position.x = newX; // İlerlemeye devam et
        }
    }
}

void DrawEnemies(Enemy enemies[], int count) {
    for (int i = 0; i < count; i++) {
        if (enemies[i].active) {
            DrawTexture(enemyTextures[enemies[i].type], enemies[i].position.x, enemies[i].position.y, WHITE); // Düşmanı çiz
        }
    }
}

bool CheckEnemyCollision(Player player, Enemy enemy) {
    Rectangle enemyRect = { enemy.position.x, enemy.position.y, TILE_SIZE, TILE_SIZE };
    Rectangle playerRect = { player.position.x, player.position.y, TILE_SIZE, TILE_SIZE };
    return enemy.active && CheckCollisionRecs(enemyRect, playerRect); // Çarpışma varsa true döner
}
