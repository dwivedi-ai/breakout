#include "audio.h"
#include <raylib.h>

static Sound paddleHit;
static Sound brickBreak;
static Sound wallBounce;
static Sound lifeLost;
static Sound gameover;
static Sound gamewon;
static Sound menuSelect;
static Music menuMusic;
static Music gameMusic;

void InitAudio(void) {
    InitAudioDevice();
    
    paddleHit = LoadSound("assets/sounds/paddlehit.wav");
    brickBreak = LoadSound("assets/sounds/brickbreak.wav");
    lifeLost = LoadSound("assets/sounds/lifelost.wav");
    gameover = LoadSound("assets/sounds/gameover.wav");
    gamewon = LoadSound("assets/sounds/gamewon.wav");
    menuSelect = LoadSound("assets/sounds/menuselect.wav");
    menuMusic = LoadMusicStream("assets/music/mainmenu.wav");
    gameMusic = LoadMusicStream("assets/music/gameplay.wav");
    // SetSoundVolume(menuSelect, 0.2f);
    SetMusicVolume(menuMusic, 0.3f);
    SetMusicVolume(gameMusic, 0.3f);
}

void UnloadAudio(void) {
    UnloadSound(paddleHit);
    UnloadSound(brickBreak);
    UnloadSound(wallBounce);
    UnloadSound(lifeLost);
    UnloadSound(gameover);
    UnloadSound(gamewon);
    UnloadSound(menuSelect);
    UnloadMusicStream(menuMusic);
    UnloadMusicStream(gameMusic);
    CloseAudioDevice();
}

void PlayPaddleHitSound(void) {
    PlaySound(paddleHit);
}

void PlayBrickBreakSound(void) {
    PlaySound(brickBreak);
}

void PlayWallBounceSound(void) {
    PlaySound(wallBounce);
}

void PlayLifeLostSound(void) {
    PlaySound(lifeLost);
}

void PlayGameOverSound(void) {
    PlaySound(gameover);
}
void PlayGameWonSound(void) {
    PlaySound(gamewon);
}

void PlayMenuSelectSound(void) {
    PlaySound(menuSelect);
}

void PlayMenuMusic(void) {
    StopMusicStream(gameMusic);
    if (!IsMusicStreamPlaying(menuMusic)) {
        PlayMusicStream(menuMusic);
    }
}

void PlayGameMusic(void) {
    StopMusicStream(menuMusic);
    if (!IsMusicStreamPlaying(gameMusic)) {
        PlayMusicStream(gameMusic);
    }
}

void StopAllMusic(void) {
    StopMusicStream(menuMusic);
    StopMusicStream(gameMusic);
}

Music GetCurrentMusic(void) {
    if (IsMusicStreamPlaying(menuMusic)) return menuMusic;
    if (IsMusicStreamPlaying(gameMusic)) return gameMusic;
    return menuMusic;
}
