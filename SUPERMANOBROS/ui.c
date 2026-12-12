#define _CRT_SECURE_NO_WARNINGS
#include "raylib.h"
#include "ui.h"
#include "player.h"
#include "score.h"
#include <stdio.h>
#include "level.h"


extern Player player;          // Global oyuncu değişkeni ??
Texture2D heartTex;            // Can görseli
Texture2D menuBackground;      // Menu görseli
Texture2D finish2;      // Menu görseli
Texture2D gameover;      // Menu görseli

static int selectedGridX = 0;    // Seçili kutunun X (sütun) pozisyonu
static int selectedGridY = 0;    // Seçili kutunun Y (satır) pozisyonu
Texture2D levelImages[9];       // Her bir seviye için görsel dizisi

GameState gameState = STATE_ASKNAME; // Oyun başlangıcında ad sorma ekranı

// Seviye görsellerini belleğe yükler
void InitLevelSelect() {
    for (int i = 0; i < 9; i++) {
        char path[64];
        sprintf(path, "assets/levels/level%d.png", i + 1);  // Görsel yolu oluştur (örneğin: level1.png)
        levelImages[i] = LoadTexture(path);                 // Görseli yükle ve diziye ata
    }
}

// Klavye ok tuşlarıyla 3x3 ızgara içinde seçim yapmayı sağlar
void UpdateLevelSelect() {
    if (IsKeyPressed(KEY_RIGHT) && selectedGridX < 2) selectedGridX++; // Sağa hareket
    if (IsKeyPressed(KEY_LEFT) && selectedGridX > 0) selectedGridX--;  // Sola hareket
    if (IsKeyPressed(KEY_DOWN) && selectedGridY < 2) selectedGridY++;  // Aşağı hareket
    if (IsKeyPressed(KEY_UP) && selectedGridY > 0) selectedGridY--;    // Yukarı hareket

    selectedLevel = selectedGridY * 3 + selectedGridX; // Seçili kutudan index hesapla (0–8)
}

// Seviye seçim ekranındaki 3x3 kutuları çizer
void DrawLevelSelectGrid() {
    DrawText("SELECT LEVEL", 790, 10, 40, DARKBLUE); // Başlık yazısı

    int boxSize = 250;        // Her bir görsel kutusunun boyutu
    int spacing = 280;        // Kutular arası boşluk
    int gridCols = 3;         // 3 sütun
    int gridRows = 3;         // 3 satır

    // Izgaranın ekranda ortalanması için başlangıç noktası
    int totalWidth = (gridCols - 1) * spacing + boxSize;
    int startX = GetScreenWidth() / 2 - totalWidth / 2 - 10;
    int startY = 150;

    for (int row = 0; row < gridRows; row++) {
        for (int col = 0; col < gridCols; col++) {
            int index = row * gridCols + col;                // Şu anki hücrenin dizideki indexi
            int x = startX + col * spacing;                  // X pozisyonu
            int y = startY + row * spacing;                  // Y pozisyonu

            // Görseli kutuya uygun şekilde ölçekleyerek çiz
            float scale = (float)boxSize / levelImages[index].width;
            DrawTextureEx(levelImages[index], (Vector2) { x, y }, 0, scale, WHITE);

            // Seçili kutuyu kırmızı çerçeveyle vurgula
            if (row == selectedGridY && col == selectedGridX && index < LEVEL_COUNT) {
                DrawRectangleLinesEx((Rectangle) { x - 4, y - 4, 250 + 8, 250 + 8 }, 5, RED);
            }

            // Eğer henüz açılmamış (kilitli) bir seviye varsa, üzerine LOCKED yaz
            if (index >= LEVEL_COUNT) {
                DrawRectangle(x, y, boxSize, boxSize, RED);                              // Kırmızı kutu
                DrawText("LOCKED", x + 40, y + boxSize / 5 - 5, 40, BLACK);              // "LOCKED" yazısı
            }
        }
    }

    // Bilgilendirici alt yazılar
    DrawText("Press SPACE to start", 790, 980, 30, DARKGRAY);
    DrawText(TextFormat("Selected: level%d", selectedLevel + 1), 800, 110, 30, BLACK); // Seçili seviye gösterimi
}


