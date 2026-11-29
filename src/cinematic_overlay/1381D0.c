#include "common.h"
#include "common_types.h"

#include "PR/os.h"
#include "compiler/gcc/string.h"

#include "cheat_codes.h"
#include "crafts.h"
#include "dat.h"
#include "game_config.h"
#include "game_settings.h"
#include "levels.h"

#include "main/bss_80130B10.h"
#include "main/bss_80130BD0.h"
#include "main/bss_80136FD0.h"
#include "main/bss_80139020.h"
#include "main/02420.h"
#include "main/04080.h"
#include "main/08120.h"
#include "main/08510.h"
#include "main/192E0.h"
#include "main/1A410.h"
#include "main/1D000.h"
#include "main/1EE30.h"
#include "main/3F160.h"
#include "main/40F10.h"
#include "main/42AF0.h"
#include "main/48A50.h"
#include "main/562A0.h"
#include "main/56F50.h"
#include "main/64EA0.h"
#include "main/66FB0.h"
#include "main/700B0.h"
#include "main/79E80.h"
#include "main/84830.h"
#include "cinematic_overlay/1381D0.h"

struct cutsceneIdMapEntry {
    u16 unk0;
    u16 unk2;
};

/* Data Variable, uncomment when Data matching is possible
char *cutsceneTypeStrings[] = {
    "intro",
    "extro",
    "special"
};
struct cutsceneIdMapEntry gCutsceneIdMappingTable[] = {...};
UNIDENTIFIED_TYPE *D_cinematic_overlay_800B0934 = NULL;
*/

// Interim `extern` definitions for Data variable. Remove these when Data is matchable
extern char *cutsceneTypeStrings[];
extern struct cutsceneIdMapEntry gCutsceneIdMappingTable[];
extern struct some_texture_context *D_cinematic_overlay_800B0934;
extern u8 D_cinematic_overlay_800B0938;

/* BSS Variables, uncomment when BSS matching is possible

struct D_cinematic_overlay_800B0D00_type D_cinematic_overlay_800B0D00[0x40];
struct D_cinematic_overlay_800B1900_type *gCutsceneEntries;
struct cuts_file_constant *D_cinematic_overlay_800B1904;
Vec3f *D_cinematic_overlay_800B1A08;
*/

// Interim `extern` definitions for BSS variables. Remove these when BSS matching is possible.
extern struct game_config D_cinematic_overlay_800B0960;
extern struct D_main_bss_801394E8_type *D_cinematic_overlay_800B0B18;
extern u8  D_cinematic_overlay_800B0B1E;
extern u8  D_cinematic_overlay_800B0B1F;
extern u16 D_cinematic_overlay_800B0B20;
extern u16 D_cinematic_overlay_800B0B24;
extern f32 D_cinematic_overlay_800B0B2C;
extern struct D_cinematic_overlay_800B0BC0_type  D_cinematic_overlay_800B0BC0[0x10];
extern struct D_cinematic_overlay_800B0D00_type  D_cinematic_overlay_800B0D00[0x40];
extern struct D_cinematic_overlay_800B1900_type *gCutsceneEntries;
extern struct cuts_file_constant *gCurrentCutsceneFile;
extern Vec3f *D_cinematic_overlay_800B1A08;
extern s32 D_cinematic_overlay_800B1A10[];
extern s32 D_cinematic_overlay_800B1A20[];
extern f32 D_cinematic_overlay_800B1EE8;

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5130);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", strCutsceneTypeSpecial);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", strCutsceneTypeExtro);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", strCutsceneTypeIntro);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", cinematicLoopBody);

#if 0
// Due to string re-use in the rodata section, this can't be fully matched until a couple other functions
// are matched too
// As written though, the .text section matches 100%
struct cuts_file_constant *load_cutscene(u8 level_id, u8 cutscene_type) {
    char sp10[0x20];
    u32 var_s1;
    u32 var_s4;
    struct cuts_file_constant *temp_v0;

