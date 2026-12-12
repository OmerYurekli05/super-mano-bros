#define _CRT_SECURE_NO_WARNINGS
#include "score.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>  // atoi için GEREKLİ

static int score = 0; // Skor değeri (sadece bu dosyada geçerli)

void InitScore() {
    score = 0; // Skoru sıfırla
}

void AddScore(int amount) {
    score += amount; // Skora puan ekle
}

void DrawScore() {
    DrawText(TextFormat("Score: %d", score), 30, 30, 30, DARKGREEN); // Skoru ekrana yaz
}

int GetScore() {
    return score; // Mevcut skoru döndür
}

// scores.txt içinden en yüksek 5 skoru okuyup yazdırır

void DrawTopScores() {
    FILE* file = fopen("scores.txt", "r");
    if (!file) return;

    typedef struct {
        char name[64];  // Daha uzun isimler için
        int score;
    } ScoreEntry;

    ScoreEntry entries[100] = { 0 };///////DIKKKAT 100 KAYITLI SKORDAN SONRASI TUTULMUYOR RAM ICIN
    int count = 0;

    char line[128];
    while (fgets(line, sizeof(line), file) && count < 100) {
        // Satırın sonundaki newline karakterini sil
        line[strcspn(line, "\n")] = 0;

        int score = 0;
        char name[64] = "";

        // Satırın sonundaki sayıyı skora ata, gerisini name'e
        char* lastSpace = strrchr(line, ' ');
        if (lastSpace) {
            *lastSpace = '\0'; // Skorla ismi ayırmak için boşluğu kapat
            score = atoi(lastSpace + 1); // Sayıyı al
            strncpy(name, line, sizeof(name) - 1);
            name[sizeof(name) - 1] = '\0';

            if (score <= 10000) {
                strcpy(entries[count].name, name);
                entries[count].score = score;
                count++;
            }
        }
    }

    fclose(file);

    // Skorları sırala (büyükten küçüğe)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (entries[j].score < entries[j + 1].score) {
                ScoreEntry temp = entries[j];
                entries[j] = entries[j + 1];
                entries[j + 1] = temp;
            }
        }
    }

    // Ekrana yaz
    int x = 870;
    int y = 30;
    DrawText("High Scores:", x, y, 24, DARKBLUE);

    for (int i = 0; i < count && i < 5; i++) {
        char display[128];
        sprintf(display, "%d. %s - %d", i + 1, entries[i].name, entries[i].score);
        DrawText(display, x, y + 40 + i * 30, 20, BLACK);
    }
}