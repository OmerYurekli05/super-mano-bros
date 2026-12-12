#ifndef SAVE_H
#define SAVE_H

#include "raylib.h"     // Yazı girişi ve çizim için
#include <stdbool.h>    // bool tipi için

extern char playerName[32]; // Oyuncu adı
extern bool nameEntered;    // Ad girişi tamamlandı mı

void AskPlayerName();                            // Oyuncudan ad girişi alır
void SaveScoreToFile(const char* name, int score); // Skoru dosyaya kaydeder
void SaveScoreIfNeeded();                        // Skoru kayıt şartına göre kaydeder
void LoadAskMenuBackground();            // Isim menusunun görselini yükler
void UnloadAskMenuBackground();          // Bu modüle ait dosyaları bellekten siler.
#endif
