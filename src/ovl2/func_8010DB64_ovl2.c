#include "common.h"
#ifdef TARGET_PC
/* PC: the rows of D_8012588C are port_decls.h's WrestlerAction. */
typedef WrestlerAction Unk8012588C;
#else
typedef struct 
{
  u16 unk0;
  u16 unk2;
} Unk8012588C;
#endif
extern s32 D_80104CD8[4];
extern s32 D_801056E0;
extern s32 D_801064B0[4];
extern s32 D_80106660[4];
extern Unk8012588C D_8012588C[];
extern u16 D_80133C48;
extern s16 D_80133C8E[4];
extern s16 D_80133C96[4];
extern s16 D_8015CCCC[4];
/* func_8010DB64_ovl2 - name: setScreenSlots()
 *
 * Fills the screen's four slots from the lists D_80133C8E (ids) and D_80133C96 (costumes): first all four and
 * D_801056E0 become -12; then an empty entry gives the slot -1, others the id into D_801064B0 and the costume into
 * D_80106660. A slot whose bit is set in D_80133C48 also gets its action's flags (row D_8015CCCC[slot] of
 * D_8012588C: its +2 & 0x1F in bits 3 to 7 of D_80106660, when +2 & 0x3F is not 0) and the action's first number in
 * D_80104CD8;
 * the others flag 0x8000 in D_801064B0.
 */
void func_8010DB64_ovl2(void) {
    Unk8012588C *p;
    s32 i;
    s32 flags;

    D_801056E0 = D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = -12;
    for (i = 0, flags = D_80133C48; i < 4; i++) {
        if (D_80133C8E[i] != 0) {
            D_801064B0[i] = D_80133C8E[i];
            D_80106660[i] = D_80133C96[i];
            if ((flags >> i) & 1) {
                p = &D_8012588C[D_8015CCCC[i]];
                if (p->unk2 & 0x3F) {
                    D_80106660[i] |= (p->unk2 & 0x1F) << 3;
                }
                D_80104CD8[i] = p->unk0;
            } else {
                D_801064B0[i] |= 0x8000;
            }
        } else {
            D_801064B0[i] = -1;
        }
    }
}