void UnloadLevelImages() {
    for (int i = 0; i < 9; i++) {
        UnloadTexture(levelImages[i]);
    }
}

void DrawMenu() {
    ClearBackground((Color) { 30, 40, 80, 255 }); // Daha açık gece mavisi
    DrawTexture(menuBackground, 0, 0, WHITE);

   // DrawText("SUPER MANO BROS", 550, 420, 80, DARKBLUE);                    // Başlık
    DrawText("LEVEL SECMEK icin ENTER basin", 450, 1020, 60, WHITE);         // Talimat
   

}

void DrawGameOver() {
    DrawTexture(gameover, 0, 0, WHITE);
    ClearBackground(BLACK);
    //DrawText("GAME OVER", 680, 520, 80, RED);
    char scoreText[50];
    sprintf(scoreText, "Skor: %d", GetScore());         // Skoru stringe çevir
    DrawText(scoreText, 850, 100, 40, BLUE);
    DrawText("R tusu ile yeniden baslat", 680, 550, 40, WHITE);
}

void DrawInGameInfo(Player player) {
    DrawText("Super Mano Bros RUN!", 10, 10, 20, DARKGRAY); // Sabit üst yazı
    DrawLives(player.lives);                                // Canları göster
}

void DrawLives(int lives) {
    for (int i = 0; i < lives; i++) { // Can sayısı kadar kalp çiz
        DrawTexture(heartTex, 750 + i * 50, 10, WHITE);
    }
}

void LoadHeartImage() {
    heartTex = LoadTexture("assets/heart.png"); // Kalp görselini yükle
}

void DrawGameFinishedScreen(int collected, int total) {
    DrawTexture(finish2, 120, 40, WHITE);
    DrawText("TEBRIKLER!                SEVIYE BITTI", 200, 520, 80, DARKGREEN);

    char scoreText[50];
    sprintf(scoreText, "Skor: %d", GetScore());   // Final skoru
    DrawText(scoreText, 770, 30, 80, RED);

    DrawText("Devam etmek icin R'ye basiniz", 650, 1000, 40, BLACK);
}

// === Uçan skor efektleri ===
static float scoreTimer = 0; // Etkinse > 0
static int scoreAmount = 0;  // Gösterilecek skor

void ShowFloatingScore(int amount) {
    scoreAmount = amount;
    scoreTimer = 1.0f; // 1 saniye göster
}

void UpdateFloatingScore() {
    if (scoreTimer > 0) {
        scoreTimer -= GetFrameTime(); // Zamanı azalt
    }
}

void DrawFloatingScore(Player player) {
    if (scoreTimer > 0) {
        int yOffset = (int)((3.0f - scoreTimer) * 30); // Yavaş yavaş yukarı çık

        DrawText(TextFormat("+%d", scoreAmount),
            player.position.x,
            player.position.y - 40 - yOffset, // Oyuncunun üstünden çıkmaya başla
            24,
            RED);
    }
}
void UnloadHeartImage() {
    UnloadTexture(heartTex);
}// Bu modüle ait dosyaları bellekten siler.

void LoadMenuBackground() {
    menuBackground = LoadTexture("assets/menu_bg3.png");
}

void UnloadMenuBackground() {
    UnloadTexture(menuBackground); // Bu modüle ait dosyaları bellekten siler.
}
void LoadGameOverBackground() {
    gameover = LoadTexture("assets/gameover.png");
}

void UnloadGameOverBackground() {
    UnloadTexture(gameover); // Bu modüle ait dosyaları bellekten siler.
}
void LoadFinishBackground() {
    finish2 = LoadTexture("assets/finish2.png");
}

void UnloadFinishBackground() {
    UnloadTexture(finish2); // Bu modüle ait dosyaları bellekten siler.
}