    sprintf(sp10, "cuts/id%d_%s", level_id, cutsceneTypeStrings[cutscene_type]);
    temp_v0 = load_asset_with_malloc_flags(sp10, 0x10U);
    processCutsceneActions(temp_v0, gGameSettings.vehicleId);
    D_cinematic_overlay_800B0B20 = 0;
    if (level_id == LEVEL_LOGO) {
        if (gGameSettings.cheatCodeFlags[0] & CHEAT_MASK_KOELSCH) {
            // These memcpy's get compiled out entirely, the loop inside them
            // gets unrolled too. I was not expecting that.
            memcpy(temp_v0->unk13D8[0x20].unk00, "pl_crafts/vwing", 0x10);
            memcpy(temp_v0->unk13D8[0x23].unk00, "pl_crafts/vwing", 0x10);
        }
    }
    gCutsceneEntries = rs_malloc(temp_v0->unk13D8_active_count * sizeof(struct D_cinematic_overlay_800B1900_type), 0x10U);
    rs_memset(gCutsceneEntries, 0U, temp_v0->unk13D8_active_count * sizeof(struct D_cinematic_overlay_800B1900_type));
    for (var_s4 = 0; var_s4 < temp_v0->unk13D8_active_count; var_s4++) {
        gCutsceneEntries[var_s4].unk000 = 0;
        gCutsceneEntries[var_s4].unk068 = 5.0f;
        gCutsceneEntries[var_s4].unk0B8 = 0xFFFF;
        clearVec4QuadStruct(gCutsceneEntries[var_s4].unk088);
        var_s1 = strlen(temp_v0->unk13D8[var_s4].unk00) - 1;
        gCutsceneEntries[var_s4].unk001 = var_s1;
        if (rs_strcmp(temp_v0->unk13D8[var_s4].unk00, "pl_crafts/t16") == 0) continue;
        if (!((temp_v0->unk13D8[var_s4].unk00[var_s1] - '0') < 0xAU)) continue;

        while (((temp_v0->unk13D8[var_s4].unk00[var_s1] - '0') < 0xAU) || (temp_v0->unk13D8[var_s4].unk00[var_s1] == '_')) {
            var_s1--;
        }
        gCutsceneEntries[var_s4].unk001 = var_s1;
    }
    cuts_0058_bubble_sort(temp_v0);
    spawnCutsceneObjectsFromList(temp_v0, level_id, 0U);
    initWaterSprayEffectAndSfx();
    spawnCutsceneObjectsFromList(temp_v0, level_id, 1U);
    if (level_id != LEVEL_TALORAAN) {
        loadLevelTextureCache(0x5DC0);
    }
    initCutsceneAudioChannels(temp_v0);
    for (var_s4 = 0; var_s4 < 4; var_s4++) {
        D_cinematic_overlay_800B1A10[var_s4] = -1;
        D_cinematic_overlay_800B1A20[var_s4] = -1;
    }
    return temp_v0;
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", load_cutscene);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", strCinPlCraftsVwing);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A518C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A519C);
#endif

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", cinematicSlotUpdate);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", setupCutsceneLevel);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", initCinematicDispatchSlots);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", cinematicSlotBatchDispatch);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", slotEffectHandlerDispatch);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", cutscenePopulateSlotsFromLevelLists);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A52B4);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", cinematicSlotDispatcher);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", spawnCutsceneObjectsFromList);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", cutsceneDispatchSlotsByFlag);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A52F0);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A52FC);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_800A5300);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", strCinRedbox1);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_800A5308);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_800A530C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5310);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5320);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", spawnCutsceneEffectsAndCues);

#if 0
// Decently close, I don't like all the explicit `& 0xFFFF` laying around though
extern u32 D_cinematic_overlay_800B1EA0[];
extern s32 D_cinematic_overlay_800B1EE0;
extern s32 D_cinematic_overlay_800B1EE4;

void initCutsceneAudioChannels(struct cuts_file_constant *arg0) {
    s32 *temp_v1_2;
    s32 *temp_v1_3;
    s32 temp_a0;
    s32 temp_v1;
    u32 var_a0;
    u16 var_a1;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    struct cuts_0058_type *temp_s3;
    struct cuts_0058_type *var_v1;
    struct cuts_0058_type *var_v1_2;
    u16 temp_s0;
    u16 var_a3;
    u16 var_s0;
    u32 var_a2;
    u32 var_a2_2;
    u32 var_s1;
    u32 var_s1_2;
    u32 var_s1_3;
    void *var_a1_2;
    void *var_a1_3;

    D_cinematic_overlay_800B1EE4 = 0;
    D_cinematic_overlay_800B1EE0 = 0;
    for (var_s1 = 0; var_s1 < arg0->unk0058_active_count; var_s1++) {
        if (arg0->unk0058[var_s1].sub_type == 1) arg0->unk0058[var_s1].unk08 &= 0xFFFF;
    }
    for (var_s1 = 0; var_s1 < arg0->unk0058_active_count; var_s1++) {
        var_v1 = &arg0->unk0058[var_s1];
        if (var_v1->sub_type != 1) continue;
        if (!(var_v1->unk08 & 0x10000)) {
            var_s1_3 = gCutsceneIdMappingTable[var_v1->unk08 & 0xFFFF].unk0;
            var_s0 = 0xFFFF;
            for (var_a1 = 0; var_a1 < 0x5E; var_a1++) {
                if (gCutsceneIdMappingTable[var_a1].unk0 == var_s1_3) {
                    var_s0 = gCutsceneIdMappingTable[var_a1].unk2;
                    break;
                }
            }
            parseLoadedSndSection(var_s0);
            D_cinematic_overlay_800B1EE0 += 1;
            for (var_a0 = var_s1 + 1; var_a0 < arg0->unk0058_active_count; var_a0++) {
                if (arg0->unk0058[var_a0].sub_type != 1) continue;
                var_a3 = 0xFFFF;
                for (var_a1 = 0; var_a1 < 0x5E; var_a1++) {
                    if (gCutsceneIdMappingTable[var_a1].unk0 == gCutsceneIdMappingTable[arg0->unk0058[var_a0].unk08 & 0xFFFF].unk0) {
                        var_a3 = gCutsceneIdMappingTable[var_a1].unk2;
                        break;
                    }
                }
                if (var_a3 == var_s0) {
                    arg0->unk0058[var_a0].unk08 |= 0x10000;
                }
            }
        }
        if (!(var_v1->unk08 & 0x20000)) {
            temp_s0 = gCutsceneIdMappingTable[var_v1->unk08 & 0xFFFF].unk0;
            loadSongAssetByName(D_main_bss_80138920, temp_s0);
            D_cinematic_overlay_800B1EA0[D_cinematic_overlay_800B1EE4++] = temp_s0;
            for (var_a0 = var_s1 + 1; var_a0 < arg0->unk0058_active_count; var_a0++) {
                if (arg0->unk0058[var_a0].sub_type != 1) continue;
                if ((arg0->unk0058[var_a0].unk08 & 0xFFFF) == (var_v1->unk08 & 0xFFFF)) {
                    arg0->unk0058[var_a0].unk08 |= 0x20000;
                }
            }
        }
    }
    playSimpleAudioCmd(0x7BU, 0xFAU, 0xFEU);
    playSimpleAudioCmd(0x7FU, 0xFAU, 0xFDU);
    for (var_s1 = 0; var_s1 < arg0->unk0058_active_count; var_s1++) {
        if (arg0->unk0058[var_s1].sub_type == 1) arg0->unk0058[var_s1].unk08 &= 0xFFFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", initCutsceneAudioChannels);
#endif

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", initCutsceneScene);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", initSceneForMission);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", emit3DSoundsForActiveNpcs);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", updatePositionalAudioSource);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A54A8);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A54B4);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", applyCutsceneSlotMaterialOverrides);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", tickCutsceneActionSlots);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A54CC);

