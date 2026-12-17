#include "common.h"

typedef struct { s16 a; s8 b; s8 c; s8 d; } Ent;
extern u16 D_800477FC[];
extern u8 D_8004795C[];
extern Ent *D_80104D28;
extern u8 *D_80105818;
extern s16 *D_80106520;
extern u16 *D_8010665C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80005EFC (three addresses, s32s on the N64) */
void func_80005EFC(s32, Ent *, s32, s16 *);
#endif
void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares overlay 1's functions under their own names (func_800E74B8_ovl1 ...) */
s16 func_800E74B8(u8, s16);
void func_800E76D0(s32, s32);
void func_800E7B54(u8 *, u8 *);
s32 func_800E7BF8(s32, u8 *);
#endif

/* func_8000ABC8 - name: unpackWrestlerMoves(record, wantValue, which)
 *
 * Reads a wrestler's moves out of his record (func_8000B5E8's, 216 bytes) into overlay 1's tables (inferred: moves).
 * func_80005EFC fills the 0x124 six-byte entries at D_80104D28 and the values at D_80106520 from the record and its
 * last 0x20 bytes (+0xB8). With wantValue set it returns D_80106520[which]. Otherwise it sets up the move groups
 * (func_800E76D0_ovl1), builds D_8010665C: for each id of the list D_8004795C, the move's number among the wrestler's
 * groups (func_800E74B8_ovl1) with bits 13 to 15 from the entry's three flags, fills the table D_80105818 from it
 * (func_800E7B54_ovl1) and returns that table's entry `which` (func_800E7BF8_ovl1).
 *
 * Worth knowing:
 *   - It calls overlay 1's functions by address and uses overlay 1's variables: it runs only while overlay 1 is
 *     loaded. func_8000AD94 and func_8000ADC8, its callers, are called from overlays 1, 2 and 3.
 */
#ifdef TARGET_PC
/* PC: the record is an address, an s32 on the N64: func_8000B5E8's result, which func_8000AD94 and func_8000ADC8 pass
 * on. The N64 code calls overlay 1's functions by their addresses and uses overlay 1's variables D_80104D28,
 * D_80105818, D_80106520 and D_8010665C: only overlay 1 has them, so the PC calls the _ovl1 functions by name
 * (pc_rules.md 3.14). This runs only while overlay 1 is loaded (func_8000AD94 and func_8000ADC8 are called from
 * overlays 1, 2 and 3). */
s32 func_8000ABC8(u8 *record, s32 arg1, s32 arg2) {
    u8 *p;
    Ent *e;
    u8 id;
    u16 *table;

    bzero(D_80104D28, 0x6D8);
    bzero(D_80106520, 0x37);
    func_80005EFC(record, D_80104D28, record + 0xB8, D_80106520);
    if (arg1 != 0) {
        return D_80106520[arg2];
    }
    func_800E76D0_ovl1(0, 0);
    bzero(D_8010665C, 0x160);
    p = D_8004795C;
    do {
        id = *p;
        e = &D_80104D28[D_800477FC[id]];
        D_8010665C[id] = func_800E74B8_ovl1(id, e->a);
        if (e->b != 0) {
            D_8010665C[id] |= 0x2000;
        }
        if (e->c != 0) {
            D_8010665C[id] |= 0x4000;
        }
        if (e->d != 0) {
            D_8010665C[id] |= 0x8000;
        }
        p++;
    } while (*p != 0);
    bzero(D_80105818, 0x248);
    /* D_80105818 holds 16-bit entries, which func_800E7B54_ovl1 writes and func_800E7BF8_ovl1 reads; this file
     * declares it u8 *. */
    table = (u16 *)D_80105818;
    func_800E7B54_ovl1(D_8004795C, table);
    return func_800E7BF8_ovl1(arg2, table);
}
#else
s32 func_8000ABC8(s32 arg0, s32 arg1, s32 arg2) {
    u8 *p;
    Ent *e;

    bzero(D_80104D28, 0x6D8);
    bzero(D_80106520, 0x37);
    func_80005EFC(arg0, D_80104D28, arg0 + 0xB8, D_80106520);
    if (arg1 != 0) {
        return D_80106520[arg2];
    }
    func_800E76D0(0, 0);
    bzero(D_8010665C, 0x160);
    p = D_8004795C;
    do {
        e = &D_80104D28[D_800477FC[*p]];
        D_8010665C[*p] = func_800E74B8(*p, e->a);
        if (e->b != 0) {
            D_8010665C[*p] |= 0x2000;
        }
        if (e->c != 0) {
            D_8010665C[*p] |= 0x4000;
        }
        if (e->d != 0) {
            D_8010665C[*p] |= 0x8000;
        }
        p++;
    } while (*p != 0);
    bzero(D_80105818, 0x248);
    func_800E7B54(D_8004795C, D_80105818);
    return func_800E7BF8(arg2, D_80105818);
}
#endif
