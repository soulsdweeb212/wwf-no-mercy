#include "common.h"

typedef struct {
    u16 key;
    u16 v[2];
} Unk800F8F70;

#ifdef TARGET_PC
/* PC: D_80159F68 is overlay 3's menu screen 23 (D_80158360_ovl3, MenuScreen), which this function reaches only beside
 * overlay 3 (pc_rules 3.8 and 3.9); its +0x14 (MenuEntry records, 0xA0 bytes each on the PC) lies at +0x18. */
typedef MenuEntry Elem;
typedef MenuScreen Unk80159F68;
#define D_80159F68 (D_80158360_ovl3[23])
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u8 pad62[0x26];
} Elem;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[4];
    s16 unkA;
    u8 padC[8];
    Elem *unk14;
} Unk80159F68;
#endif

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} Unk80097EC0;

extern Unk80097EC0 D_80097EC0;
extern Unk800F8F70 D_800F8F70[];
#ifndef TARGET_PC /* on PC, D_80159F68 is overlay 3's menu screen 23 (above) */
extern Unk80159F68 D_80159F68;
#endif
#ifdef TARGET_PC
/* PC: D_80159F6C is the field +4 of the record D_80159F68, the only variable there (docs/port.md, "Names inside other
 * objects"). */
#define D_80159F6C D_80159F68.unk4
#else
extern s16 D_80159F6C;
#endif

/* func_800EBB68_ovl1 - name: setRunStep(step)
 *
 * Sets the run's step (run record +0x16) to step, and for the row of D_800F8F70 whose key is step (rows of a key and
 * two values, ended by the key 0xC) sets the first two of the screen elements that D_80159F68 + 0x14 points to: a
 * value goes into +0x60 with the low four bits of +0x4A cleared, or, when the value is 0, bit 0 of +0x4A is set.
 * Always sets bit 0 of the third element's +0x4A, sets D_80159F68 + 0xA by the step (2 gives 1, 0 gives 2, others 0)
 * and clears D_80159F6C (D_80159F68 + 4).
 *
 * Terms:
 *   run          a series of matches that overlay 1 leads the player through, match by match (inferred).
 *   run record   D_80097EC0, 0x118 bytes of the main program's memory: flags of the game mode at +0, and the state
 *                of the run (its kind at +0x11, the current match at +0x14 and +0x54, its step at +0x16, ...).
 *   element      0x88 bytes of a screen's layout.
 *
 * Worth knowing:
 *   - D_80159F68 lies in memory that the second overlay slot uses (overlay 3's, on the run's screens; inferred).
 *   - That bit 0 of +0x4A hides an element is inferred.
 */
void func_800EBB68_ovl1(s32 arg0) {
    Unk800F8F70 *p = D_800F8F70;
    Unk80159F68 *s;
    Elem *e;
    s32 i;

    D_80097EC0.unk16 = arg0;
    s = &D_80159F68;
    e = s->unk14;
    for (; p->key != 0xC; p++) {
        if (p->key == arg0) {
            for (i = 0; i < 2; i++, e++) {
                if (p->v[i] != 0) {
                    e->unk60 = p->v[i];
                    e->unk4A &= 0xFFF0;
                } else {
                    e->unk4A |= 1;
                }
            }
            break;
        }
    }
    s->unk14[2].unk4A |= 1;
    if (arg0 == 2) {
        s->unkA = 1;
    } else {
        if (arg0 == 0) {
            s->unkA = 2;
        } else {
            s->unkA = 0;
        }
    }
    D_80159F6C = 0;
}