#if 0
// .text matches just fine, didn't check if .rodata matches bet I would bet money that it doesn't
s32 applyNamedEffectParameterDefault(char *arg0, char *arg1, Vec3f arg2, u8 arg3) {
    Vec3f sp10;
    u8 var_a0;
    u8 var_s1;
    u8 var_v0;

    var_s1 = 0;
    var_v0 = 0;
    if (D_cinematic_overlay_800B0B24 != 0) {
        if (rs_strcmp("i_gtu_hi", arg0) == 0) {
            if (arg1 != NULL) memcpy(arg1, "i_gtu_hi_dst", 13);
            var_s1 = 1;
        }
        if (rs_strcmp("i_mtu_hi", arg0) == 0) {
            if (arg1 != NULL) memcpy(arg1, "i_gtu_hi_dst", 13);
            var_s1 = 1;
        }
        if (rs_strcmp("megaturret", arg0) == 0) {
            if (arg1 != NULL) memcpy(arg1, "megaturdst", 11);
            var_s1 = 1;
        }
        if (rs_strcmp("r_tur_hi", arg0) == 0) {
            if (arg1 != NULL) memcpy(arg1, "r_tur_dst", 10);
            var_s1 = 1;
        }
        if (rs_strcmp("b_ttu_hi", arg0) == 0) {
            if (arg1 != NULL) memcpy(arg1, "b_ttu_dst", 10);
            var_s1 = 1;
        }
        if (gGameSettings.currentLevel == LEVEL_KILEII) {
            if (!var_s1) {
                switch (arg3) {
                    case 1:
                        if (arg1 != NULL) memcpy(arg1, "bld_a_dst", 10);
                        var_v0 = 1;
                        var_s1 = 1;
                        break;
                    case 2:
                        if (arg1 != NULL) memcpy(arg1, "bld_b_dst", 10);
                        var_v0 = 1;
                        var_s1 = 1;
                        break;
                    case 3:
                        if (arg1 != NULL) memcpy(arg1, "bld_c_dst", 10);
                        var_v0 = 1;
                        var_s1 = 1;
                        break;
                    case 4:
                        if (arg1 != NULL) memcpy(arg1, "fueltnk_dst", 12);
                        var_v0 = 1;
                        var_s1 = 1;
                        break;
                }
            }
        }
    }
    var_a0 = 1;
    if (var_v0 != 0) {
        D_cinematic_overlay_800B0B1F++;
        var_a0 = (D_cinematic_overlay_800B0B1F & 1) ^ 1;
    }
    if (var_s1) {
        if ((arg2 != NULL) && var_a0) {
            sp10[0] = 0.3f;
            sp10[1] = 1.0f;
            sp10[2] = 0.2f;
            scaleVec3ByRandomRange(sp10, 0.8f, 1.5f);
            spawnNpcBurstAlongSegment(0, 5, arg2, sp10);
        }
    }
    return var_s1;
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", applyNamedEffectParameterDefault);
#endif

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A54F4);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5500);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A550C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5518);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5524);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5530);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A553C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5548);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5554);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5560);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A556C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5570);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5574);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5578);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5594);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", spawnCutsceneDebrisField);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", npcIncomingMissileUpdate);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", buildCutsceneGradientBuffers);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5820);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A582C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5830);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", jtbl_cinematic_overlay_800A5838);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5850);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5854);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5858);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A585C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5860);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5864);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5868);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A586C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5870);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5874);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5878);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A587C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5880);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5884);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5888);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A588C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5890);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5894);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5898);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A589C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58A0);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58A4);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58A8);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58AC);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58B0);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58B4);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58B8);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A58BC);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", spawnNpcBurstAlongSegment);

