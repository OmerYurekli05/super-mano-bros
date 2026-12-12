#include "audio.h"
#include "raylib.h"

static Sound sndJump;     // Zıplama sesi
static Sound sndCoin;     // Coin alma sesi
static Sound sndDeath;    // Ölme sesi
static Sound sndsgo;      // Game over sesi
static Sound sndfire;     // Ateş sesi

static Music mainMusic;   // Ana oyun müziği

void InitAudio() {
    InitAudioDevice(); // Ses sistemi başlatılır

    sndJump = LoadSound("assets/sounds/jump.mp3");
    SetSoundVolume(sndJump, 0.5); // Zıplama sesi daha kısık
    sndCoin = LoadSound("assets/sounds/coin.mp3");
    SetSoundVolume(sndCoin, 0.5); // Coin sesi daha kısık
    sndDeath = LoadSound("assets/sounds/death.mp3");
    sndfire = LoadSound("assets/sounds/fireball.mp3");
    sndsgo = LoadSound("assets/sounds/stategameover.mp3");

    mainMusic = LoadMusicStream("assets/sounds/main.mp3"); // Arkaplan müziği
    PlayMusicStream(mainMusic); // Müziği başlat
}

void UpdateMainMusic() {
    UpdateMusicStream(mainMusic); // Müziği güncel tut

    if (!IsMusicStreamPlaying(mainMusic)) {
        PlayMusicStream(mainMusic); // Biterse tekrar başlat
    }
}

// Efekt seslerini oynatır
void PlayJumpSound() { PlaySound(sndJump); }
void PlayCoinSound() { PlaySound(sndCoin); }
void PlayDeathSound() { PlaySound(sndDeath); }
void PlayGOverSound() { PlaySound(sndsgo); }
void PlayFireSound() { PlaySound(sndfire); }

void UnloadAudio() { 
    UnloadSound(sndJump);
    UnloadSound(sndCoin);
    UnloadSound(sndDeath);
    UnloadSound(sndsgo);
    UnloadSound(sndfire);
    UnloadMusicStream(mainMusic);
    CloseAudioDevice();
}// Bu modüle ait dosyaları bellekten siler.

