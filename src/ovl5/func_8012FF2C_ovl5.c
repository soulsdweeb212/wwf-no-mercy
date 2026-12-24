#include "common.h"

typedef struct {
    s32 count;
    s32 rows;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 cur;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    void *arg;
    void *draw;
} List;
#ifdef TARGET_PC
/* PC: func_80145060_ovl5 copies the list as port_decls.h's ScrollList. */
_Static_assert(sizeof(List) == sizeof(ScrollList) && offsetof(List, arg) == offsetof(ScrollList, arg) &&
                   offsetof(List, draw) == offsetof(ScrollList, draw),
               "List follows ScrollList");
#endif

u8 func_80130C6C_ovl5(s16 file, s32 i, s32 *arg2, u8 *arg3, u8 *name, u8 *text, u8 *arg6, s16 *arg7, s16 *arg8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_801309B4_ovl5(void);
void func_80145060_ovl5(List *);
void func_80130108_ovl5(s32 i);
extern s16 D_801507B0;
extern s8 D_801507B9;
extern s32 D_8016DA2C;

void func_8012FF2C_ovl5(s32 arg0, void *arg1) {
    List list;
    s32 i;

    switch (arg0) {
    case 1:
        D_801507B0 = 0x4AAB;
        break;
    case 2:
        D_801507B0 = 0x4AAA;
        break;
    case 0:
    default:
        D_801507B0 = 0x4AA9;
        break;
    }
    list.count = func_80130C6C_ovl5(D_801507B0, -1, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
    list.rows = 5;
    list.x = 0x69;
    list.y = 0x62;
    list.width = 0x8C;
    list.height = 0xF;
    list.unk1C = 0xBD;
    list.unk20 = 0;
    list.unk24 = 8;
    list.unk28 = 0;
    list.cur = 0;
    list.draw = func_801309B4_ovl5;
    list.arg = arg1;
    func_80145060_ovl5(&list);
    for (i = 0; i < 3; i++) {
        if (i == arg0) {
            func_801409D4_ovl5(0, arg0 + 0x17, 8, 0xFF404040, 0, 0);
            func_801409D4_ovl5(0, arg0 + 0x1D, 8, 0xFFA0A0A0, 0, 0);
        } else {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFFA0A0A0, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF404040, 0, 0);
        }
    }
    func_801409D4_ovl5(0, 0x23, 0x19, 0, 0, 3);
    func_801409D4_ovl5(0, arg0 + 0x23, 0x19, 1, 0, 0);
    func_80130108_ovl5(0);
    D_801507B9 = 6;
    D_8016DA2C = 0xA;
}
