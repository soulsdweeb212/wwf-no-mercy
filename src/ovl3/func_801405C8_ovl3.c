#include "common.h"

typedef struct {
    u8 unk0[0x15];
    u8 unk15[0xB];
    u8 unk20[0x11];
    u8 unk31[0x17];
    s16 unk48;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
} Info; /* 0x4E */

typedef struct {
    u8 unk0[0xB8];
    u8 unkB8[0x20];
} Moves; /* 0xD8 */

void bzero(void *, s32);
void bcopy(void *, void *, s32);
void func_8000B168(void);
void func_8000B1C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares these five functions */
void func_8000B834(s32, s32, Info *);
void func_8000B914(s32, Moves *);
Info *func_8000B530(s32, s32);
Moves *func_8000B5E8(s32);
void func_8001AC44(u8 *, u8 *);
#endif
u8 *func_800E6DDC_ovl1(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E7904_ovl1 */
void func_800E7904_ovl1(void *, Moves *);
#endif
void func_800E7A5C_ovl1(u16 *, u8 *);
void func_800E7AA4_ovl1(u16 *, u8 *);
extern Info *D_80106618;
extern Info *D_80106510;
extern Moves *D_80106148;
extern u16 *D_80158334;
extern void *D_8015B924;
extern u8 *D_8015B898;

/* func_801405C8_ovl3 - name: loadWrestlerIntoEditor(code, costume, into, parts)
 *
 * Loads parts of wrestler code into the editor's buffers: his record and four costumes from the save data
 * (func_8000B914 / func_8000B834 with bit 0x80 of parts) or from memory (func_8000B5E8 / func_8000B530); bit 0 copies
 * the costumes' names (+0x00, 0x15 bytes; +0x15, 0xB), bit 1 their looks (+0x31, 0x17), bits 3 and 4 the move values
 * 0 to 0x28 and 0x29 to 0x35 into D_80158334. Costume -1 means all four; into >= 0 writes them all to buffer into & 3.
 * Then packs the values back (func_800E7A5C_ovl1, func_800E7904_ovl1), unpacks the current costume's looks
 * (func_8001AC44) and copies them to overlay 1's parts (func_800E6DDC_ovl1(0), 0x3F bytes).
 */
void func_801405C8_ovl3(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Info info[4];
    Moves moves;
    u16 ids[0x36];
    s32 from;
    s32 to;
    s32 i;
    s32 j;
    s32 k;
    s32 end;

    bzero(info, sizeof(Info));
    bzero(&moves, sizeof(moves));
    bzero(ids, sizeof(ids));
    if (arg1 < 0) {
        from = 0;
        to = 4;
    } else {
        from = arg1;
        to = from + 1;
    }
    if (arg3 & 0x80) {
        func_8000B168();
        func_8000B914(arg0, &moves);
        for (j = 0; j < 4; j++) {
#ifdef TARGET_PC
            /* PC: func_8000B834's definition takes the costume record as bytes (char *). */
            func_8000B834(arg0, j, (char *)&info[j]);
#else
            func_8000B834(arg0, j, &info[j]);
#endif
        }
        func_8000B1C4();
    } else {
        bcopy(func_8000B5E8(arg0), &moves, sizeof(moves));
        for (j = 0; j < 4; j++) {
            bcopy(func_8000B530(arg0, j), &info[j], sizeof(Info));
        }
    }
    func_800E7AA4_ovl1(ids, moves.unkB8);
    func_800E7AA4_ovl1(D_80158334, D_80106148->unkB8);
    for (i = 0; i < 5; i++) {
        if ((arg3 >> i) & 1) {
            switch (i) {
                case 0:
                    for (j = from; j < to; j++) {
                        k = j;
                        if (arg2 >= 0) {
                            k = arg2 & 3;
                        }
                        bcopy(info[j].unk0, D_80106618[k].unk0, 0x15);
                        bcopy(info[j].unk15, D_80106618[k].unk15, 0xB);
                    }
                    break;
                case 1:
                    for (j = from; j < to; j++) {
                        k = j;
                        if (arg2 >= 0) {
                            k = arg2 & 3;
                        }
                        bcopy(info[j].unk31, D_80106618[k].unk31, 0x17);
                    }
                    break;
                case 3:
                case 4:
                    if (i == 3) {
                        k = 0;
                        end = 0x29;
                    } else {
                        k = 0x29;
                        end = 0x36;
                    }
                    for (; k < end; k++) {
                        D_80158334[k] = ids[k];
                    }
                    break;
                case 2:
                    break;
            }
        }
    }
    func_800E7A5C_ovl1(D_80158334, D_80106148->unkB8);
#ifdef TARGET_PC
    /* PC: func_800E7904_ovl1's definition reads the wrestler record as packed bytes (u8 *). */
    func_800E7904_ovl1(D_8015B924, (u8 *)D_80106148);
#else
    func_800E7904_ovl1(D_8015B924, D_80106148);
#endif
    func_8001AC44(D_80106510->unk31, D_8015B898);
    bcopy(D_8015B898, func_800E6DDC_ovl1(0), 0x3F);
}
