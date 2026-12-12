#include "score.h"
#include "save.h"
#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "ui.h"

char playerName[32] = "";      // Oyuncu adı
bool nameEntered = false;      // Ad girildi mi?
Texture2D askmenuBackground;   // Askmenu görseli
void AskPlayerName() {
    if (!nameEntered) {
        int key = GetCharPressed(); // Basılan tuşu al

        while (key > 0) { // Tuş varsa işle
            if ((key >= 32) && (key <= 125) && (strlen(playerName) < 31)) {
                int len = strlen(playerName);
                playerName[len] = (char)key;
                playerName[len + 1] = '\0'; // Karakteri stringe ekle
            }
            key = GetCharPressed(); // Sonraki karakteri al
        }

        if (IsKeyPressed(KEY_BACKSPACE) && strlen(playerName) > 0) {
            playerName[strlen(playerName) - 1] = '\0'; // Son karakteri sil
        }

        if (IsKeyPressed(KEY_ENTER) && strlen(playerName) > 0) {
            nameEntered = true;            // Giriş tamamlandı
            gameState = STATE_MENU;   // ANA MENÜ ekranına geç
        }
        DrawTexture(askmenuBackground, 0, 150, WHITE);
        DrawText("Lütfen isminizi giriniz ve ENTER'a basiniz:", 150, 420, 80, BLACK);  // İsim isteme mesajı
        DrawText(playerName, 600, 540, 60, BLACK);                // Yazılan ismi göster
    }
   
}

void SaveScoreToFile(const char* name, int score) {
    FILE* file = fopen("scores.txt", "a"); // Skor dosyasını ekleme modunda aç
    if (file == NULL) {
        TraceLog(LOG_ERROR, "scores.txt acilamadi, yazilamiyor!");
        return;
    }

    fprintf(file, "%s %d\n", name, score); // İsmi ve skoru dosyaya yaz
    fclose(file);
}

void SaveScoreIfNeeded() {
    static bool saved = false; // Sadece bir kere kayıt yapılır

    if (!saved && nameEntered) {
        SaveScoreToFile(playerName, GetScore()); // Skoru kaydet
        saved = true; // Bir daha kaydetme
    }
}
void LoadAskMenuBackground() {
    askmenuBackground = LoadTexture("assets/menu_bg5.png"); //Ask menu ekranı görseli
}

void UnloadAskMenuBackground() {
    UnloadTexture(askmenuBackground); // Bu modüle ait dosyaları bellekten siler.
}