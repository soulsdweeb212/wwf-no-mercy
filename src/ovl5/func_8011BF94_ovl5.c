#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x720]; /* N64 +0x000 */
    s32 unk4DC;       /* N64 +0x4DC */
    s16 unk4E0[1];    /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x4DC];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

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
    s32 (*draw)(s32, s32, Scene *);
} List;   /* 0x34, copied to D_8016D8A0 by func_80145060_ovl5 */
#ifdef TARGET_PC
/* PC: func_80145060_ovl5 copies the list as port_decls.h's ScrollList. */
_Static_assert(sizeof(List) == sizeof(ScrollList) && offsetof(List, arg) == offsetof(ScrollList, arg) &&
                   offsetof(List, draw) == offsetof(ScrollList, draw),
               "List follows ScrollList");
#endif

extern s16 D_80147950[];
extern s32 D_8015031C;
extern u8 *D_8015044C;
extern u8 *D_80150450;
extern u8 *D_80150454;
extern s32 D_8016DA2C;
#ifdef TARGET_PC
/* PC: port_decls.h declares func_801084CC_ovl5 (group A's section: it returns its Ovl5Resource). bcopy (port.h
 * renames it port_bcopy) and func_8003D7C0 have no declaration in the N64 C; func_8003D7C0 counts a text's
 * characters, which it only compares with the 0 that ends it, so their sign does not matter. */
void *bcopy(const void *src, void *dst, s32 len);
s32 func_8003D7C0(u8 *text);
#else
u8 *func_801084CC_ovl5(s32);
#endif
u8 *func_8011BBD0_ovl5(s32, s32, s32, u8, u8 *, s32, s16 *);
s32 func_8011C328_ovl5(s32, s32, Scene *);
#ifdef TARGET_PC
/* PC: the definition's types: an s32 item, of which it reads the low 16 bits. */
s32 func_800D9DE8_ovl1(s32 kind, s32 item, s16 *out);
#else
s32 func_800D9DE8_ovl1(s32, s16, s16 *);
#endif
void func_80145060_ovl5(List *);

void func_8011BF94_ovl5(s32 arg0, s32 arg1, s32 arg2, u8 arg3, Scene *arg4) {
    List list;
    u8 name[0x20];
    u8 item[0x20];
    u8 *p;
    s32 i;
    s32 j;
    s32 n;
    s32 f1;
    s32 cur;
    s32 f2;
    s32 hidden;
    s32 before;
    s32 count;
    u8 id;
    u8 found;

#ifdef TARGET_PC
    /* PC: the resource's bytes start at +8 of the record on the N64, so +10 is their third byte. */
    p = func_801084CC_ovl5(D_80147950[arg0])->data + 2;
#else
    p = func_801084CC_ovl5(D_80147950[arg0]) + 10;
#endif
    for (i = 0; i < arg1; i++) {
        while (*p++ != 0) {
        }
        n = *p;
        p += 3;
        for (j = 0; j < n; j++) {
            p++;
            while (*p != 0) {
                p++;
            }
            p += 3;
        }
    }
    bcopy(p, name, func_8003D7C0(p) + 1);
    while (*p != 0) {
        p++;
    }
    p++;
    n = *p++;
    f1 = *p++;
    f2 = *p++;
    cur = -1;
    if (arg2 < 0) {
        cur = 0;
    } else {
        for (i = 0; i < n; i++) {
            id = *p++;
            while (*p++ != 0) {
            }
            cur += (*p & arg3) != 0;
            p += 2;
            if (id == arg2) {
                break;
            }
        }
    }
    if (cur != -1) {
        arg4->unk4DC = func_800D9DE8_ovl1(4, D_8015031C - 4, arg4->unk4E0);
        count = f2;
        if (arg3 == 1) {
            count = f1;
        }
        hidden = 0;
        before = 0;
        for (i = 0; i < count; i++) {
            func_8011BBD0_ovl5(arg0, arg1, i, arg3, item, 0, NULL);
            found = 0;
            for (j = 0; j < arg4->unk4DC; j++) {
                if (item[0] == arg4->unk4E0[j]) {
                    found = 1;
                    break;
                }
            }
            for (j = 0; j < 0x16 && !found; j++) {
                if (D_8015044C[j] == 0) {
                    break;
                }
                if (D_8015044C[j] == item[1]) {
                    found = 1;
                }
            }
            for (j = 0; j < 0x16 && !found; j++) {
                if (D_80150450[j] == 0) {
                    break;
                }
                if (D_80150450[j] == item[1]) {
                    found = 1;
                }
            }
            for (j = 0; j < 0x16 && !found; j++) {
                if (D_80150454[j] == 0) {
                    break;
                }
                if (D_80150454[j] == item[1]) {
                    found = 1;
                }
            }
            if (found) {
                hidden++;
                before += i < cur;
            }
        }
        count -= hidden;
        cur -= before;
        list.count = count;
        list.rows = 5;
        list.x = 0x96;
        list.y = 0x69;
        list.width = 0x50;
        list.height = 0x10;
        list.unk1C = 0xCC;
        list.unk24 = 8;
        list.unk20 = 0;
        list.unk28 = 0;
        list.cur = cur;
        list.draw = func_8011C328_ovl5;
        list.arg = arg4;
        func_80145060_ovl5(&list);
        D_8016DA2C = 5;
    }
}
