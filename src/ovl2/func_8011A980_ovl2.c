#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    u16 unk26A;
    s16 unk26C;
    u16 unk26E;
    u8 pad270[0x78];
    s8 unk2E8;
    u8 pad2E9[9];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

typedef struct {
    u16 unk0;
    u8 pad2[6];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u16 unk10;
    u16 unk12;
} Src;

typedef struct {
    Src *unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
} Evt;
#ifdef TARGET_PC
/* PC: the path record's layout on the PC (port/game_vars_devboot.tsv, D_8014B6B8): x at +8, the step at +0x18, 0x20
 * bytes a record. */
_Static_assert(offsetof(Evt, unk4) == 0x8 && offsetof(Evt, unk14) == 0x18 && sizeof(Evt) == 0x20,
               "Evt follows D_8014B6B8's PC layout");
#endif

typedef struct {
    u8 pad0[0xC];
    Src *unkC[4];
} Unk8016CDB8;

void func_80110398_ovl2(s32);
void func_80117D04_ovl2(s32, Obj *, Evt *, s32);
extern Obj *D_80106128;
extern Evt D_8014B6B8[4];
extern Unk8016CDB8 *D_8016CDB8;

/* func_8011A980_ovl2 - name: startWrestlerScripts()
 *
 * For each wrestler, from the current scene's word: none (+0x308 = 0x80); a number, whose bits 0 to 11 become his
 * animation and bits 12 and 13 his flags; or a script, whose first step sets his place, flags and animation.
 */
void func_8011A980_ovl2(void) {
    Obj *p;
    Evt *q;
    Src *s;
    s32 i;

    for (i = 0, p = D_80106128, q = D_8014B6B8; i < 4; i++, p++, q++) {
        s = D_8016CDB8->unkC[i];
        q->unk0 = s;
        if (s == NULL) {
            p->unk308 = 0x80;
#ifdef TARGET_PC
        /* PC: the word is a number, not a script's address, which the N64 tells by its sign (port_decls.h,
         * scene_word_is_address); its two codes are read from the number. */
        } else if (!scene_word_is_address((uptr)s)) {
            uptr code = (uptr)s;
            p->unk268 = code & 0xFFF;
            p->unk26E = ((code >> 12) & 3) | 0x8000;
#else
        } else if ((s32)s >= 0) {
            p->unk268 = (s32)s & 0xFFF;
            p->unk26E = (((u32)s >> 12) & 3) | 0x8000;
#endif
            p->unk2FE = -5;
            p->unk2F2 = -5;
            p->unk2F6 = 0;
            p->unk308 = 0x80;
        } else {
            p->unk26E = (s->unk10 & 0xF0) | 0x8000 | s->unk12;
            q->unk4 = q->unk0->unk8;
            q->unk8 = q->unk0->unkA;
            q->unkC = q->unk0->unkC;
            q->unk10 = q->unk0->unkE;
            p->unk308 = 4;
            func_80117D04_ovl2(i, p, q, 1);
            if (p->unk268 != q->unk0->unk0) {
                p->unk268 = q->unk0->unk0;
                p->unk26E = q->unk0->unk12 & 0xF;
                p->unk308 |= 0x80;
            } else {
                func_80110398_ovl2(i);
                p->unk30C = 1;
            }
        }
    }
}
