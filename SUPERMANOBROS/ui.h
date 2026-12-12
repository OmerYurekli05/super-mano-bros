#ifndef UI_H
#define UI_H
#include "player.h"

typedef enum {
    STATE_ASKNAME,          // Isim alma menüsü
    STATE_MENU,              // Ana menü
    STATE_LEVEL_SELECT,      // Seviye seçimi
    STATE_PLAYING,           // Oyun oynanıyor
    STATE_GAME_OVER,         // Oyun bitti (kaybettin)
    STATE_GAME_FINISHED     // Oyun bitti (kazandın)
} GameState;

extern GameState gameState;        // Oyun durumu
extern const char* levels[];       // Harita dosya adları
extern int selectedLevel;          // Seçilen seviye

void DrawMenu();                   // Ana menüyü çizer
void DrawGameOver();               // Game Over ekranını çizer
void DrawInGameInfo(Player player); // Oyun içi bilgi çubuğunu çizer
void LoadHeartImage();            // Can görselini yükler
void DrawLives(int lives);        // Can sayısını çizer
void DrawGameFinishedScreen(int collected, int total); // Oyun bitiş ekranı
void ShowFloatingScore(int amount); // Uçan skor gösterir
void UpdateFloatingScore();       // Uçan skoru günceller
void DrawFloatingScore(Player player); // Uçan skoru çizer
void UnloadHeartImage();            // Bu modüle ait dosyaları bellekten siler.
void LoadMenuBackground();          //Menü görselini yükler
void UnloadMenuBackground();         // Bu modüle ait dosyaları bellekten siler.
void LoadGameOverBackground();       //Gameover görselini yükler
void UnloadGameOverBackground();     // Bu modüle ait dosyaları bellekten siler.
void LoadFinishBackground();        //Finish görselini yükler
void UnloadGameOverBackground();       // Bu modüle ait dosyaları bellekten siler.
void InitLevelSelect();  // Seçim ekranı için başlangıç ayarları
void UpdateLevelSelect(); // Seçim ekranı girişlerini işler
void DrawLevelSelectGrid(); // 3x3 grid ekranını çizer
void UnloadFinishBackground();       // Finish görselini boşaltır

#endif
