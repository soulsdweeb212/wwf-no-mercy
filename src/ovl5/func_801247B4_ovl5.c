#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x4E8];   /* N64 +0x000 */
    u16 unk2B0;       /* N64 +0x2B0 */
    u8 pad2B2[0x170]; /* N64 +0x2B2 */
    s16 unk422;       /* N64 +0x422 */
    s16 unk424;       /* N64 +0x424 */
    u16 unk426;       /* N64 +0x426 */
    s16 unk428;       /* N64 +0x428 */
    s16 unk42A;       /* N64 +0x42A */
    s16 unk42C;       /* N64 +0x42C */
    s16 unk42E;       /* N64 +0x42E */
    s16 unk430;       /* N64 +0x430 */
    s16 unk432;       /* N64 +0x432 */
    s16 unk434;       /* N64 +0x434 */
    s16 unk436;       /* N64 +0x436 */
    s16 unk438;       /* N64 +0x438 */
    s16 unk43A;       /* N64 +0x43A */
    u8 unk43C;        /* N64 +0x43C */
    u8 unk43D;        /* N64 +0x43D */
    u8 unk43E;        /* N64 +0x43E */
    u8 unk43F;        /* N64 +0x43F */
    u8 unk440;        /* N64 +0x440 */
    u8 unk441;        /* N64 +0x441 */
    u8 unk442;        /* N64 +0x442 */
    u8 unk443;        /* N64 +0x443 */
    u8 unk444;        /* N64 +0x444 */
    u8 unk445;        /* N64 +0x445 */
    s32 unk448[4];    /* N64 +0x448 */
    s32 unk458[4];    /* N64 +0x458 */
    u8 unk468[4];     /* N64 +0x468 */
    u8 pad46C[0x7F8]; /* N64 +0x46C */
    s16 unkC58;       /* N64 +0xC58 */
    s16 unkC5A;       /* N64 +0xC5A */
    s16 unkC5C;       /* N64 +0xC5C */
    s16 unkC5E;       /* N64 +0xC5E */
    s16 unkC60;       /* N64 +0xC60 */
    s16 unkC62;       /* N64 +0xC62 */
    s16 unkC64;       /* N64 +0xC64 */
    s16 unkC66;       /* N64 +0xC66 */
    s16 unkC68;       /* N64 +0xC68 */
    s16 unkC6A;       /* N64 +0xC6A */
    s16 unkC6C;       /* N64 +0xC6C */
    s16 unkC6E;       /* N64 +0xC6E */
    s16 unkC70;       /* N64 +0xC70 */
    s16 unkC72;       /* N64 +0xC72 */
    s16 unkC74;       /* N64 +0xC74 */
    s16 unkC76;       /* N64 +0xC76 */
    s16 unkC78;       /* N64 +0xC78 */
    s16 unkC7A;       /* N64 +0xC7A */
    s16 unkC7C;       /* N64 +0xC7C */
    s16 unkC7E;       /* N64 +0xC7E */
    s16 unkC80;       /* N64 +0xC80 */
    s16 unkC82;       /* N64 +0xC82 */
    s16 unkC84;       /* N64 +0xC84 */
    s16 unkC86;       /* N64 +0xC86 */
    s16 unkC88;       /* N64 +0xC88 */
    s16 unkC8A;       /* N64 +0xC8A */
    s16 unkC8C;       /* N64 +0xC8C */
    s16 unkC8E;       /* N64 +0xC8E */
    s16 unkC90;       /* N64 +0xC90 */
    s16 unkC92;       /* N64 +0xC92 */
    s16 unkC94;       /* N64 +0xC94 */
    s16 unkC96[4];    /* N64 +0xC96 */
    s16 unkC9E[4];    /* N64 +0xC9E */
    s16 unkCA6;       /* N64 +0xCA6 */
    s16 unkCA8;       /* N64 +0xCA8 */
} Scene;
_Static_assert(offsetof(Scene, unk2B0) == OVL5_SCENE_PC_OFFSET(0x2B0) &&
                   offsetof(Scene, unk422) == OVL5_SCENE_PC_OFFSET(0x422) &&
                   offsetof(Scene, unk424) == OVL5_SCENE_PC_OFFSET(0x424) &&
                   offsetof(Scene, unk426) == OVL5_SCENE_PC_OFFSET(0x426) &&
                   offsetof(Scene, unk428) == OVL5_SCENE_PC_OFFSET(0x428) &&
                   offsetof(Scene, unk42A) == OVL5_SCENE_PC_OFFSET(0x42A) &&
                   offsetof(Scene, unk42C) == OVL5_SCENE_PC_OFFSET(0x42C) &&
                   offsetof(Scene, unk42E) == OVL5_SCENE_PC_OFFSET(0x42E) &&
                   offsetof(Scene, unk430) == OVL5_SCENE_PC_OFFSET(0x430) &&
                   offsetof(Scene, unk432) == OVL5_SCENE_PC_OFFSET(0x432) &&
                   offsetof(Scene, unk434) == OVL5_SCENE_PC_OFFSET(0x434) &&
                   offsetof(Scene, unk436) == OVL5_SCENE_PC_OFFSET(0x436) &&
                   offsetof(Scene, unk438) == OVL5_SCENE_PC_OFFSET(0x438) &&
                   offsetof(Scene, unk43A) == OVL5_SCENE_PC_OFFSET(0x43A) &&
                   offsetof(Scene, unk43C) == OVL5_SCENE_PC_OFFSET(0x43C) &&
                   offsetof(Scene, unk43D) == OVL5_SCENE_PC_OFFSET(0x43D) &&
                   offsetof(Scene, unk43E) == OVL5_SCENE_PC_OFFSET(0x43E) &&
                   offsetof(Scene, unk43F) == OVL5_SCENE_PC_OFFSET(0x43F) &&
                   offsetof(Scene, unk440) == OVL5_SCENE_PC_OFFSET(0x440) &&
                   offsetof(Scene, unk441) == OVL5_SCENE_PC_OFFSET(0x441) &&
                   offsetof(Scene, unk442) == OVL5_SCENE_PC_OFFSET(0x442) &&
                   offsetof(Scene, unk443) == OVL5_SCENE_PC_OFFSET(0x443) &&
                   offsetof(Scene, unk444) == OVL5_SCENE_PC_OFFSET(0x444) &&
                   offsetof(Scene, unk445) == OVL5_SCENE_PC_OFFSET(0x445) &&
                   offsetof(Scene, unk448) == OVL5_SCENE_PC_OFFSET(0x448) &&
                   offsetof(Scene, unk458) == OVL5_SCENE_PC_OFFSET(0x458) &&
                   offsetof(Scene, unk468) == OVL5_SCENE_PC_OFFSET(0x468) &&
                   offsetof(Scene, unkC58) == OVL5_SCENE_PC_OFFSET(0xC58) &&
                   offsetof(Scene, unkC5A) == OVL5_SCENE_PC_OFFSET(0xC5A) &&
                   offsetof(Scene, unkC5C) == OVL5_SCENE_PC_OFFSET(0xC5C) &&
                   offsetof(Scene, unkC5E) == OVL5_SCENE_PC_OFFSET(0xC5E) &&
                   offsetof(Scene, unkC60) == OVL5_SCENE_PC_OFFSET(0xC60) &&
                   offsetof(Scene, unkC62) == OVL5_SCENE_PC_OFFSET(0xC62) &&
                   offsetof(Scene, unkC64) == OVL5_SCENE_PC_OFFSET(0xC64) &&
                   offsetof(Scene, unkC66) == OVL5_SCENE_PC_OFFSET(0xC66) &&
                   offsetof(Scene, unkC68) == OVL5_SCENE_PC_OFFSET(0xC68) &&
                   offsetof(Scene, unkC6A) == OVL5_SCENE_PC_OFFSET(0xC6A) &&
                   offsetof(Scene, unkC6C) == OVL5_SCENE_PC_OFFSET(0xC6C) &&
                   offsetof(Scene, unkC6E) == OVL5_SCENE_PC_OFFSET(0xC6E) &&
                   offsetof(Scene, unkC70) == OVL5_SCENE_PC_OFFSET(0xC70) &&
                   offsetof(Scene, unkC72) == OVL5_SCENE_PC_OFFSET(0xC72) &&
                   offsetof(Scene, unkC74) == OVL5_SCENE_PC_OFFSET(0xC74) &&
                   offsetof(Scene, unkC76) == OVL5_SCENE_PC_OFFSET(0xC76) &&
                   offsetof(Scene, unkC78) == OVL5_SCENE_PC_OFFSET(0xC78) &&
                   offsetof(Scene, unkC7A) == OVL5_SCENE_PC_OFFSET(0xC7A) &&
                   offsetof(Scene, unkC7C) == OVL5_SCENE_PC_OFFSET(0xC7C) &&
                   offsetof(Scene, unkC7E) == OVL5_SCENE_PC_OFFSET(0xC7E) &&
                   offsetof(Scene, unkC80) == OVL5_SCENE_PC_OFFSET(0xC80) &&
                   offsetof(Scene, unkC82) == OVL5_SCENE_PC_OFFSET(0xC82) &&
                   offsetof(Scene, unkC84) == OVL5_SCENE_PC_OFFSET(0xC84) &&
                   offsetof(Scene, unkC86) == OVL5_SCENE_PC_OFFSET(0xC86) &&
                   offsetof(Scene, unkC88) == OVL5_SCENE_PC_OFFSET(0xC88) &&
                   offsetof(Scene, unkC8A) == OVL5_SCENE_PC_OFFSET(0xC8A) &&
                   offsetof(Scene, unkC8C) == OVL5_SCENE_PC_OFFSET(0xC8C) &&
                   offsetof(Scene, unkC8E) == OVL5_SCENE_PC_OFFSET(0xC8E) &&
                   offsetof(Scene, unkC90) == OVL5_SCENE_PC_OFFSET(0xC90) &&
                   offsetof(Scene, unkC92) == OVL5_SCENE_PC_OFFSET(0xC92) &&
                   offsetof(Scene, unkC94) == OVL5_SCENE_PC_OFFSET(0xC94) &&
                   offsetof(Scene, unkC96) == OVL5_SCENE_PC_OFFSET(0xC96) &&
                   offsetof(Scene, unkC9E) == OVL5_SCENE_PC_OFFSET(0xC9E) &&
                   offsetof(Scene, unkCA6) == OVL5_SCENE_PC_OFFSET(0xCA6) &&
                   offsetof(Scene, unkCA8) == OVL5_SCENE_PC_OFFSET(0xCA8),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x2B0];
    u16 unk2B0;
    u8 pad2B2[0x170];
    s16 unk422;
    s16 unk424;
    u16 unk426;
    s16 unk428;
    s16 unk42A;
    s16 unk42C;
    s16 unk42E;
    s16 unk430;
    s16 unk432;
    s16 unk434;
    s16 unk436;
    s16 unk438;
    s16 unk43A;
    u8 unk43C;
    u8 unk43D;
    u8 unk43E;
    u8 unk43F;
    u8 unk440;
    u8 unk441;
    u8 unk442;
    u8 unk443;
    u8 unk444;
    u8 unk445;
    s32 unk448[4];
    s32 unk458[4];
    u8 unk468[4];
    u8 pad46C[0x7EC];
    s16 unkC58;
    s16 unkC5A;
    s16 unkC5C;
    s16 unkC5E;
    s16 unkC60;
    s16 unkC62;
    s16 unkC64;
    s16 unkC66;
    s16 unkC68;
    s16 unkC6A;
    s16 unkC6C;
    s16 unkC6E;
    s16 unkC70;
    s16 unkC72;
    s16 unkC74;
    s16 unkC76;
    s16 unkC78;
    s16 unkC7A;
    s16 unkC7C;
    s16 unkC7E;
    s16 unkC80;
    s16 unkC82;
    s16 unkC84;
    s16 unkC86;
    s16 unkC88;
    s16 unkC8A;
    s16 unkC8C;
    s16 unkC8E;
    s16 unkC90;
    s16 unkC92;
    s16 unkC94;
    s16 unkC96[4];
    s16 unkC9E[4];
    s16 unkCA6;
    s16 unkCA8;
} Scene;
#endif

