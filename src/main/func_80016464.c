#include "common.h"

extern s8 D_80048020[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80076CF8, and D_80076CFC is its entry [0][1] */
extern s32 D_80076CF8[][2];
extern s32 D_80076CFC[];
#endif
extern u8 D_80097FD8;
#ifdef TARGET_PC
/* PC: the record is a model part (port.h's ModelPart); unk24 is its palette. */
typedef struct E34 { char pad0[offsetof(ModelPart, pal)]; char *unk24;
                     char pad28[sizeof(ModelPart) - offsetof(ModelPart, unk28)]; } E34;
_Static_assert(sizeof(E34) == sizeof(ModelPart), "E34's layout");
#else
typedef struct E34 { char pad0[0x24]; char *unk24; char pad28[0xC]; } E34;
#endif
typedef struct E8 { s16 unk0; s16 unk2; s16 unk4; u8 c; u8 d; } E8;
typedef struct H { char pad[0xC8]; E8 ent[3]; } H;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A4050 */
extern char D_800A4050[];
#endif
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
#ifdef TARGET_PC
    /* PC: b is the wrestler's row of model parts, whose size is not the N64's, so the PC indexes it: 0x410 is part
     * 20, 0x444 part 21, and 0x430 and 0x434 are the addresses of part 20's texture and palette. */
    ModelPart *b;
    char *q;
    ModelPart *g;
#else
    char *b;
    char *q;
    char *g;
#endif
    E8 *s;
    E34 *e;
    u32 i;
    s16 z;
    s32 x;
    s32 n;
    u8 sp20[8];
    s32 *buf;
    char *w;

#ifdef TARGET_PC
    b = D_800A4050[id];
#else
    b = D_800A4050 + id * 0x5B0;
#endif
    q = p;
    if (mode == 0) {
        for (i = 1; i < 0x19; i++) {
            s = (E8 *)p + i;
            e = (E34 *)b + i;
            if (D_80048020[i] >= 0) {
                if (i == 0x14 && F(u16, 0x258) != 0 && D_80097FD8 == 3) {
#ifdef TARGET_PC
                    /* PC: func_80013FD4 does not read the last two arguments (neither it nor func_8000CA18, which
                     * gets its first three, reads a3 or the stack), so the PC does not pass them. */
                    func_80013FD4(&b[20], F(u16, 0x258), *(s16 *)(q + 0xA4));
#else
                    func_80013FD4(b + 0x410, F(u16, 0x258), *(s16 *)(q + 0xA4), id, i);
#endif
                } else {
#ifdef TARGET_PC
                    func_80013FD4(e, s->unk2, s->unk4);
#else
                    func_80013FD4(e, s->unk2, s->unk4, id, (s16)i);
#endif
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
#ifdef TARGET_PC
            func_8000CA18(&b[i + 25], ((H *)p)->ent[i].unk2, ((H *)p)->ent[i].unk4);
#else
            func_8000CA18(b + (i + 25) * 0x34, ((H *)p)->ent[i].unk2, ((H *)p)->ent[i].unk4);
#endif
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
#ifdef TARGET_PC
        func_8000CA18(&b[21], z + 1, z);
#else
        func_8000CA18(b + 0x444, z + 1, z);
#endif
        func_80019550(id, sp20, 0x15, 0);
    }
    func_80019D88(id, p);
    func_80017190(id);
    for (i = 0; i < 2; i++) {
        if (D_80076CF8[id][i] != 0) {
#ifdef TARGET_PC
            func_8000093C(D_80076CF8[id][i]);
#else
            func_8000093C((void *)D_80076CF8[id][i]);
#endif
            D_80076CF8[id][i] = 0;
        }
    }
    if (F(u8, 0x254) & 2) {
#ifdef TARGET_PC
        func_80013FD4(&b[20], *(s16 *)(q + 0xA2), *(s16 *)(q + 0xA4));
#else
        func_80013FD4(b + 0x410, *(s16 *)(q + 0xA2), *(s16 *)(q + 0xA4), id, 0x14);
#endif
        return;
    }
    if (F(u16, 0x258) != 0 && D_80097FD8 == 3) {
        for (i = 0; i < 2; i++) {
            D_80076CF8[id][i] = func_800007D4(0x808);
        }
#ifdef TARGET_PC
        bcopy(b[20].tex, D_80076CF8[id][1], 0x808);
#else
        bcopy(*(void **)(b + 0x430), (void *)D_80076CF8[id][1], 0x808);
#endif
        buf = (s32 *)func_800007D4(0x200);
#ifdef TARGET_PC
        bcopy(b[20].pal, buf, 0x200);
        g = &b[20];
#else
        bcopy(*(void **)(b + 0x434), buf, 0x200);
        g = b + 0x410;
#endif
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
#ifdef TARGET_PC
            func_8000CAF8(g, F(s16, 0x18C) + 1, F(s16, 0x18C), 0xE0, 0x20, 0, 0);
#else
            func_8000CAF8(b + 0x410, F(s16, 0x18C) + 1, F(s16, 0x18C), 0xE0, 0x20, 0, 0);
#endif
        }
        if (F(s16, 0x248) != 0) {
#ifdef TARGET_PC
            func_8000CAF8(g, F(s16, 0x248) + 1, F(s16, 0x248), 0x20, 0x20, 0, 0);
#else
            func_8000CAF8(b + 0x410, F(s16, 0x248) + 1, F(s16, 0x248), 0x20, 0x20, 0, 0);
#endif
        }
#ifdef TARGET_PC
        bcopy(b[20].tex, D_80076CF8[id][0], 0x808);
        bcopy(buf, b[20].pal, 0x200);
#else
        bcopy(*(void **)(b + 0x430), (void *)D_80076CF8[id][0], 0x808);
        bcopy(buf, *(void **)(b + 0x434), 0x200);
#endif
        func_8000093C(buf);
    }
}
