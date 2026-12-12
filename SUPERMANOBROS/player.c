#include "player.h"
#include "level.h"
#include "ui.h"
#include "score.h"
#include "audio.h"

#define PLAYER_WIDTH 40
#define PLAYER_HEIGHT 40

static double lastJumpTime = 0; // Son zıplama zamanı (double ile GetTime karşılaştırması için)

Player CreatePlayer(Vector2 position) {
    Player player;
    player.position = position;                // Başlangıç pozisyonu
    player.velocity = (Vector2){ 0, 0 };       // Hareketsiz başlar
    player.speed = 7.5f;                       // Yatay hız
    player.jumpStrength = 7.5f;                // Zıplama kuvveti
    player.isOnGround = true;                  // Başta yerde başlat
    player.jumpCount = 0;                      // Zıplama sayısı sıfır
    player.lives = 2;                          // 5 canla başla
    player.facing = 1;                         // Sağ tarafa bakar
    return player;
}

void UpdatePlayer(Player* player, float gravity) {
    float moveX = 0;

    // Sağ veya sol tuşuna basıldıysa yatay hareketi ayarla
    if (IsKeyDown(KEY_RIGHT)) {
        moveX += player->speed;
        player->facing = 1;
    }
    if (IsKeyDown(KEY_LEFT)) {
        moveX -= player->speed;
        player->facing = -1;
    }

    // Yeni konumda çarpışma yoksa yatay pozisyonu güncelle
    float nextX = player->position.x + moveX;
    if (!IsCollidingWithWall(nextX, player->position.y, PLAYER_WIDTH, PLAYER_HEIGHT)) {
        player->position.x = nextX;
    }

    // Zıplama kontrolü (maks. 2 zıplama hakkı)
    if (IsKeyPressed(KEY_UP) && player->jumpCount < 2) {
        double now = GetTime();
        float jumpForce = player->jumpStrength;

        if (now - lastJumpTime < 0.3) {
            jumpForce *= 1.5f; // Hızlı çift zıplama ise daha güçlü zıplat
        }

        PlayJumpSound();
        player->velocity.y = -jumpForce;
        player->isOnGround = false;
        lastJumpTime = now;
        player->jumpCount++;
    }

    player->velocity.y += gravity; // Yerçekimi uygula

    // Dikey çarpışma kontrolü
    float nextY = player->position.y + player->velocity.y;

    if (!IsCollidingWithWall(player->position.x, nextY, PLAYER_WIDTH, PLAYER_HEIGHT)) {
        player->position.y = nextY;
        player->isOnGround = false;
    }
    else {
        // Yukarı çarptıysa kırılabilir blok kontrolü
        if (player->velocity.y < 0) {
            int tileY = (int)((player->position.y - 10) / TILE_SIZE); // Kafasının üstü
            int centerTileX = (int)((player->position.x + PLAYER_WIDTH / 2) / TILE_SIZE); // Ortası

            char tile = GetTileAt(centerTileX, tileY);
            if (tile == 'X') {
                SetTileAt(centerTileX, tileY, ' '); // Blok kır
                AddScore(100);
                ShowFloatingScore(100);
            }
        }

        // Aşağı çarptıysa yere basmış demektir
        if (player->velocity.y > 0) {
            player->isOnGround = true;
            player->jumpCount = 0; // Zıplama hakkı sıfırlanır
        }

        player->velocity.y = 0; // Çarptığı için dikey hızı sıfırla
    }
}

void DamagePlayer(Player* player) {
    if (player->lives > 0) {
        player->lives--;       // Can azalt
       // PlayDeathSound();      // Ölüm sesi çal

        if (player->lives <= 0) {
            gameState = STATE_GAME_OVER; // Oyunu bitir
        }
    }
}
