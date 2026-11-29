#include "common.h"

#include "main/67690.h"
#include "main/6C310.h"
#include "mission_overlay/0C84A0.h"
#include "mission_overlay/0EDD50.h"

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", calculateDatItemDistanceToPlayer);

f32 getScaledPlayerCraftSpeed(void) {
    return getCraftRecordByIdx(0)[0][1] * 4.0f;
}

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", spawnEffectOnNamedDatItem);

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", initActorTowardNamedDatItem);

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", initAnchoredActorTowardNamedDatItem);

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", getDatItemHealth);

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", getDatItemHealthPercentage);

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", despawnEffectOnNamedDatItem);

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", setLevelObjectTrackingScalar);

void playObjectiveVoiceLine1(u32 arg0) {
    playSpeechClip(arg0, 0x73, 0, 0x43);
}

void playObjectiveVoiceLine2(u32 arg0, f32 arg1) {
    playSpeechClip(arg0, 0x73, arg1, 0x43);
}

void dispatchHudEffectUpdate(void) {
    initSpeechPlaybackState();
}

void delegateToLevelStageTick(char *arg0, s32 arg1) {
    triggerStageMusicForNamedDatItem(arg0, arg1);
}

void triggerNamedAssetCue(char *arg0, s32 arg1) {
    triggerStageAmbientForNamedDatItem(arg0, arg1);
}

void triggerSoundCueByType(u32 arg0) {
    initSoundCueRequest(arg0);
}

INCLUDE_ASM("asm/nonmatchings/mission_overlay/0C84A0", fake_func_800C7DB4);

INCLUDE_RODATA("asm/nonmatchings/mission_overlay/0C84A0", D_mission_overlay_800A6968);
