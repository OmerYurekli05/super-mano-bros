#ifndef CAMERA_H
#define CAMERA_H

#include "raylib.h"

void InitCamera(Camera2D* camera);              // Kamerayı başlatır
void UpdateGCamera(Camera2D* camera, Vector2 playerPos); // Kamerayı oyuncuya göre günceller

#endif
