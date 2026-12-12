#include "camera.h"

void InitCamera(Camera2D* camera) {
    camera->offset = (Vector2){ 1920 / 2.0f, 1080 / 2.0f }; // Kamera ekranın ortasına odaklı
    camera->target = (Vector2){ 0, 0 };                     // Takip edilecek hedef (oyuncu)
    camera->rotation = 0.0f;                                // Kamera döndürülmüyor
    camera->zoom = 1.2f;                                    // Yakınlaştırma düzeyi
}

void UpdateGCamera(Camera2D* camera, Vector2 playerPos) {
    camera->target.x = playerPos.x + 100; // Oyuncunun biraz önünü göster
    camera->target.y = 450;               // Y sabit, dikeyde kamera kaymaz
}
