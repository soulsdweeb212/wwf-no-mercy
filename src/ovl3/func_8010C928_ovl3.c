#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_801581C0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_801581C0 D_801581C0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry and MenuScreen. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    u8 pad4C[8];
    s16 unk54;
    u8 pad56[0xC];
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    u8 pad0[0x101];
    s8 unk101;
    u8 pad102[2];
    s32 unk104;
    u16 unk108;
    s16 unk10A;
    u8 pad10C[8];
    s16 unk114;
} Game;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

extern s16 D_800457A4;
extern s32 D_800457AC;
#ifdef TARGET_PC /* PC: the s32 at D_800A84F0 + 0x23C is the variable D_800A872C (as func_800E91A0_ovl1) */
extern s32 D_800A872C;
#else
extern S800A84F0 D_800A84F0;
#endif
extern Game D_800A9478;
extern s32 D_800BD948; /* D_800BD930 + 0x18 */
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801064B0[4], one entry for each wrestler on screen; the N64's names of entries 1 to 3
 * reach them through the array (pc_rules 3.8), and entry 0 is written [0] below. */
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#else
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
#endif
extern s32 D_80147F20;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern s16 D_801581C0;
extern s32 D_8015B9E4;
void func_800E5A44_ovl1(s32);
s32 func_800ED28C_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_8010ABA0_ovl3(void);
s32 func_8010B1C8_ovl3(s32);
s32 func_8012E2F4_ovl3(s32);
s32 func_80130718_ovl3(void);
void func_801337A8_ovl3(s32);
void func_80135728_ovl3(s32);
s32 func_80136784_ovl3(s32);
s32 func_8013ABD0_ovl3(void);

/* func_8010C928_ovl3 - name: afterSlotChosen()
 *
 * After a wrestler is chosen for a match slot: counts the slot (D_800BD948 + 1) and, by game mode, either starts what
 * comes next when enough slots are filled (overlay 1's run, func_800ED28C_ovl1; a match, 0x19; the run of matches,
 * func_80130718_ovl3; ...) or, when nothing starts, stays on the wrestler list, turning to the other list (0x1A, 0x1B)
 * when the next slot is on another side (func_8010B1C8_ovl3). Clears the wrestlers on screen and returns the screen to
 * show.
 *
 * Terms:
 *   game mode    func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 */
s32 func_8010C928_ovl3(void) {
    s32 r;
    s32 n;
    Part *p;
    s32 side;
    Part *q;
    s32 next;
    s32 ok;
    s32 count;

    n = func_8010ABA0_ovl3();
    r = -1;
    count = D_800BD948;
    p = &D_80158360[D_800457A4].unk14[D_80158360[D_800457A4].unk4];
    side = D_8015B9E4;
    p->unk54 = 0xFF;
    p->unk48 = 0;
    q = &D_80158360[38].unk14[9];
    D_800BD948 = count + 1;
    switch (func_801091F0_ovl3()) {
    case 12:
        func_800E5A44_ovl1(p->unk62);
        r = func_800ED28C_ovl1();
        break;
    case 1:
        if (n >= D_800A9478.unk10A) {
            func_80135728_ovl3(1);
            func_80136784_ovl3(0);
            D_800457AC = D_800A9478.unk114;
            if ((D_800A9478.unk104 & 0x60000) || D_800457AC == 4) {
                r = 0x19;
            } else {
                r = func_8012E2F4_ovl3(1);
            }
        }
        break;
    case 7:
        if (n != 0) {
            func_80135728_ovl3(1);
            func_80136784_ovl3(0);
            r = 0x2A;
        }
        break;
    case 3:
        if (n >= D_800A9478.unk10A) {
            q->unk4A |= 2;
            r = func_80130718_ovl3();
        }
        break;
    case 2:
        if (n >= D_800A9478.unk10A) {
            func_801337A8_ovl3(0);
            func_80135728_ovl3(1);
            func_80136784_ovl3(0);
#ifdef TARGET_PC /* PC: D_800A872C, as above */
            D_800A872C = 0x74;
#else
            D_800A84F0.unk23C = 0x74;
#endif
            D_801581C0 = func_8013ABD0_ovl3();
        }
        break;
    case 8:
        ok = 0;
        if (D_800A9478.unk101 == 1) {
            ok = n == 2;
        } else if (n == 1) {
            ok = 1;
        }
        if (ok) {
            r = func_800ED28C_ovl1();
        }
        break;
    default:
        if (n >= D_800A9478.unk10A) {
            func_80135728_ovl3(1);
            func_80136784_ovl3(0);
            r = 0x19;
        }
        break;
    }
    if (r < 0) {
        next = func_8010B1C8_ovl3(D_800BD948);
        D_8015B9E4 = next;
        if (side != next) {
            D_80147F20 = 0;
#ifdef TARGET_PC /* PC: entry 0 of the array D_801064B0 by index, as above */
            D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -1;
#else
            D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
#endif
            r = (D_800457A4 == 0x1A) ? 0x1B : 0x1A;
        } else {
            r = D_800457A4;
        }
    } else {
#ifdef TARGET_PC /* PC: entry 0 of the array D_801064B0 by index, as above */
        D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -1;
#else
        D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
#endif
    }
    return r;
}
