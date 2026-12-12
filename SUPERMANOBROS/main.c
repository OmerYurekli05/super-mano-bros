#include "raylib.h"              // Raylib kütüphanesi (grafik, input vs.)
#include "level.h"               // Harita işlemleri
#include "camera.h"              // Kamera fonksiyonları
#include "ui.h"                  // Menü, skor, bilgi ekranı
#include "player.h"              // Oyuncu yapısı ve güncelleme
#include "anim.h"                // Oyuncu sprite animasyonları
#include "enemy.h"               // Düşman yapısı ve davranışı
#include "audio.h"               // Ses efektleri ve müzik
#include "coin.h"                // Coin toplama sistemi
#include "score.h"               // Skor sistemi
#include "save.h"                // İsim girme ve skor kaydı
#include "fireball.h"            // Ateş topları
#include <stdio.h>
#include <stdbool.h>             // bool, true, false gibi boolean yapıları kullanmak için gerekli MUTE da kullandık

Camera2D camera;                 // Kamera tanımı

// Tüm unload işlemlerini merkezi olarak yap
void UnloadAllAssets() {
    UnloadAudio();            // Sesleri boşalt
    UnloadEnemyTextures();    // Düşman sprite'larını boşalt
    UnloadPlayerSprites();    // Oyuncu sprite'larını boşalt
    UnloadFireball();         // Fireball sprite'ı boşalt
    UnloadCoinTexture();      // Coin sprite'ı boşalt
    UnloadLevelTextures();    // Harita görsellerini boşalt
    UnloadHeartImage();       // Kalp sprite'ını boşalt
    UnloadMenuBackground();   // Menü görselini boşalt
    UnloadAskMenuBackground();
    UnloadGameOverBackground();
    UnloadFinishBackground();
}

const char* levels[] = {        // Harita dosyaları
    "maps/level1.txt",
    "maps/level2.txt",
    "maps/level3.txt",
    "maps/level4.txt",
    "maps/level5.txt",
    "maps/level6.txt",
};

int selectedLevel = 0;          // Seçilen seviye (başlangıç: 0)
Enemy enemies[MAX_ENEMIES];     // Düşman dizisi
bool isMuted = false;           // M tuşu ile ses aç/kapat kontrolü