#if 0
// .text matches just fine, .rodata shenanigans means a full match will have to wait
void processCutsceneActions(struct cuts_file_constant *arg0, u8 arg1) {
    u32 var_t0;
    u32 var_v1;

    for (var_t0 = 0; var_t0 < arg0->unk0058_active_count; var_t0++) {
        if (arg0->unk0058[var_t0].sub_type == 0x15) {
            D_cinematic_overlay_800B0B24 = arg0->unk0058[var_t0].unk08;
        }
        if ((D_main_bss_80130B38 != 0) && (D_cinematic_overlay_800B0B1E == 0)) {
            if ((arg0->unk0058[var_t0].sub_type == 6) && (arg0->unk0058[var_t0].unk08 == 0x1B)) {
                arg0->unk0058[var_t0].sub_type = 7;
            }
            if (arg0->unk0058[var_t0].sub_type == 0) {
                arg0->unk0058[var_t0].sub_type = 7;
                arg0->unk0058[var_t0].unk08 = 0x1B;
            }
        }
        if (arg0->unk0058[var_t0].sub_type != 0x12)  continue;

        // This is oddly specific
        var_v1 = arg0->unk0058[var_t0].unk08;
        if (arg0->unk0058[var_t0].unk0C != 0) {
            if (arg1 == CRAFT_FALCON) {
                var_v1 = arg0->unk0058[var_t0].unk0C;
                if (var_v1 == 0x63) break;
            }
        }

        switch (arg1) {
            case CRAFT_XWING:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/xwing", 16);
                break;
            case CRAFT_YWING:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/ywing", 16);
                break;
            case CRAFT_AWING:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/awing", 16);
                break;
            case CRAFT_VWING:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/vwing", 16);
                break;
            case CRAFT_SNOWSPEEDER:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/snowspeeder", 22);
                break;
            case CRAFT_FALCON:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/falcon", 17);
                break;
            case CRAFT_TIEINTER:
                memcpy(arg0->unk13D8[var_v1].unk00, "tie_inter", 10);
                break;
            case CRAFT_T16:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/t16", 14);
                break;
            case CRAFT_KOELSCH:
                memcpy(arg0->unk13D8[var_v1].unk00, "pl_crafts/koelsch", 18);
                break;
            default:
                break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", processCutsceneActions);
#endif

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", computeCutsceneScreenScale);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", tickCutsceneCameraFromTimeline);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", transformAndNormalizeDirectionByMatrix);

#if 0
// Good progress has been made, but there's still some work to be done
extern u8 D_cinematic_overlay_800AF6E4;
struct some_texture_context *loadBackdropAsset(char *arg0, u16 arg1, u16 arg2, u8 arg3) {
    char sp10[8];
    char sp18[8];
    char sp20[0x40];
    struct texture_entry sp60;
    struct material_entry sp98;
    s32 temp_a0_2;
    s32 temp_lo;
    s32 temp_lo_2;
    u16 temp_v1_3;
    s32 temp_v1_4;
    s32 var_s0;
    s32 var_v0;
    s8 *temp_v0_6;
    u16 temp_a1;
    u16 temp_a2;
    u16 temp_v0_2;
    u16 temp_v0_7;
    u16 temp_v0_8;
    u16 temp_v1;
    u16 temp_v1_5;
    u16 temp_v1_6;
    u16 var_v1;
    u32 temp_lo_3;
    u32 temp_lo_4;
    u32 temp_lo_5;
    u32 temp_s1;
    u32 var_s0_2;
    u32 var_s2;
    u32 var_s2_2;
    struct some_texture_context *temp_v0;
    struct ui_element *why;
    u8 temp_a0;
    struct partial_image_header *temp_v1_2;
    u8 *var_s5;

    temp_v0 = rs_malloc(sizeof(struct some_texture_context), 0x10U);
    rs_memset(temp_v0, 0U, sizeof(struct some_texture_context));
    sprintf(&sp20, "backdrop/%s", arg0);
    temp_v0->unk10 = load_asset(&sp20);
    temp_v0->unk1C = 0;
    temp_v0->width = arg1;
    temp_v0->height = arg2;
    temp_v0->unk04 = 2U;
    temp_v0->unk18 = D_cinematic_overlay_800AF6E4++;
    if (!(temp_v0->unk10->flags_type.as_u16 & 0xF)) {
        temp_v0->unk04 = 1U;
        var_s0 = 0x10;
    } else {
        var_s0 = 0x100;
    }
    if ((temp_v0->unk10->flags_type.as_u16 & 0xF) == 2) {
        temp_v0->unk04 = 4U;
    }
    if ((temp_v0->unk10->flags_type.as_u16 & 0xF) == 3) {
        temp_v0->unk04 = 8U;
    }
    temp_lo = (s32) ((temp_v0->unk10->image_pixel_width + temp_v0->width) - 1) / (s32) temp_v0->width;
    temp_v0->unk08 = temp_lo;
    temp_lo_2 = temp_lo * ((s32) ((temp_v0->unk10->image_pixel_height + temp_v0->height) - 1) / (s32) temp_v0->height);
    temp_v0->unk08 = temp_lo_2;
    temp_v0->unk14 = rs_malloc(temp_lo_2 * sizeof(u16), 0x10U);
    for (var_s2 = 0; var_s2 < temp_v0->unk08; var_s2++) {
        temp_v0->unk14[var_s2] = 0xFFFF;
    }
    why = rs_malloc(sizeof(struct ui_element), 0x10U);
    temp_v0->unk0C = why;
    rs_memset(why, 0U, sizeof(struct ui_element));
    temp_v0->unk0C->texture_id_pointer = rs_malloc(temp_v0->unk08 * sizeof(u16), 0x10U);
    memcpy(sp10, "P____", 6);
    memcpy(sp18, "Q_____", 7);
    sp10[1] = temp_v0->unk18 + 'A';
    sp18[1] = temp_v0->unk18 + 'A';
    rs_memset(&sp98, 0U, sizeof(struct material_entry));
    rs_memset(&sp60, 0U, sizeof(struct texture_entry));
    rs_strcpy(sp98.material_name, sp10);
    sp60.texture_name_offset = sp18;
    sp60.width = temp_v0->width;
    sp60.height = temp_v0->height;
    sp60.one = 1;
    var_v1 = temp_v0->unk10->flags_type.as_u16;
    if (arg3) {
        var_v1 |= 0x2000;
    }
    sp60.flags_type = var_v1;
    sp60.plte_offset = (u32)temp_v0->unk10 + 0xC;
    temp_lo_3 = temp_v0->width * temp_v0->height * temp_v0->unk04;
    sp60.pixel_offsets[0] = rs_malloc(((s32)(temp_lo_3 + (temp_lo_3 >> 0x1F)) >> 1), 0x10U);
    temp_v1_2 = temp_v0->unk10;
    if (temp_v1_2->flags_type.as_u16 & 0x8000) {
        var_v0 = var_s0 * 4;
    } else {
        var_v0 = var_s0 * 3;
    }
    temp_v1_3 = temp_v0->unk10->flags_type.as_u16 & 0xF;
    if (((temp_v1_3 - 4) < 2U) || (temp_v1_3 == 2) || (temp_v1_3 == 3)) {
        var_s5 = (u32)temp_v0->unk10 + 0xC;
    } else {
        var_s5 = (u32)temp_v1_2 + 0xC + var_v0;
    }
    for (var_s2 = 0; var_s2 < temp_v0->unk08; var_s2++) {
        sprintf(&sp98.material_name[2], "%03ld", var_s2);
        sprintf(&sp60.texture_name_offset[2], "%03ld", var_s2);
        temp_s1 = (u32) ((((var_s2 % (temp_v0->unk10->image_pixel_width / temp_v0->width)) * temp_v0->width) + ((var_s2 / (temp_v0->unk10->image_pixel_width / temp_v0->width)) * temp_v0->height * temp_v0->unk10->image_pixel_width)) * temp_v0->unk04) >> 1;
        for (var_s0_2 = 0; var_s0_2 < temp_v0->height; var_s0_2++) {
            zmemcpy(
                (u8*)sp60.pixel_offsets[0] + ((var_s0_2 * temp_v0->width * temp_v0->unk04) >> 1),
                var_s5 + (temp_s1 + ((var_s0_2 * temp_v0->unk10->image_pixel_width * temp_v0->unk04) >> 1)),
                ((temp_v0->width * temp_v0->unk04) + (s32)((u32)(temp_v0->width * temp_v0->unk04) >> 0x1F)) >> 1
            );
        }
        temp_v0->unk14[var_s2] = why->texture_id_pointer[var_s2] = registerHmtTextureInTable(&sp98, &sp60, 1U);
    }
    rs_free(sp60.pixel_offsets[0]);
    why->texture_count = (s16) ((u16) temp_v0->unk10->image_pixel_width / (u16) temp_v0->width);
    why->unknown0A = (s16) ((u16) temp_v0->unk10->image_pixel_height / (u16) temp_v0->height);
    why->width_scale = 1.0f;
    why->height_scale = 1.0f;
    why->rgba.r = 0xFF;
    why->rgba.g = 0xFF;
    why->rgba.b = 0xFF;
    why->rgba.a = 0xFF;
    rs_free(temp_v0->unk10);
    temp_v0->unk10 = NULL;
    return temp_v0;
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", loadBackdropAsset);
#endif

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5B6C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5B74);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5B7C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5B84);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5B88);

