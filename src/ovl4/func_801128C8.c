#include "common.h"

typedef struct { s16 limit; s16 value; } Step;
typedef struct { s16 limit; f32 value; } StepF;
typedef struct {
    char pad0[9];
    s8 unk9;
    s8 unkA;
} Move;
typedef struct {
    char pad0[2];
    s8 unk2;
    char pad3[3];
    s8 unk6;
    s8 unk7;
    char pad8[0xD];
    s8 unk15;
    char pad16[0x1E];
    s32 unk34;
} Looks;
typedef struct Man {
    char pad0[0x48];
    s32 unk48;
    char pad4C[0xC];
    s32 unk58;
    char pad5C[0x1C];
    s32 unk78;
    char pad7C[0x32];
    s16 unkAE;
    char padB0[4];
    s16 unkB4;
    char padB6[0x2E];
    s8 unkE4;
    char padE5[9];
    u8 unkEE;
    char padEF[0x1F5];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x28];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */

extern Step D_801461F4[];
extern Step D_8014620C[];
extern StepF D_80146224[];
extern Step D_8014624C[];
extern StepF D_80146264[];
#ifdef TARGET_PC
/* PC: D_80146270 names an address inside the object at D_80146264: the second number of its second row. The code reads
 * it with 1 to 5, the five numbers behind that row. */
#define D_80146270 ((f32 *)((uptr)D_80146264 + 0xC))
#else
extern f32 D_80146270[];
#endif
extern s8 D_80146288[];
extern Step D_8014628C[][5];
extern Step D_801462F0[];
extern Step D_80146304[];
extern s8 D_8014631C[];

s32 func_8011CD3C(Man *);
s32 func_8012E040(s32);

s32 func_801128C8(Man *arg0, Man *arg1, int kind) { /* int, not s32: the call with 8 at the end of case 1 becomes a jump only then */
    s32 level = func_8011CD3C(arg0);
    s32 chance;
    s32 diff;
    s32 i;

    switch (kind) {
    case 0:
        for (i = 0;; i++) {
            if (arg0->unkAE >= D_801461F4[i].limit) {
                chance = D_801461F4[i].value;
                break;
            }
        }
        break;
    case 1:
        diff = (s8)(SLOT_PTR(Looks, arg0->unk2E4)->unk15 / 3) - (s8)(SLOT_PTR(Looks, arg1->unk2E4)->unk15 / 3);
        for (i = 0;; i++) {
            if (arg0->unkAE >= D_8014620C[i].limit) {
                chance = D_8014620C[i].value;
                if (diff > 0) {
                    chance *= 2;
                }
                if (arg1->unk78 & 4) {
                    level = func_8011CD3C(arg0);
                    if (level >= 0xC0) {
                        chance *= 4;
                    } else if (level >= 0x80) {
                        chance *= 2;
                    }
                }
                break;
            }
        }
        if (SLOT_PTR(Looks, arg0->unk2E4)->unk34 & 0x1000) {
            return func_801128C8(arg0, arg1, 8);
        }
        break;
    case 2:
        if (arg0->unkEE & 4) {
            return 0;
        }
        for (i = 0;; i++) {
            if (level >= D_80146224[i].limit) {
                chance = D_80146224[i].value;
                break;
            }
        }
        break;
    case 3:
        for (i = 0;; i++) {
            if (arg0->unkAE >= D_8014624C[i].limit) {
                chance = D_8014624C[i].value;
                break;
            }
        }
        break;
    case 4:
        chance = 15 - SLOT_PTR(Move, arg0->unk310)->unk9 - SLOT_PTR(Looks, arg1->unk2E4)->unk2 - (s16)(arg0->unkAE / 30);
        chance = 1.0 / chance * 1000.0;
        break;
    case 5:
        if (func_8011CD3C(arg1) >= 25) {
            chance = 0;
        } else {
            chance = D_80146270[SLOT_PTR(Move, arg0->unk310)->unkA];
        }
        break;
    case 6:
        chance = D_80146288[SLOT_PTR(Looks, arg0->unk2E4)->unk7] + (arg0->unk58 - 1) * 6;
        chance = 1.0 / (f32)chance * 1000.0;
        break;
    case 7:
        if (arg0->unkEE & 4) {
            return 0;
        }
        for (i = 0;; i++) {
            if (level >= D_80146264[i].limit) {
                chance = (f32)((100 - arg0->unkAE) / 40) / D_80146264[i].value * 1000.0;
                break;
            }
        }
        break;
    case 8:
        chance = arg1->unkAE - arg0->unkAE;
        if (chance < 0) {
            chance = 0;
        }
        chance = 500 - chance * 10;
        break;
    case 9:
        chance = 1.0 / (4 - SLOT_PTR(Looks, arg0->unk2E4)->unk6) * 1000.0;
        break;
    case 10:
        if (arg0->unkEE & 4) {
            chance = 1000;
        } else {
            diff = (s8)(SLOT_PTR(Looks, arg1->unk2E4)->unk15 / 3) - (s8)(SLOT_PTR(Looks, arg0->unk2E4)->unk15 / 3);
            if (diff >= 0) {
                diff++;
            } else {
                diff = 0;
            }
            level = func_8011CD3C(arg1);
            for (i = 0;; i++) {
                if (level >= D_8014628C[diff][i].limit) {
                    chance = D_8014628C[diff][i].value;
                    break;
                }
            }
        }
        break;
    case 11:
        for (i = 0;; i++) {
            if (arg0->unkAE >= D_801462F0[i].limit) {
                chance = D_801462F0[i].value;
                break;
            }
        }
        break;
    case 12:
#ifdef TARGET_PC
        /* PC: unkB4 can be below 0, which no row of the table takes. The N64 then goes on through the numbers behind
         * the table, and the first pair it takes there gives 0. The PC has other variables there. */
        if (arg0->unkB4 < 0) {
            chance = 0;
            break;
        }
#endif
        for (i = 0;; i++) {
            if (arg0->unkB4 >= D_80146304[i].limit) {
                chance = D_80146304[i].value;
                break;
            }
        }
        break;
    case 13:
        chance = 700;
        break;
    case 14:
        chance = 500;
        break;
    case 15:
        chance = 600;
        break;
    case 16:
    case 17:
    case 18:
        chance = arg0->unkE4 * 100;
        break;
    case 19:
        chance = (D_8014631C[arg0->unk48] + ((s16)(arg1->unkAE / 5) - (s16)(arg0->unkAE / 5))) * 10;
        break;
    }
    if (chance > 1000) {
        chance = 1000;
    }
    if (chance < 0) {
        chance = 0;
    }
    return func_8012E040(chance);
}