int main() {
    InitWindow(1920, 1080, "Super Mano Bros"); // Pencere oluştur
    SetTargetFPS(60);                           // FPS sabitle
    InitCamera(&camera);                        // Kamera ayarları
    InitAudio();                                // Ses sistemi başlat
    InitScore();                                // Skoru sıfırla
    InitFireballs();                            // Ateş toplarını başlat
    InitEnemies(enemies, MAX_ENEMIES);          // Düşman dizisini temizle
    InitLevelSelect();                          // Level görsellerini yükle
    LoadHeartImage();                           // Kalp görseli
    LoadFireball();                             // Ateş sprite
    LoadPlayerSprites();                        // Oyuncu sprite'ları
    LoadEnemyTextures();                        // Düşman sprite'ları
    LoadCoinTexture();                          // Coin sprite
    LoadLevelTextures();                        // Blok görselleri
    LoadMenuBackground();                       // Menu görseli
    LoadAskMenuBackground();                    // Isim alma görseli
    LoadGameOverBackground();                   // Gameover görseli
    LoadFinishBackground();                     // Finish görseli

    Player player = CreatePlayer((Vector2) { 100, 300 }); // Oyuncu oluştur
    const float gravity = 0.5f;                          // Yerçekimi sabiti

    while (!WindowShouldClose()) {                      // Oyun ana döngüsü

        if (gameState != STATE_ASKNAME) {            // Ses kapatma ve tam ekran geçişi kontrolü =// Sadece isim yazma ekranı dışındaki durumlarda bu kısım aktif olsun

            if (IsKeyPressed(KEY_M)) {                             // M tuşuna basıldığında sesi aç/kapat
                isMuted = !isMuted;                                // Ses durumu tersine çevrilir
                SetMasterVolume(isMuted ? 0.0f : 1.0f);            // Ses kapalıysa 0, açık ise 1 yapılır
            }

            if (IsKeyPressed(KEY_F)) {                                // F tuşuna basıldığında tam ekran moduna geç
                ToggleFullscreen();                                // Ekranı tam ekran moduna al ya da geri döndür
            }
        }



        if (gameState == STATE_MENU && IsKeyPressed(KEY_ENTER)) {
            gameState = STATE_LEVEL_SELECT;  // ENTER ile seviye seçimine geç
        }

        if (gameState == STATE_LEVEL_SELECT) {
            UpdateLevelSelect();

            if (IsKeyPressed(KEY_SPACE) && selectedLevel < LEVEL_COUNT) {
                gameState = STATE_PLAYING;
                LoadLevel(levels[selectedLevel]);       // Haritayı yükle
                LoadCoinsFromMap(levels[selectedLevel], 40); // Coinleri yükle
                InitEnemies(enemies, MAX_ENEMIES);      // Düşmanları sıfırla
                CreateEnemiesFromMap(levels[selectedLevel], enemies, MAX_ENEMIES); // Haritadan düşmanları oku
                player.position = (Vector2){ 100, 300 }; // Oyuncuyu başa al
                player.velocity = (Vector2){ 0, 0 };
                player.jumpCount = 0 ;
            }
        }

        if (gameState == STATE_PLAYING || gameState == STATE_MENU || gameState == STATE_LEVEL_SELECT) {
            UpdateMainMusic();                          // Müzik devam etsin
        }

        if ((gameState == STATE_GAME_OVER || gameState == STATE_GAME_FINISHED) && IsKeyPressed(KEY_R)) {
            gameState = STATE_LEVEL_SELECT;             // Yeniden başlat
            player.lives = 4;
        }

        if (gameState == STATE_PLAYING) {
            UpdateGCamera(&camera, player.position);    // Kamera takip
            UpdatePlayer(&player, gravity);             // Oyuncuyu güncelle

            Rectangle finishArea = GetFinishArea();     // Bitiş alanı
            Rectangle playerRect = { player.position.x, player.position.y, TILE_SIZE, TILE_SIZE };
            Rectangle pipeRect = GetPipeRect();         // Giriş borusu
            Rectangle exitPipeRect = GetExitPipeRect(); // Çıkış borusu

            if (CheckCollisionRecs(playerRect, pipeRect) && IsKeyPressed(KEY_DOWN) && player.isOnGround) {
                player.position = (Vector2){ exitPipeRect.x, exitPipeRect.y - TILE_SIZE }; // Borudan çıkış
            }
            if (CheckCollisionRecs(finishArea, playerRect)) {
                gameState = STATE_GAME_FINISHED;         // Seviye bitti
            }

            UpdateFloatingScore();                      // Uçan skor süresi
            CheckCoinCollisions(player);                // Coin toplama kontrolü
            UpdateAnimation(&player);                   // Animasyon güncelle

            if (IsKeyPressed(KEY_LEFT_SHIFT)) {
                //int direction = (IsKeyDown(KEY_LEFT)) ? -1 : 1;
                PlayFireSound();
                ShootFireball(player.position, player.facing); // Ateş et
            }

            UpdateFireballs();                          // Ateş toplarını hareket ettir
            for (int i = 0; i < MAX_FIREBALLS; i++) { // Tüm ateş toplarını dolaş
                if (fireballs[i].active) { // Sadece aktif olanlar kontrol edilir
                    for (int j = 0; j < MAX_ENEMIES; j++) { // Tüm düşmanları dolaş
                        if (enemies[j].active) { // Aktif düşman varsa kontrol et
                            Rectangle fireRect = { fireballs[i].position.x, fireballs[i].position.y, 20, 20 }; // Merminin alanı
                            Rectangle enemyRect = { enemies[j].position.x, enemies[j].position.y, TILE_SIZE, TILE_SIZE }; // Düşmanın alanı
                            if (CheckCollisionRecs(fireRect, enemyRect)) { // Çarpışma olduysa
                                fireballs[i].active = false; // Mermiyi yok et
                                enemies[j].active = false; // Düşmanı öldür
                                AddScore(100); // Skora 100 ekle
                                ShowFloatingScore(100); // Uçan skor göster
                            }
                        }
                    }
                }
            }

            UpdateEnemies(enemies, MAX_ENEMIES);         // Düşman hareketi
            for (int i = 0; i < MAX_ENEMIES; i++) { // Tüm düşmanları dolaş
                if (enemies[i].active && CheckEnemyCollision(player, enemies[i])) { // Aktif ve oyuncuyla çarpışan düşman varsa
                    if (player.velocity.y > 0 && player.position.y + 40 <= enemies[i].position.y + 10) { // Üstüne bastıysa
                        enemies[i].active = false; // Düşmanı yok et
                        player.velocity.y = -player.jumpStrength * 0.6f; // Zıplama efekti ver
                        AddScore(100); // Skora 100 ekle
                        ShowFloatingScore(100); // Uçan skor göster
                    }
                    else { // Yan veya alttan çarptıysa hasar alır
                        static float lastDamageTime = 0; // Hasar bekleme süresi (invincibility)
                        float now = GetTime(); // Anlık zamanı al
                        if (now - lastDamageTime > 1.0f) { // 1 saniyeden uzun geçtiyse tekrar hasar alabilir
                            player.lives--; // Can azalt
                            lastDamageTime = now; // Son hasar zamanını güncelle
                            if (player.lives <= 0) { // Can biterse
                                PlayDeathSound(); // Ölüm sesi çal
                                gameState = STATE_GAME_OVER; // Oyunu bitir
                                PlayGOverSound(); // Game Over müziği çal
                            }
                        }
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(WHITE);                         // Arka plan temizle

        if (gameState == STATE_ASKNAME) {
            AskPlayerName();                           // İsim girişi
            DrawTopScores();                           //En Yüksek 5 Skor
        }
        else if (gameState == STATE_MENU) {
            DrawMenu();                            // MENU
        }
        else if (gameState == STATE_LEVEL_SELECT) {
            DrawLevelSelectGrid();    // 3x3 görsel seçim ekranını çiz           
        }



        else if (gameState == STATE_PLAYING) {
            BeginMode2D(camera);                        // Kamera aç
            DrawLevel();                                // Haritayı çiz
            DrawCoins();                                // Coinleri çiz
            DrawFloatingScore(player);                  // Skor efekti
            DrawEnemies(enemies, MAX_ENEMIES);          // Düşmanları çiz
            DrawAnimatedPlayer(player);                 // Oyuncuyu sprite ile çiz
            DrawFireballs();                            // Ateş toplarını çiz
            EndMode2D();                                // Kamera kapat
            DrawInGameInfo(player);                     // UI üst yazılar
            DrawScore();                                // Skor yazısı

        }
        else if (gameState == STATE_GAME_OVER) {
            DrawGameOver();                             // Game over ekranı
        }
        else if (gameState == STATE_GAME_FINISHED) {
            int collected = GetCollectedCoinCount();
            DrawGameFinishedScreen(collected, coinCount); // Seviye bitti ekranı
        }
        if (gameState != STATE_ASKNAME) {
            DrawText("MUTE: M", 1700, 1000, 30, isMuted ? RED : DARKGRAY); // Sağ alta “MUTE: M” yazısı koyar, ses kapalıysa kırmızı renkte gösterilir
            DrawText("FULL SCREEN: F", 30, 1000, 30, RED); // Sol alt köşeye yazı koyar FULL SCREEN :
            DrawText(TextFormat("FPS: %d", GetFPS()), 1700, 20, 25, DARKGREEN);  // FPS sayacı (sağ üst köşe)
        }

        EndDrawing();                                   // Çizimi bitir
    }

    SaveScoreIfNeeded();                                // Skor kaydı
    UnloadAllAssets();                                  // Tüm unload işlemlerini merkezi olarak yapar
    CloseWindow();                                      // Pencereyi kapat
    return 0;
}