#if 0
// .text matches but due to string reuse between this and `loadBackdropAsset` (probably) rodata matching will have to wait
extern u8 D_cinematic_overlay_800AF6E4;
struct some_texture_context *initCinematicSceneAssets(s16 arg0, s16 arg1) {
    struct material_entry sp10 = {
        .material_type = 1,
        .texture_index = 0,
        .misc_float    = 1.0f,
        .one           = 1.0f,
        .zero          = 0.0f,
        .alwaysa       = 0,
        .pad           = {0},
        .material_name = "P____",
    };
    struct texture_entry sp38 = {
        .pixel_offsets       = {NULL},
        .plte_offset         = NULL,
        .texture_name_offset = "P____",
        .width               = 0,
        .height              = 0,
        .one                 = 1,
        .bit_depth           = 0,
        .flags_type          = 4,
        .transparency_color  = {0, 0, 0, 0},
    };
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s0;
    u16 temp_v0_4;
    u32 var_a1;
    struct ui_element_mk2 *why;
    struct some_texture_context *temp_v0;

    temp_v0 = rs_malloc(sizeof(struct some_texture_context), 0x10U);
    rs_memset(temp_v0, 0U, sizeof(struct some_texture_context));
    temp_v0->width = 0x40U;
    temp_v0->height = 0x10U;
    temp_lo = ((arg0 + temp_v0->width) - 1) / temp_v0->width;
    temp_v0->unk08 = temp_lo;
    temp_v0->unk04 = 4U;
    temp_lo_2 = temp_lo * ((s32) ((arg1 + temp_v0->height) - 1) / temp_v0->height);
    temp_v0->unk08 = temp_lo_2;
    temp_v0->unk14 = rs_malloc(temp_lo_2 * sizeof(u16), 0x10U);
    why = rs_malloc(sizeof(struct ui_element), 0x10U);
    temp_v0->unk0C = why;
    rs_memset(why, 0U, sizeof(struct ui_element));
    why->texture_id_pointer = rs_malloc(temp_v0->unk08 * sizeof(u16), 0x10U);
    temp_s0 = (temp_v0->width * temp_v0->height * temp_v0->unk04) / 2;
    sp38.width = temp_v0->width;
    sp38.height = temp_v0->height;
    sp38.pixel_offsets[0] = rs_malloc(temp_s0, 0x10U);
    rs_memset(sp38.pixel_offsets[0], 0xFF, temp_s0);
    sp38.texture_name_offset[1] = D_cinematic_overlay_800AF6E4 + 'A';
    sp10.material_name[1] = D_cinematic_overlay_800AF6E4 + 'A';
    why->texture_id_pointer[0] = temp_v0->unk14[0] = registerHmtTextureInTable(&sp10, &sp38, 1U);
    rs_free(sp38.pixel_offsets[0]);
    why->texture_count = arg0 / temp_v0->width;
    why->unknown0A = arg1 / temp_v0->height;
    why->height_scale = 1.0f;
    why->width_scale = 1.0f;
    for (var_a1 = 1; var_a1 < temp_v0->unk08; var_a1++) {
        why->texture_id_pointer[var_a1] = why->texture_id_pointer[0];
        temp_v0->unk14[var_a1] = 0xFFFF;
    }
    temp_v0->unk18 = D_cinematic_overlay_800AF6E4++;
    return temp_v0;
}
#else

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_800A5B9C);

