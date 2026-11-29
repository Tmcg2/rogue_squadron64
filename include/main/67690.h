#ifndef MAIN_67690_H
#define MAIN_67690_H

#include "PR/ultratypes.h"

u8   initSpeechSubsystem(u8, u8);
void applySpeechVolumeScalar(f32);
void playSpeechClip(u32, u8, f32, u16);
void tickSpeechSubsystem(f32);
void resetSpeechSubsystem(void);
void finalizeCurrentSpeechBuffer(void);
void initSpeechPlaybackState(void);
void clearSpeechActiveFlags(void);
void beginSpeechTimingWindow(void);
void endSpeechTimingWindow(void);
s32  isSpeechBusyOrQueued(void);

#endif
