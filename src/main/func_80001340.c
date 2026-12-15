#include "common.h"

typedef struct {
    char p[0x2F30];
    void *f2F30;
    void *f2F34;
    s16 f2F38;
    char q[0x1E];
} Blk;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
} ViMode;
extern char D_57270[];
extern char D_57310[];
extern int D_80000300;
extern u8 D_80043614;
extern char D_80054990[];
extern char D_800549E0[];
extern char D_80054A30[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8005D8E0 */
extern Blk *D_8005D8E0[];
#endif
extern char D_8005E8F0[];
extern char D_8005EAA0[];
extern char D_80060AA0[];
extern char D_80060AA8[];
extern char D_80060AC0[];
extern char D_80060B00[];
extern char D_80060B18[];
extern char D_80060B20[];
extern char D_80060B38[];
extern ViMode D_80060B40;
#ifdef TARGET_PC
extern WorkBlock *D_80060B90;
#else
extern char *D_80060B90;
#endif
extern s16 D_800619B0;
extern s16 D_800619B2;
extern s16 D_800619B4;
extern char *D_800BD94C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80000590, func_8000062C and func_800007D4 */
extern void func_80000590();
extern void func_8000062C();
extern char *func_800007D4();
#endif
extern void func_80001A04();
extern int func_8002E980();
extern void bcopy();
#ifdef TARGET_PC
void bzero(void *, s32); /* PC: the types of its definition */
#else
extern void bzero();
#endif
extern void func_80036B60();
extern void func_80037520();
extern void func_800376E0();
extern void func_80038250();
extern void func_800382A0();
extern void func_800387C0();
extern void func_80003138();
#ifdef TARGET_PC

/* PC: the block that segment 1 points at. On the N64 it is 0xA0 bytes of ROM: a viewport (eight s16), then from +0x10
 * the display list that each task calls first (func_80002BB4), in the N64's 8-byte commands. Both are big-endian, and
 * LibUltraShip's renderer needs the viewport in the PC's byte order and port.h's 16-byte commands. The list's one
 * address is the viewport's (DC080008, segment 1 offset 0), which becomes the block's own address. */
static char *build_segment_1(void) {
    u8 raw[0x57310 - 0x57270];
    u32 count = (sizeof(raw) - 0x10) / 8;
    char *block = func_800007D4(0x10 + count * sizeof(Gfx));
    s16 *vp = (s16 *)block;
    Gfx *dl = (Gfx *)(block + 0x10);
    u32 i;

    func_8000062C(0x57270, raw, sizeof(raw));
    for (i = 0; i < 8; i++) {
        vp[i] = (s16)READ_BE16(raw + 2 * i);
    }
    for (i = 0; i < count; i++) {
        dl[i].w0 = READ_BE32(raw + 0x10 + 8 * i);
        dl[i].w1 = READ_BE32(raw + 0x14 + 8 * i);
        if (dl[i].w0 == 0xDC080008) {
            dl[i].w1 = DL_ADDR(block);
        }
    }
    return block;
}
#endif

void func_80001340(void) {
    u32 i;
#ifdef TARGET_PC
    GfxBuffer *b;
#else
    Blk *b;
#endif
    int mask;

    if (D_80043614 == 1) {
        D_80043614 = 0;
#ifdef TARGET_PC
        /* PC: D_57270 and D_57310 are ROM addresses, which the N64 build has as linker symbols. The PC does not link
         * those, so they are numbers in build_segment_1, as in port.h. */
        D_800BD94C = build_segment_1();
#else
        {
            char *e = D_57310;
            char *s = D_57270;
            int n = e - s;
            D_800BD94C = func_800007D4(n);
            func_8000062C(s, D_800BD94C, n);
        }
#endif
        func_80036B60(D_80060AA8, D_80060AC0, 0x10);
        func_80000590(D_80060AA0, D_80060AA8);
        func_80037520(D_8005E8F0, 3, func_80003138, 0, D_8005EAA0 + 0x2000, 0x46);
        func_80036B60(D_80060B00, D_80060B18, 1);
        func_80036B60(D_80060B20, D_80060B38, 1);
        func_800376E0(D_8005E8F0);
        if (D_80000300 == 1) {
            bcopy(D_80054990, &D_80060B40, 0x50);
        } else if (D_80000300 == 2) {
            bcopy(D_800549E0, &D_80060B40, 0x50);
        } else {
            bcopy(D_80054A30, &D_80060B40, 0x50);
        }
        mask = func_8002E980(0x80401);
        D_80060B40.f8 = 0x1E0;
        D_80060B40.f20 = 0x300;
        D_80060B40.f28 = 0x3C0;
        D_80060B40.f3C = 0x3C0;
        func_8002E980(mask);
        func_80038250(&D_80060B40);
        func_800382A0(0x6A);
        func_800387C0(1);
        for (i = 0; i < 2; i++) {
#ifdef TARGET_PC
            b = func_800007D4(sizeof(GfxBuffer));
            D_8005D8E0[i] = b;
            b->done = 2;
            b->task.doneQueue = D_80060AA8;
            b->task.doneMsg = &b->done;
#else
            b = (Blk *)func_800007D4(0x2F58);
            D_8005D8E0[i] = b;
            b->f2F38 = 2;
            b->f2F30 = D_80060AA8;
            b->f2F34 = (char *)D_8005D8E0[i] + 0x2F38;
#endif
        }
        /* The work-block pool: 900 blocks of 0xB8 bytes, one per mesh the game draws, sort key at +0x00. It is made and
         * cleared only here, once at boot; nothing clears it again (a block handed out gets only its key, node and
         * next cleared). So a second match finds what the first left in it: at its first frame three of the ten
         * meshes func_8001BDDC sorts (indices 4, 5, 7) still have the key 0 of the first match's last frame, and are
         * drawn in a later graphics task (func_80002FA4 makes one task per run of equal keys). From frame 2 on the
         * keys are equal again. (measured on the PC) */
#ifdef TARGET_PC
        /* PC: 900 work blocks, as on the N64 (0x286E0 bytes there), and as many as D_80060BA0 has entries. */
        D_80060B90 = func_800007D4(900 * sizeof(WorkBlock));
        bzero(D_80060B90, 900 * sizeof(WorkBlock));
#else
        D_80060B90 = func_800007D4(0x286E0);
        bzero(D_80060B90, 0x286E0);
#endif
        func_80001A04();
    }
    D_800619B0 = 0;
    D_800619B2 = 0;
    D_800619B4 = 0;
}