INCLUDE_RODATA("asm/nonmatchings/cinematic_overlay/1381D0", D_cinematic_overlay_800A5BAC);

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", initCinematicSceneAssets);
#endif

void dispatchCinematicFromMainLoop(u8 *arg0, u8 arg1) {
    s32 var_a1;
    u8 allBronze;
    u8 allSilver;
    u8 allGold;
    u8 var_v0;
    u8 temp_v1;

    allBronze = 1;
    allSilver = 1;
    allGold = 1;
    for (var_v0 = 0; var_v0 < 0x10; var_v0++) {
        temp_v1 = arg0[var_v0];
        if (temp_v1 < 3) {
            allGold = 0;
        }
        if (temp_v1 < 2) {
            allSilver = 0;
        }
        if (temp_v1 < 1) {
            allBronze = 0;
        }
    }
    D_cinematic_overlay_800B0B1E = 0;
    if (allBronze) {
        D_cinematic_overlay_800B0B1E = 1;
    }
    if (allSilver) {
        D_cinematic_overlay_800B0B1E = 2;
    }
    if (allGold) {
        D_cinematic_overlay_800B0B1E = 3;
    }
    cinematicLoopBody(3, 2, arg1);
}

u8 shouldShowCutsceneForLevelStage(u8 levelId, u8 arg1) {
    u8 ret;

    ret = (arg1 == 0);
    if (arg1 == 1) {
        ret = 1;
    }
    if (levelId >= LEVEL_BEGGARS_CANYON) {
        ret = 0;
    }
    if (levelId == LEVEL_CORELLIA) {
        if (arg1 == 2) {
            ret = 1;
        }
    }
    if ((levelId == LEVEL_LOGO) && ((arg1 & 0xFF) == 2)) {
        ret = 1;
    }
    return ret;
}

