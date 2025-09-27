#ifndef AUDIO_H_
#define AUDIO_H_

#include <raylib.h>

void InitAudio(void);
void UnloadAudio(void);
void PlayPaddleHitSound(void);
void PlayBrickBreakSound(void);
void PlayWallBounceSound(void);
void PlayLifeLostSound(void);
void PlayGameOverSound(void);
void PlayGameWonSound(void);
void PlayMenuSelectSound(void);
void PlayMenuMusic(void);
void PlayGameMusic(void);
void StopAllMusic(void);
Music GetCurrentMusic(void);

#endif