static inline s32 weightClass(u16 w) {
    s32 r;

    if (w < 0x38) {
        return 0;
    }
    if (w >= 0x38 && w < 0x83) {
        return 0;
    }
    if (w == 0x1F4 || w == 0x1F7) {
        return 0;
    }
    r = 1;
    if (w < 0x83 || w >= 0x12C) {
        r = (w == 0x1F5) ? 1 : 2;
    }
    return r;
}

void func_801247B4_ovl5(Scene *arg0) {
    s32 i;
    s32 w;

    arg0->unkC5A = arg0->unk422;
    arg0->unkC68 = arg0->unk424;
    arg0->unkC60 = arg0->unk426 * 2;
    arg0->unkC5E = arg0->unk428;
    arg0->unkC66 = arg0->unk42A;
    arg0->unkC6A = arg0->unk42C * 3;
    arg0->unkC6E = arg0->unk42E;
    arg0->unkC70 = arg0->unk430;
    arg0->unkC72 = arg0->unk432;
    arg0->unkC74 = arg0->unk434;
    arg0->unkC76 = arg0->unk436;
    arg0->unkC78 = arg0->unk436;
    arg0->unkC7A = arg0->unk438;
    arg0->unkC7E = arg0->unk43A;
    w = weightClass(arg0->unk2B0);
    arg0->unkC5C = w;
    w = arg0->unk2B0;
    if (w == 0x1F4) {
        w = 0x78;
    }
    if (w == 0x1F5) {
        w = 0x8C;
    }
    if (w == 0x1F6) {
        w = 0x12C;
    }
    if (w == 0x1F7) {
        w = 0x78;
    }
    w = w * 12 / 499;
    arg0->unkCA8 = w;
    arg0->unkC82 = arg0->unk43C;
    arg0->unkC84 = arg0->unk43D;
    arg0->unkC86 = arg0->unk43E;
    arg0->unkC88 = arg0->unk43F;
    arg0->unkC8A = arg0->unk440;
    arg0->unkC8C = arg0->unk441;
    arg0->unkC8E = arg0->unk442;
    arg0->unkC90 = arg0->unk443;
    arg0->unkC92 = arg0->unk444;
    arg0->unkC94 = arg0->unk445;
    for (i = 0; i < 4; i++) {
        if (*(arg0->unk468 + i) != 0) {
            arg0->unkC96[i] = 0;
            arg0->unkC9E[i] = 0;
        } else {
            arg0->unkC96[i] = arg0->unk448[i];
            arg0->unkC9E[i] = arg0->unk458[i];
        }
    }
}
