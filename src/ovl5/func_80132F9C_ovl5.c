#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. Man is one of the scene's
 * two men (0x318 bytes on the N64); +0x2AF holds his looks, which func_8001A4A4 reads. */
#define D_801507E0 D_801507E0_ovl5

typedef struct Man {
    u8 pad0[0x2AF];
    u8 unk2AF[0x4F]; /* N64 +0x2AF */
    u8 pad2FE[0x1A];
} Man;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them: its page rows
 * and pointers are larger on the PC. unk4BC is the address of the men's records, a pointer. */
typedef struct Scene {
    s32 unk0;         /* N64 +0x000 */
    char pad4[0x6F4]; /* N64 +0x004 */
    Man *unk4BC;      /* N64 +0x4BC */
    char pad4C0[8];   /* N64 +0x4C0: Ovl5Scene's unk4C0 */
    s32 unk4C4;       /* N64 +0x4C4 */
    s32 unk4C8;       /* N64 +0x4C8 */
} Scene;
_Static_assert(offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4C8) == OVL5_SCENE_PC_OFFSET(0x4C8),
               "Scene follows Ovl5Scene");
#else
typedef struct Scene {
    s32 unk0;
    char pad4[0x4B8];
    s32 unk4BC;
    char pad4C0[4];
    s32 unk4C4;
    s32 unk4C8;
} Scene;
#endif

extern s32 D_801507E0;
#ifdef TARGET_PC
/* PC: D_801507E4 holds an address (func_800E5AF8_ovl1's Game Boy buffer, func_80131848_ovl5). */
extern void *D_801507E4;
#else
extern s32 D_801507E4;
#endif

void func_8001A4A4(s32, s32, u8 *, s32);
s32 func_80135E4C_ovl5(Scene *, u8 *, u8, s32);
void func_80138FE8_ovl5(s8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_80132F9C_ovl5(Scene *scene) {
    s32 i;

    func_801409D4_ovl5(0, 0, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(0, 0x37, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0x38, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0x64, 0);
    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
    if (scene->unk0 == 7) {
        func_801409D4_ovl5(1, 0, 0xF, 5, 0, 0);
        func_801409D4_ovl5(1, 1, 0xF, 5, 0, 0);
        func_801409D4_ovl5(1, 2, 0xF, 5, 0, 0);
        for (i = 0; i < 0x24; i++) {
            func_801409D4_ovl5(1, i + 3, 0xF, 5, 0, 0);
        }
        func_801409D4_ovl5(1, 0x27, 0xF, 5, 0, 3);
        func_801409D4_ovl5(1, 0x2C, 0xF, 5, 0, 3);
        func_801409D4_ovl5(1, 0x2F, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x31, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x30, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x32, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x36, 0x12, 5, 0, 0);
    } else {
        func_80135E4C_ovl5(scene, 0, 0xFF, 0);
#ifdef TARGET_PC
        /* PC: scene->unk4BC + 0x5C7 is the second man's looks (0x318 + 0x2AF). */
        func_8001A4A4(-1, 0, scene->unk4BC[1].unk2AF, 3);
        D_801507E4 = NULL;
#else
        func_8001A4A4(-1, 0, scene->unk4BC + 0x5C7, 3);
        D_801507E4 = 0;
#endif
        func_80138FE8_ovl5(1);
    }
    scene->unk4C4 = 0x80;
    scene->unk4C8 = 0x80;
    D_801507E0 = 4;
}
