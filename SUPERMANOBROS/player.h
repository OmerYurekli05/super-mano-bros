#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

typedef enum PlayerState {
    STATE_IDLE,     // Boşta duruyor
    STATE_RUNNING,  // Koşuyor
    STATE_JUMPING   // Zıplıyor
} PlayerState;

typedef struct Player {
    Vector2 position;     // Oyuncunun konumu
    Vector2 velocity;     // Hareket hızı
    float speed;          // Yatay hareket hızı
    float jumpStrength;   // Zıplama kuvveti
    bool isOnGround;      // Yerde mi?
    int jumpCount;        // Zıplama sayısı
    int lives;            // Can sayısı
    int facing;           // Yön (−1 sol, +1 sağ)
    bool isJumping;       // Zıplama durumu
    PlayerState state;    // Animasyon durumu
} Player;

Player CreatePlayer(Vector2 position);                 // Oyuncuyu oluşturur
void UpdatePlayer(Player* player, float gravity);      // Oyuncuyu günceller
void DamagePlayer(Player* player);                     // Oyuncuya hasar verir

#endif
