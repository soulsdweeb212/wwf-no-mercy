#include "common.h"

typedef struct {
    u8 pad0[0x2F4];
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u8 pad302[0x16];
} Man;

extern Man *D_80106128;
extern s32 D_80106620[];
extern s32 D_801066DC;
extern s32 D_80156950;
extern s32 D_80105814;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801056A8, overlay 1's array of four words; D_801056AC is its second word (pc_rules 3.8). */
#define D_801056AC D_801056A8[1]
#else
extern s32 D_801056A8;
extern s32 D_801056AC;
#endif
void func_8011AF4C_ovl3(s32, s32);
void func_8011AD70_ovl3(s32, s32);
void func_8011AF08_ovl3(s32);
void func_80012994(s16, s16, s16);

/* func_8011B190_ovl3 - name: stepMenuWrestler(index)
 *
 * Chooses menu wrestler `index`'s next animation in a menu with several states (D_801066DC & 0xF, the leader's state
 * in D_80156950): when its animation ends the state moves on, the others follow the leader (wrestler 0), each one's
 * wait (D_80106620[index]) counts down, and the animation becomes D_801056A8 + index, D_801056A8 + 1 or
 * D_801056AC + index + (state - 1) * 2. A new animation restarts it (+0x300); otherwise its frame is shown
 * (func_80012994).
 *
 * Terms:
 *   menu wrestler  one of the 0x318-byte records at D_80106128 (overlay 1): a wrestler shown in the menus.
 *
 * Worth knowing:
 *   - D_801056A8 and D_801056AC are the first two of overlay 1's four words at D_801056A8.
 *   - The meanings of the states are inferred.
 */
void func_8011B190_ovl3(s32 arg0) {
    Man *man;
    s32 state;
    s32 anim;
    s32 *waits;
    s32 *wait;
    s32 *p;

    state = D_801066DC & 0xF;
    waits = D_80106620;
    man = &D_80106128[arg0];
    wait = &waits[arg0];
    anim = man->unk2FE;
    if (*wait >= -1) {
        if (arg0 == 0) {
            D_80156950 = state;
            if (man->unk2F6 >= man->unk2FA) {
                if (D_80105814 & 0x01000000) {
                    state ^= 1;
                } else if (D_801056AC != 0) {
                    state++;
                    if (state >= 3) {
                        state = 0;
                    }
                }
                if (man->unk2F6 == man->unk2FA) {
                    if (state == 0) {
                        func_8011AF4C_ovl3(arg0, 0);
                        func_8011AD70_ovl3(arg0, 0);
                    }
                    D_80106620[0] = D_80106620[1] = D_80106620[2] = 1;
                } else {
                    D_801066DC = (D_801066DC & 0xFF0) + state;
                }
            }
        } else if (man->unk2F6 >= man->unk2FA) {
            if (*wait == 0 && man->unk2FA < D_80106128->unk2FA) {
                if (man->unk2F6 == man->unk2FA) {
                    func_8011AF4C_ovl3(arg0, 1);
                } else {
                    func_8011AF08_ovl3(arg0);
                    *wait = -1;
                    anim = -9;
                }
            }
        } else if (D_80106128->unk2F6 < man->unk2F6) {
            man->unk2F6 = D_80106128->unk2F6;
        }
    } else {
        func_8011AF4C_ovl3(arg0, 0);
        state = 0;
        man->unk2F6 = 0;
        *wait = 0;
    }
    p = D_80106620;
    p += arg0;
    if (*p > 0) {
        (*p)--;
        if ((D_801056AC != 0 && state == 2) || state == 0) {
            func_8011AF4C_ovl3(arg0, 0);
        }
    } else if (*p == 0) {
#ifdef TARGET_PC
        /* PC: the N64 C reads D_801056A8's first word by the array's name; here it is D_801056A8[0]. */
        if (state != 0) {
            if (D_80105814 & 0x01000000) {
                anim = D_801056A8[0] + 1;
            } else {
                anim = D_801056AC + arg0 + (state - 1) * 2;
            }
        } else {
            anim = D_801056A8[0] + arg0;
        }
#else
        if (state != 0) {
            if (D_80105814 & 0x01000000) {
                anim = D_801056A8 + 1;
            } else {
                anim = D_801056AC + arg0 + (state - 1) * 2;
            }
        } else {
            anim = D_801056A8 + arg0;
        }
#endif
    }
    if (man->unk2FE != anim) {
        man->unk2FE = anim;
        if (state != 0) {
            man->unk300 = 1;
        } else {
            man->unk300 = 0;
        }
    } else if (man->unk2F6 != man->unk2F8) {
        man->unk2F8 = man->unk2F6;
        func_80012994(arg0, man->unk2F4, man->unk2F6);
    }
}
