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
    s16 unk26E;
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
    s16 unk302;
    u8 pad304[4];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u16 unk10;
    u16 unk12;
} Key;

typedef struct {
    Key *unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    u16 unk18;
    u8 pad1A[2];
} Evt;
#ifdef TARGET_PC
/* PC: the path record's layout on the PC (port/game_vars_devboot.tsv, D_8014B6B8): x at +8, the step at +0x18, 0x20
 * bytes a record. */
_Static_assert(offsetof(Evt, unk4) == 0x8 && offsetof(Evt, unk14) == 0x18 && sizeof(Evt) == 0x20,
               "Evt follows D_8014B6B8's PC layout");
#endif

void func_800E6020_ovl1(s32, f32 *, s32);
void func_80117D04_ovl2(s32, Obj *, Evt *, s32);
extern Obj *D_80106128;
extern Evt D_8014B6B8[4];

/* func_80117DA8_ovl2 - name: updateWrestlerPaths()
 *
 * For each of the four wrestlers whose path record (D_8014B6B8) holds a script, advances the script by a frame: after
 * the step's frame count it moves to the next step, which can set his place, his animation (+0x2FE) and how he moves
 * (+0x300); func_80117D04_ovl2 applies it. A wrestler without a script gets +0x308 = 0x80.
 *
 * Worth knowing:
 *   - The script word of D_8014B6B8 is a number or an address; the N64 tells an address by its sign.
 */
void func_80117DA8_ovl2(void) {
    Obj *p;
    Evt *q;
    Key *k;
    s32 i;
    s32 n;
    s32 f;
    s32 flags;

    for (i = 0, p = D_80106128, q = D_8014B6B8; i < 4; i++, p++, q++) {
#ifdef TARGET_PC
        /* PC: the word holds a script's address, which the N64 tells by its sign (port_decls.h, scene_word_is_address).
         * */
        if (scene_word_is_address((uptr)q->unk0)) {
#else
        if ((s32)q->unk0 < 0) {
#endif
            if (q->unk14 < 0) {
                p->unk300 = 0;
                q->unk16 = 1;
                p->unk2F8 = -1;
                p->unk2F2 = 0;
                k = q->unk0;
                n = 1;
            } else {
                p->unk300 = 2;
                k = &q->unk0[q->unk14];
                func_80117D04_ovl2(i, p, q, 0);
                if (!(k->unk10 & 0x100)) {
                    q->unk18++;
                    if (q->unk18 >= p->unk2FA) {
                        q->unk18 = 0;
                        p->unk2F8 = 0;
                    }
                }
                p->unk2F6 = q->unk18;
                n = k->unk6;
            }
            if (n != 0) {
                if (n < 0) {
                    n = p->unk2FA - k->unk2;
                }
                if (q->unk16 >= n) {
                    f = 0;
                    flags = 0;
                    q->unk14++;
                    q->unk16 = 0;
                    if (q->unk14 != 0 && !(k->unk10 & 0x8000)) {
                        func_800E6020_ovl1(i, &q->unk4, 0);
                        flags = k->unk10;
                        f = 1;
                    }
                    k = &q->unk0[q->unk14];
                    if (flags & 0x8000) {
                        p->unk300 = 0;
                        q->unk4 = k->unk8;
                        q->unk8 = k->unkA;
                        q->unkC = k->unkC;
                        q->unk10 = k->unkE;
                        f = 1;
                    }
                    if (k->unk10 & 0x2000) {
                        p->unk300 = 2;
                    }
                    if (k->unk10 & 0x1000) {
                        p->unk300 = 0;
                    }
                    if (k->unk10 & 0x200) {
                        q->unk10 = k->unkE;
                        f = 1;
                    } else if (k->unk10 & 0x4000) {
                        q->unk4 = k->unk8;
                        q->unk8 = k->unkA;
                        q->unkC = k->unkC;
                        q->unk10 = k->unkE;
                        f = 1;
                    }
                    if (f != 0) {
                        func_80117D04_ovl2(i, p, q, 1);
                    }
                    p->unk2FE = k->unk4;
                    if (p->unk2F2 != p->unk2FE) {
                        p->unk2F2 = p->unk2FE;
                        p->unk302 = p->unk2F4;
                        p->unk2F6 = q->unk18 = k->unk2;
                        p->unk2F8 = 0;
                    }
                }
            }
            q->unk16++;
        } else {
            p->unk308 = 0x80;
        }
    }
}
