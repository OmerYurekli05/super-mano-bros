#include "anim.h"

// Sprite görselleri
static Texture2D texIdle;      // Sağ yön idle
static Texture2D texIdle2;     // Sol yön idle
static Texture2D texRun1;      // Sağ yön koşma 1
static Texture2D texRun2;      // Sağ yön koşma 2
static Texture2D texRun3;      // Sol yön koşma 1
static Texture2D texRun4;      // Sol yön koşma 2
static Texture2D texJump;      // Sağ yön zıplama
static Texture2D texJump2;     // Sol yön zıplama

static int runFrame = 0;       // Koşma animasyon çerçevesi (sprite değişimi)
static int frameCounter = 0;   // Kaç frame geçtiğini sayar

void LoadPlayerSprites(void) {
    texIdle = LoadTexture("assets/mario_idle.png");
    texIdle2 = LoadTexture("assets/mario_idle2.png");
    texRun1 = LoadTexture("assets/mario_run1.png");
    texRun2 = LoadTexture("assets/mario_run2.png");
    texRun3 = LoadTexture("assets/mario_run3.png");
    texRun4 = LoadTexture("assets/mario_run4.png");
    texJump = LoadTexture("assets/mario_jump.png");
    texJump2 = LoadTexture("assets/mario_jump2.png");
}

void UpdateAnimation(Player* player) {
    // Şu an animasyon durumu dışarıdan kontrol edilmiyor
    // Gerekirse player->state üzerinden yapılabilir
}

void DrawAnimatedPlayer(Player player) {
    Texture2D current = texIdle; // Başlangıç olarak sağ yön idle sprite'ı

    // Sağ yön tuşuna basılıysa koşma animasyonu oynat
    if (IsKeyDown(KEY_RIGHT)) {
        frameCounter++; // Frame sayısını artır
        if (frameCounter >= 10) { // 10 frame'de bir sprite değiştir
            runFrame = !runFrame;
            frameCounter = 0;
        }
        current = runFrame ? texRun1 : texRun2; // Sırayla koşma sprite'ları
    }
    // Sol yön tuşuna basılıysa koşma animasyonu oynat (sol)
    else if (IsKeyDown(KEY_LEFT)) {
        frameCounter++;
        if (frameCounter >= 10) {
            runFrame = !runFrame;
            frameCounter = 0;
        }
        current = runFrame ? texRun3 : texRun4;
    }
    // Yön tuşuna basılmıyorsa idle sprite göster
    else {
        current = (player.facing == -1) ? texIdle2 : texIdle; // Bakış yönüne göre seç
    }

    // Havadaysa zıplama sprite göster
    if (!player.isOnGround) {
        current = (player.facing == -1) ? texJump2 : texJump;
    }

    DrawTexture(current, player.position.x, player.position.y, WHITE); // Sprite'ı ekrana çiz
}

void UnloadPlayerSprites() {
    UnloadTexture(texIdle);
    UnloadTexture(texIdle2);
    UnloadTexture(texRun1);
    UnloadTexture(texRun2);
    UnloadTexture(texRun3);
    UnloadTexture(texRun4);
    UnloadTexture(texJump);
    UnloadTexture(texJump2);
}// Bu modüle ait dosyaları bellekten siler.