#include "common.h"

typedef struct {
    s32 unk0;
    u8 unk4[0x248];
    u16 unk24C;
    u16 unk24E;
    u16 unk250;
    u16 unk252;
    u8 pad254[0x10];
    s16 unk264;
} Ent;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
} S80106520;

typedef struct {
    s16 unk0;
    s8 unk2;
    s8 unk3;
    s8 unk4;
} E80104D28;

void bcopy(void *, void *, s32);
void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80005EFC */
void func_80005EFC(u8 *, E80104D28 *, u8 *, S80106520 *);
#endif
u8 *func_8000B5E8(s32);
s32 func_800E74B8_ovl1(s32, s32);
void func_800E76D0_ovl1(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E7B54_ovl1 */
void func_800E7B54_ovl1(u8 *, u8 *);
#endif
s32 func_800E8608_ovl1(s32, s32);
extern u16 D_800F6850[];
extern u8 D_800F69B0[];
extern E80104D28 *D_80104D28;
extern u8 *D_8010644C;
extern u8 *D_80106494;
extern S80106520 *D_80106520;
extern u16 *D_8010665C;

void func_800E7C18_ovl1(Ent *arg0) {
    u8 *p;
    u8 *q;
    E80104D28 *e;

    bzero(D_80104D28, 0x6D8);
    bzero(D_80106520, 0x37);
    q = func_8000B5E8(arg0->unk264);
#ifdef TARGET_PC
    /* PC: func_80005EFC fills D_80106520's 16-bit values (port_decls.h takes s16 *); this file reads them through
     * S80106520, whose first field is the first of them. */
    func_80005EFC(q, D_80104D28, q + 0xB8, &D_80106520->unk0);
#else
    func_80005EFC(q, D_80104D28, q + 0xB8, D_80106520);
#endif
    arg0->unk0 = 1;
    switch (D_80106520->unk2) {
    case 1:
        arg0->unk0 |= 0x20;
        break;
    case 2:
        arg0->unk0 |= 0x10;
        break;
    case 3:
        arg0->unk0 |= 0x80;
        break;
    case 4:
        arg0->unk0 |= 0x200;
        break;
    default:
        arg0->unk0 |= 8;
        break;
    }
    if (D_80106520->unk4 == 0) {
        arg0->unk0 |= 0x400;
    } else {
        arg0->unk0 |= 0x800;
    }
    switch ((s16)(D_80106520->unk10 - 1)) {
    case 0:
        arg0->unk0 |= 0x8000;
        break;
    case 1:
        arg0->unk0 |= 0x10000;
        break;
    case 2:
        arg0->unk0 |= 0x20000;
        break;
    case 3:
        arg0->unk0 |= 0x40000;
        break;
    case 4:
        arg0->unk0 |= 0x80000;
        break;
    }
    bcopy(D_8010644C, D_80106494, 0x2C0);
    func_800E76D0_ovl1(0, 0);
    bzero(D_8010665C, 0x160);
    p = D_800F69B0;
    do {
        e = &D_80104D28[D_800F6850[*p]];
        D_8010665C[*p] = func_800E74B8_ovl1(*p, e->unk0);
        if (e->unk2 != 0) {
            D_8010665C[*p] |= 0x2000;
        }
        if (e->unk3 != 0) {
            D_8010665C[*p] |= 0x4000;
        }
        if (e->unk4 != 0) {
            D_8010665C[*p] |= 0x8000;
        }
        p++;
    } while (*p != 0);
    arg0->unk24C = D_8010665C[0x7F];
    arg0->unk24E = D_8010665C[0x80];
    arg0->unk250 = D_8010665C[0x81];
    arg0->unk252 = 0;
    if (func_800E8608_ovl1(0x7F, D_8010665C[0x7F] & 0xFFF) & 0x1000000) {
        arg0->unk252 |= 2;
    }
    if (func_800E8608_ovl1(0x81, D_8010665C[0x81] & 0xFFF) & 0x1000000) {
        arg0->unk252 |= 1;
    }
    bzero(arg0->unk4, 0x248);
#ifdef TARGET_PC
    /* PC: the 0x248 bytes at +0x04 hold the table of 16-bit entries that func_800E7B54_ovl1 fills (port_decls.h
     * takes u16 *); this file declares them u8. */
    u16 *table = (u16 *)arg0->unk4;
    func_800E7B54_ovl1(D_800F69B0, table);
#else
    func_800E7B54_ovl1(D_800F69B0, arg0->unk4);
#endif
    bcopy(D_80106494, D_8010644C, 0x2C0);
}
