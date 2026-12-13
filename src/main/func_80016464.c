#include "common.h"

extern s8 D_80048020[];
extern s32 D_80076CF8[][2];
extern s32 D_80076CFC[];
extern u8 D_80097FD8;
typedef struct E34 { char pad0[0x24]; char *unk24; char pad28[0xC]; } E34;
typedef struct E8 { s16 unk0; s16 unk2; s16 unk4; u8 c; u8 d; } E8;
typedef struct H { char pad[0xC8]; E8 ent[3]; } H;
extern char D_800A4050[];
void bcopy(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
s32 func_800007D4(s32);
#endif
void func_8000093C(void *);
void func_8000CA18(void *, s16, s16);
void func_8000CAF8(void *, s16, s16, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80013FD4 */
void func_80013FD4(void *, s16, s16, s16, s32);
#endif
void func_80017190(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80019550 */
void func_80019550(s16, void *, s16, s32);
#endif
void func_80019D88(s16, void *);

#define F(T, o) (*(T *)((char *)p + (o)))

void func_80016464(char *p, s16 id, s16 mode) {
    char *b;
    char *q;
    char *g;
    E8 *s;
    E34 *e;
    u32 i;
    s16 z;
    s32 x;
    s32 n;
    u8 sp20[8];
    s32 *buf;
    char *w;

    b = D_800A4050 + id * 0x5B0;
    q = p;
    if (mode == 0) {
        for (i = 1; i < 0x19; i++) {
            s = (E8 *)p + i;
            e = (E34 *)b + i;
            if (D_80048020[i] >= 0) {
                if (i == 0x14 && F(u16, 0x258) != 0 && D_80097FD8 == 3) {
                    func_80013FD4(b + 0x410, F(u16, 0x258), *(s16 *)(q + 0xA4), id, i);
                } else {
                    func_80013FD4(e, s->unk2, s->unk4, id, (s16)i);
                }
                n = F(s8, 0x255);
                if (n > 0 && (i != 0x14 || !(F(u8, 0x254) & 2))) {
                    w = e->unk24;
                    bcopy(w + (n << 5), w, 0x20);
                }
            }
        }
        return;
    }
    for (i = 0; i < 3; i++) {
        if (((H *)p)->ent[i].unk2 != 0) {
            sp20[2] = ((H *)p)->ent[i].c;
            sp20[3] = ((H *)p)->ent[i].d;
            func_8000CA18(b + (i + 25) * 0x34, ((H *)p)->ent[i].unk2, ((H *)p)->ent[i].unk4);
            func_80019550(id, sp20, i + 25, 0);
        }
    }
    if (F(s16, 0x190) != 0) {
        z = F(s16, 0x190);
        sp20[2] = F(u8, 0x192);
        sp20[3] = F(u8, 0x193);
    } else if (F(s16, 0x240) != 0) {
        z = F(s16, 0x240);
        sp20[2] = F(u8, 0x242);
        sp20[3] = F(u8, 0x243);
    } else {
        z = 0;
    }
    if (z != 0) {
        func_8000CA18(b + 0x444, z + 1, z);
        func_80019550(id, sp20, 0x15, 0);
    }
    func_80019D88(id, p);
    func_80017190(id);
    for (i = 0; i < 2; i++) {
        if (D_80076CF8[id][i] != 0) {
            func_8000093C((void *)D_80076CF8[id][i]);
            D_80076CF8[id][i] = 0;
        }
    }
    if (F(u8, 0x254) & 2) {
        func_80013FD4(b + 0x410, *(s16 *)(q + 0xA2), *(s16 *)(q + 0xA4), id, 0x14);
        return;
    }
    if (F(u16, 0x258) != 0 && D_80097FD8 == 3) {
        for (i = 0; i < 2; i++) {
            D_80076CF8[id][i] = func_800007D4(0x808);
        }
        bcopy(*(void **)(b + 0x430), (void *)D_80076CF8[id][1], 0x808);
        buf = (s32 *)func_800007D4(0x200);
        bcopy(*(void **)(b + 0x434), buf, 0x200);
        g = b + 0x410;
        func_8000CA18(g, *(s16 *)(q + 0xA2), *(s16 *)(q + 0xA4));
        x = F(s16, 0x250);
        if (x > 0) {
            func_8000CAF8(g, x, F(s16, 0x252), 0x60, 0x20, F(s8, 0x26C), 0);
        }
        if (F(s16, 0x230) != 0) {
            func_8000CAF8(g, F(s16, 0x230) + 1, F(s16, 0x230), 0xA0, 0x20, F(s8, 0x26D), 0);
        }
        if (F(s16, 0x24C) > 0) {
            func_8000CAF8(g, F(s16, 0x24C), F(s16, 0x24E), 0x80, 0x20, 0, 0);
        } else if (F(s16, 0x228) != 0) {
            func_8000CAF8(g, F(s16, 0x228), 0x1EB1, 0x80, 0x20, 0, 0);
        }
        if (F(s16, 0x18C) != 0) {
            func_8000CAF8(b + 0x410, F(s16, 0x18C) + 1, F(s16, 0x18C), 0xE0, 0x20, 0, 0);
        }
        if (F(s16, 0x248) != 0) {
            func_8000CAF8(b + 0x410, F(s16, 0x248) + 1, F(s16, 0x248), 0x20, 0x20, 0, 0);
        }
        bcopy(*(void **)(b + 0x430), (void *)D_80076CF8[id][0], 0x808);
        bcopy(buf, *(void **)(b + 0x434), 0x200);
        func_8000093C(buf);
    }
}
