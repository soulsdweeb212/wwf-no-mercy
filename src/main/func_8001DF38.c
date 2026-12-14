#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose fields have other names than here. */
typedef SceneNode Elem;
#define unk14 work
#define unk1C local
#else
typedef struct { char pad[0x28]; f32 unk28; } Obj;
typedef struct Elem {
    char pad0[0x14];
    Obj *unk14;
    u8 unk18;
    char pad19[3];
    char unk1C[0xC0];
} Elem;
typedef struct { Elem e[3]; } Group;
#endif
extern f32 D_800500B8[4][3];
#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays; D_800785C4 is D_800785B0[0].work */
extern Obj *D_800785C4;
extern Elem D_8007AC40[4];
extern Group D_8007B080[2];
#endif
extern u8 D_8007D78C;
extern u8 D_8007D78D;
extern u8 D_8007D78E;
extern u8 D_8007D78F;
extern s32 D_80097EC0;
extern s32 D_800A9950;
void func_80002268(void *);
void func_80010E50(void *, f32, f32, f32);
void func_80010FC4(void *, f32, f32, f32);

void func_8001DF38(void) {
    u32 i;
    u32 j;
    u8 v;
    f32 f;
    Elem *e;
    u32 d;

    if (!(D_800A9950 & 0x100000) && !(D_80097EC0 & 0x10000)) {
        v = 5;
        switch (D_8007D78C) {
        case 1:
            e = D_8007AC40;
            if (D_8007D78F != 0) {
                D_8007D78F--;
            } else {
                D_8007D78D++;
                if (D_8007D78E != 0) {
                    D_8007D78F = 2;
                }
            }
            for (i = 0; i < 4; i++) {
                switch (i) {
                case 0:
                    if (D_8007D78D >= 4) {
                        func_80010E50(e->unk1C, 0.0f, 0.0f, (D_8007D78D - 3) * 10);
                        func_80010FC4(e->unk1C, D_800500B8[i][0], D_800500B8[i][1], D_800500B8[i][2]);
                    }
                    break;
                case 1:
                    if (D_8007D78D >= 4) {
                        func_80010E50(e->unk1C, (D_8007D78D - 3) * 10, 0.0f, 0.0f);
                        func_80010FC4(e->unk1C, D_800500B8[i][0], D_800500B8[i][1], D_800500B8[i][2]);
                    }
                    break;
                case 2:
                    if (D_8007D78D >= 4) {
                        func_80010E50(e->unk1C, 0.0f, 0.0f, (3 - D_8007D78D) * 10);
                        func_80010FC4(e->unk1C, D_800500B8[i][0], D_800500B8[i][1], D_800500B8[i][2]);
                    }
                    break;
                case 3:
                    if (D_8007D78D < 7) {
                        f = D_800500B8[i][1] - D_8007D78D * 15;
                        func_80010E50(e->unk1C, 0.0f, 0.0f, 0.0f);
                        func_80010FC4(e->unk1C, D_800500B8[i][0], f, D_800500B8[i][2]);
                    }
                    break;
                }
                e++;
            }
            if (D_8007D78D == 12) {
                D_8007D78C = 2;
                D_8007D78D = 0;
            }
        case 0:
            v = 0;
#ifdef TARGET_PC
            if (D_800785B0[0].work->unk28 > D_8007AC40[0].work->unk28) {
#else
            if (D_800785C4->unk28 > D_8007AC40[0].unk14->unk28) {
#endif
                v = 5;
            }
            break;
        case 2:
            d = D_8007D78D;
            if (d == 60) {
                D_8007D78C = 3;
                v = 0x80;
            } else if (d >= 31) {
                v = 0x80;
                if (!(d & 1)) {
                    v = 5;
                }
            }
            D_8007D78D++;
            break;
        case 3:
            v = 0x80;
            break;
        }
        for (i = 0; i < 4; i++) {
            D_8007AC40[i].unk18 = v;
        }
        func_80002268(D_8007AC40);
        for (i = 0; i < 2; i++) {
#ifdef TARGET_PC
            if (D_8007B080[i * 3].unk18 & 0x80) {
#else
            if (D_8007B080[i].e[0].unk18 & 0x80) {
#endif
                v = 0x80;
            } else {
                v = 0;
#ifdef TARGET_PC
                if (D_800785B0[0].work->unk28 > D_8007B080[i * 3].work->unk28) {
#else
                if (D_800785C4->unk28 > D_8007B080[i].e[0].unk14->unk28) {
#endif
                    v = 4;
                }
            }
            for (j = 0; j < 3; j++) {
#ifdef TARGET_PC
                D_8007B080[i * 3 + j].unk18 = v;
#else
                D_8007B080[i].e[j].unk18 = v;
#endif
            }
#ifdef TARGET_PC
            func_80002268(&D_8007B080[i * 3]);
#else
            func_80002268(&D_8007B080[i]);
#endif
        }
    }
}
