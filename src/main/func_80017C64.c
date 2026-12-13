#include "common.h"

extern s32 D_800484E8;
extern s16 D_800480D8[], D_80048180[];
extern s16 *D_80048230[];
extern u8 *D_80048500;
extern s16 D_80048504, D_80048506, D_80048508;
extern s8 D_8004850A;
extern s8 D_8004850B;
extern s32 D_8004850C[4];
#ifdef TARGET_PC
extern u8 D_8006A270[];
#else
extern u8 D_8006A27F[];
#endif
#ifdef TARGET_PC
/* PC: the table holds addresses of songs, s32 on the N64. */
extern u8 *D_80070CF0[4];
#else
extern s32 D_80070CF0[4];
#endif
s32 func_8002782C(s32);
void func_80027778(s32, s16);
s16 func_8000390C(void);
void func_800037BC(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
void func_80003C94(void *, u16, void *);
#endif
void func_80003BD0(void *, u16);
#ifdef TARGET_PC
/* PC: the song is an address, an s32 on the N64. */
s32 func_80027214(void *);
#else
s32 func_80027214(s32);
#endif
void func_80027884(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003754 */
void func_80003754(void *);
#endif
void func_800037EC(s16);
void func_800039BC(s16);
s32 func_800181F4(void);

void func_80017C64(s32 song, s16 vol, s8 flag) {
    u32 i;
    s16 bank;
    s16 ch;
#ifdef TARGET_PC
    /* PC: a is an address, an s32 on the N64. */
    u8 *a;
    s16 id;
#else
    s32 a;
    s16 id;
#endif
    s16 *p;
    s16 w;
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor, which the N64 callers give a buffer for in a0. */
    ResDesc info;
#else
    struct { u8 pad[8]; s32 size; u8 pad2[4]; } info;
    u8 hdr[0x10];
#endif

    if (D_800484E8 >= 0) D_800484E8--;
    if (D_80048508 >= 0) D_80048508--;
    if ((u16)song >= 0x50) return;
    if (!flag) song = 0;
    id = song;
    if (vol < 2) vol = 2;
    if (id == D_80048504) return;
    w = D_800480D8[id];
    if (w > 0 && (w & 0x4000)) {
        D_80048504 = 0;
        bank = (s16)(D_800480D8[id] & 0xBFFF) >> 8;
        ch = D_800480D8[id] & 3;
        if (D_80048500 != 0 || bank != D_80048506) {
            D_80048506 = -1;
            for (i = 0; i < 4; i++) {
                if (D_8004850C[i] != 0) {
                    if (func_8002782C(D_8004850C[i]) != 0) func_80027778(D_8004850C[i], vol);
                    else D_8004850C[i] = 0;
                    D_80048508 = 15;
                }
            }
            if (func_8000390C() == 0) {
                if (D_80048508 >= 0) return;
                func_800037BC(0);
#ifdef TARGET_PC
                /* PC: D_8006A270 rounded up to 16 bytes. D_8006A27F is the address of D_8006A270 + 15, inside the same
                 * block, which the songs are loaded to. */
                a = (u8 *)(((uptr)D_8006A270 + 15) & ~(uptr)15);
#else
                a = ((u32)D_8006A27F >> 4) << 4;
#endif
                p = D_80048230[bank];
                for (i = 0; i < 4; i++) {
                    if (p[i] > 0) {
                        D_80070CF0[i] = a;
#ifdef TARGET_PC
                        func_80003C94(p[i], a);
#else
                        func_80003C94(hdr, p[i], (void *)a);
#endif
                        func_80003BD0(&info, p[i]);
                        a += ((u32)(info.size + 0xF) >> 4) << 4;
                    } else {
                        D_80070CF0[i] = 0;
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (D_80070CF0[i] != 0) {
                        D_8004850C[i] = func_80027214(D_80070CF0[i]);
                        func_80027884(D_8004850C[i], 0);
                    }
                }
                func_80027884(D_8004850C[0], D_80048180[id]);
                D_8004850B = 1;
                D_80048506 = bank;
                D_80048500 = 0;
            } else {
                D_80048508 = 15;
                func_800037BC(vol);
            }
            return;
        }
        if (D_8004850A < 0) {
            D_8004850A = 15;
            return;
        }
        D_8004850B |= 1 << ch;
        for (i = 1; i < 4; i++) {
            if (i == ch) {
                func_80027884(D_8004850C[i], (D_80048180[id] * (16 - D_8004850A)) / 16);
            } else if ((D_8004850B >> i) & 1) {
                func_80027884(D_8004850C[i], (D_80048180[id] * D_8004850A) / 16);
            }
        }
        D_8004850A--;
        if (D_8004850A >= 0) return;
        D_8004850B = (1 << ch) | 1;
        D_80048504 = id;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (D_8004850C[i] != 0) {
            if (func_8002782C(D_8004850C[i]) != 0) func_80027778(D_8004850C[i], vol);
            else D_8004850C[i] = 0;
            D_80048504 = -1;
            D_80048508 = 15;
        }
    }
    if (func_8000390C() == 0) {
        s32 v;
        v = D_800480D8[id];
        D_80048504 = id;
        if (v >= 0) {
#ifdef TARGET_PC
            D_80048500 = (u8 *)(((uptr)D_8006A270 + 15) & ~(uptr)15);
#else
            D_80048500 = (u8 *)(((u32)D_8006A27F >> 4) << 4);
#endif
            if (D_80048508 < 0) {
                if (D_800480D8[id] >= 0x2C0) {
                    s16 t;
                    func_80003BD0(&info, D_800480D8[id]);
#ifdef TARGET_PC
                    func_80003C94(D_800480D8[id], D_80048500);
#else
                    func_80003C94(hdr, D_800480D8[id], D_80048500);
#endif
                    func_80003754(D_80048500);
                    t = D_80048180[id];
                    if (t == -1) t = func_800181F4();
                    func_800039BC(t);
                } else {
                    func_800037EC(D_800480D8[id]);
                }
            } else {
                D_80048504 = 0;
            }
        } else {
            D_80048506 = -1;
        }
    } else {
        D_80048504 = -1;
        D_80048508 = 15;
        func_800037BC(vol);
    }
}