#if 0
// Due to the strings, this likely isn't match-able until the whole file is matched
char *getAssetNameForNpcType(u8 datSubType) {
    switch (datSubType) {
    case DAT_UNKNOWN_00:
    case DAT_TYPE_0_GENERIC_BUILDING:
    case DAT_TYPE_0_21:
    case DAT_TYPE_0_IMPERIAL_TRAIN_PILLAR:
    case DAT_TYPE_0_IMPERIAL_PLATFORM:
    case DAT_TYPE_0_POWER_GENERATOR:
    case DAT_TYPE_0_4B:
        return NULL;
    case DAT_TYPE_0_TALORAAN_TURRET:
        return "b_ttu_hi";
    case DAT_TYPE_0_RADAR_DISH:
        return "b_lrsp";
    case DAT_TYPE_0_REBEL_TRANSPORT:
        return "reb_transport";
    case DAT_TYPE_0_REBEL_COMBAT:
        return "r_combat";
    case DAT_TYPE_0_MEGA_TURRENT:
        return "megaturret";
    case DAT_TYPE_0_REBEL_TURRET:
        return "r_tur_hi";
    case DAT_TYPE_0_GUN_TURRET:
        return "i_gtu_hi";
    default:
        return NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", getAssetNameForNpcType);
#endif

Vec3f *getCutsceneRuntimeContext(void) {
    return D_cinematic_overlay_800B1A08;
}

void cuts_0058_bubble_sort(struct cuts_file_constant *cutscene) {
    struct cuts_0058_type temp;
    struct cuts_0058_type *temp_s0;
    struct cuts_0058_type *temp_s1;
    u16 var_s2;
    u16 var_s3;

    if (cutscene->unk0058_active_count >= 2U) {
        for (var_s3 = 0; var_s3 < cutscene->unk0058_active_count; var_s3++) {
            for (var_s2 = var_s3 + 1; var_s2 < cutscene->unk0058_active_count; var_s2++) {
                temp_s0 = &cutscene->unk0058[var_s3];
                temp_s1 = &cutscene->unk0058[var_s2];
                if (temp_s0->unk04 > temp_s1->unk04) {
                    zmemcpy(&temp,   temp_s0, sizeof(struct cuts_0058_type));
                    zmemcpy(temp_s0, temp_s1, sizeof(struct cuts_0058_type));
                    zmemcpy(temp_s1, &temp,   sizeof(struct cuts_0058_type));
                }
            }
        }
    }
}

void noopHandler_800AEB30(void) {
}

void freeCutsceneResources(void) {
    freeTxtFile();
    freeManifestSegmentAssets(D_main_bss_80137CFC);
    zmemcpy(&gBootConfig, &D_cinematic_overlay_800B0960, sizeof(struct game_config));
}

void resetCutsceneActionSlots(void) {
    u16 var_a0;

    for (var_a0 = 0; var_a0 < 0x10; var_a0++) {
        D_cinematic_overlay_800B0BC0[var_a0].unk12 = 0;
        D_cinematic_overlay_800B0BC0[var_a0].unk00 = 0.0f;
    }
    applyCutsceneSlotMaterialOverrides();
}

void scheduleCutsceneActionSlot(s16 arg0, f32 arg1, f32 arg2, f32 arg3) {
    u16 var_a1;
    struct D_cinematic_overlay_800B0BC0_type *temp;

    for (var_a1 = 0; var_a1 < 0x10; var_a1++) {
        if (D_cinematic_overlay_800B0BC0[var_a1].unk12 == 0) {
            D_cinematic_overlay_800B0BC0[var_a1].unk10 = arg0;
            D_cinematic_overlay_800B0BC0[var_a1].unk12 = 1;
            D_cinematic_overlay_800B0BC0[var_a1].unk04[0] = arg1 - 180.0f;
            D_cinematic_overlay_800B0BC0[var_a1].unk04[1] = arg2; 
            D_cinematic_overlay_800B0BC0[var_a1].unk04[2] = arg3;
            return;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", composeInterpolatedNodeMatricesAlt);

void tickCutsceneNpcSlots(struct cuts_file_constant *arg0) {
    Vec3f sp10;
    Vec3f sp20;
    u32 temp_s1;
    u16 temp_s0;
    u32 var_s3;

    for (var_s3 = 0; var_s3 < arg0->unk13D8_active_count; var_s3++) {
        temp_s0 = gCutsceneEntries[var_s3].unk0B8;
        if (temp_s0 == 0xFFFF) continue;
        temp_s1 = getNextSlotNpcTypeId(temp_s0);
        if (temp_s1 != 0xFFFF) {
            sp10[0] =  0.0f;
            sp10[1] = -0.1f;
            sp10[2] = -0.4f;
            transformVec3ByMat34(gCutsceneEntries[var_s3].unk088, sp10, sp20);
            setNpcForwardVectorByIndex(temp_s1, sp20);
        } else {
            destroyNpcSlotChain(temp_s0);
            gCutsceneEntries[var_s3].unk0B8 = temp_s1;
        }
    }
}
#if 0
void despawnCutsceneNpcSlot(u8 arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    u16 temp_s1;

    temp_s1 = gCutsceneEntries[arg0].unk0B8;
    if (temp_s1 != 0xFFFF) {
        temp_a0_2 = getNextSlotNpcTypeId(temp_s1);
        if (temp_a0_2 != 0xFFFF) {
            destroyNpcSlotByIndexU16(temp_a0_2);
        }
        destroyNpcSlotChain(temp_s1);
        gCutsceneEntries[arg0].unk0B8 = 0xFFFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", despawnCutsceneNpcSlot);
#endif

void initCutsceneSlotTable(void) {
    u32 var_a0;

    for (var_a0 = 0; var_a0 < 0x40; var_a0++) {
        D_cinematic_overlay_800B0D00[var_a0].unk00 = 0;
    }
}

void insertCutsceneSlot(struct D_cinematic_overlay_800B0D00_type *arg0) {
    u32 var_v1;

    for (var_v1 = 0; var_v1 < 0x40; var_v1++) {
        if (D_cinematic_overlay_800B0D00[var_v1].unk00 == 0) {
            zmemcpy(&D_cinematic_overlay_800B0D00[var_v1], arg0, sizeof(struct D_cinematic_overlay_800B0D00_type));
            break;
        }
    }
}

u16 lookupCutsceneIdMapping(s32 arg0) {
    u16 var_a1;
    u16 ret = 0xFFFF;

    for (var_a1 = 0; var_a1 < 0x5E; var_a1++) {
        if (gCutsceneIdMappingTable[var_a1].unk0 == arg0) {
            ret = gCutsceneIdMappingTable[var_a1].unk2;
            break;
        }
    }
    return ret;
}

void destroyAllNpcsInSlotChain(s32 arg0) {
    struct findActiveNpcInSlotChain_arg1 sp10;
    u16 temp_a0;

    while ((temp_a0 = findActiveNpcInSlotChain(D_main_bss_80139560[arg0], &sp10)) != 0xFFFF) {
        destroyNpcSlotByIndex(temp_a0);
    }
}

#if 0
// .text matches, .rodata sadness
void maybeLoadYwingCutscene(u8 arg0, u8 arg1) {
    D_cinematic_overlay_800B0B18 = NULL;
    if (((arg0 == 4) && (arg1 == 1)) || ((arg0 == 7) && !arg1)) {
        load_hmt_and_hob("frontend/cut_ywng/cut_ywng", NULL, 1U, 0x10000U);
        D_cinematic_overlay_800B0B18 = walkMeshdef0List("cut_ywng");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", maybeLoadYwingCutscene);
#endif

void buildBobbingObjectMatrix(Vec3f arg0, Vec3f arg1) {
    f32 (*temp_s0)[3];
    if (D_cinematic_overlay_800B0B18 != NULL) {
        temp_s0 = D_cinematic_overlay_800B0B18->meshdef0->mtx;
        initVec4TripletFromArgs(temp_s0, 0.1f, 0.1f, 0.1f);
        composeRotationMatrixSlot2(temp_s0, sinf(D_cinematic_overlay_800B0B2C * 1.2f) * 4.0f);
        composeRotationMatrixSlot0(temp_s0, sinf(2.0f * D_cinematic_overlay_800B0B2C) * 1.5f);
        addVec3At0x24(temp_s0, 0.0f, 0.089999996f, 0.49f);
        composeQuatToMat3x4(temp_s0, arg1);
        addVec3At0x24(temp_s0, arg0[0], arg0[1], arg0[2]);
    }
}

void cinematicShutdownAudioAndAssets(void) {
    finalizeCurrentSpeechBuffer();
    teardownAnimatedMapGridLayer(); 
}

s32 bytesDiffer(u8 *arg0, u8 *arg1, u32 arg2) {
    u16 var_a3;

    for (var_a3 = 0; var_a3 < arg2; ++var_a3) {
        if (arg0[var_a3] != arg1[var_a3]) return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", matchKeywordWithPriority);

f32 cinematicComputeDt(void) {
    struct timeSnapshotFiller_arg0 sp10;
    f32 temp_fv0;
    f32 var_fs0;
    f32 var_fv0;

    timeSnapshotFiller(&sp10);
    var_fs0 = sp10.unk20;
    D_main_bss_8013889C += 1;
    temp_fv0 = floatModulo(var_fs0, sp10.unk1C);
    if (temp_fv0 > 0.0f) {
        if ((temp_fv0 / sp10.unk1C) < 0.5f) {
            var_fs0 -= temp_fv0;
        } else {
            var_fs0 = (var_fs0 + sp10.unk1C) - temp_fv0;
        }
    }
    if (var_fs0 <= 0.0f) {
        var_fs0 = 0.016666668f;
    }
    return var_fs0;
}

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", cinematicInitializer);

s32 isCinematicActive(void) {
    return D_cinematic_overlay_800B0934 != 0;
}

s32 cinematicStageAdvancer(void *arg0, void *arg1, f32 arg2) {
    f32 temp_fv1;

    if (D_cinematic_overlay_800B0934 != NULL) {
        temp_fv1 = (D_cinematic_overlay_800B1EE8 * arg2) + D_cinematic_overlay_800B0934->unk0C->rgba.a;
        if (temp_fv1 > 255.0f) {
            D_cinematic_overlay_800B0934->unk0C->rgba.a = 0xFFU;
            D_cinematic_overlay_800B0938++;
            if (D_cinematic_overlay_800B0938 >= 7U) {
                return 1;
            }
        } else {
            D_cinematic_overlay_800B0934->unk0C->rgba.a = temp_fv1;
        }
    }
    return 0;
}

void cinematicDeactivator(struct some_ui_list_root *arg0) {
    if (D_cinematic_overlay_800B0934 != NULL) {
        removeLookupTableEntry(arg0, D_cinematic_overlay_800B0934->unk0C);
        D_cinematic_overlay_800B0934 = NULL;
        if (!(gBootConfig.unk2C.unk18 & 0x80)) {
            requestViFeatureChange(8);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", getCinematicStateSubObject);

f32 cinematicInterpRatio(void) {
    f32 var_ft0;

    var_ft0 = 1.0f;
    if (D_cinematic_overlay_800B0934 != NULL) {
        var_ft0 -= (D_cinematic_overlay_800B0934->unk0C->rgba.a / 255.0f);
    }
    return var_ft0;
}

INCLUDE_ASM("asm/nonmatchings/cinematic_overlay/1381D0", fake_func_800AF6A8);
