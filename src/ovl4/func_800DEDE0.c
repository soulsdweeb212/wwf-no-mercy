#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef SceneNode Model;
typedef ModelPart Sprite;
typedef SpritePair Image;
#else
typedef struct Node {
    s32 flags;
} Node;

/* scene object */
typedef struct Model {
    u8 pad0[0x14];
    Node *node;
    u8 pad18[0xDC - 0x18];
} Model;

typedef struct Sprite {
    u8 pad0[0x34];
} Sprite;

typedef struct Image {
    u32 *picture;
    u32 *palette;
} Image;
#endif

typedef struct SprParam {
    s16 x;
    s16 y;
    f32 ax;
    f32 ay;
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} SprParam;

/* spirit meter of one man */
typedef struct Meter {
    u8 id;
    u8 blink;
    u8 time;
    u8 flash;
    s16 spirit;
    s16 special;
    u16 x;
    u16 y;
} Meter;

typedef struct S800A5FB8 {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

extern s32 D_80097EC0;
extern S800A5FB8 D_800A5FB8;
extern u8 D_800A84F0[4];
extern s16 D_800A8968;
extern u16 D_80144BF0[4];
extern u16 D_80144BF8[4];
extern f32 D_80144C00[4];
extern u16 D_80144C10[4];
extern u8 D_80144C18[];
extern u32 D_801532C4;
extern Meter D_80154638[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_80154668[4];
#endif
extern Image D_801549D8[4];
extern Image D_80154A08[20];
extern u8 D_80154B78[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80154B80[4];
extern Sprite D_80154F08[4];
extern Sprite D_80154FD8[4];
extern Sprite D_801550A8[4];
extern Model D_80155198[4];
extern Model D_801556F0[4];
extern Sprite D_80155A60[4];
extern Model D_80155B50[4];
#endif
extern u16 D_80158E96;
extern u16 D_80158E98;
extern s16 D_801594D0;

f32 sqrtf(f32);
void func_800DC85C(Model *, Sprite *, SprParam *);
u16 func_800EE130(void);
u16 func_800EE5D8(void);
u16 func_80116130(void);
s32 func_8011D328(s32, s16 *, s16 *);
s32 func_8011D3C0(s32);
s32 func_80138B14(s32);

void func_800DEDE0(s32 arg0) {
    SprParam p;
    u32 i;
    u32 j;
    s16 bits;
    u8 pal;
    u32 *src;
    u32 *dst;
    s16 old;
    u8 r;
    u8 g;
    u8 b;
    f32 t;
    s16 speed;
    s16 off;

    if (D_80158E98 >= 3) {
        bits = func_80116130() & 0xF;
        if (bits != D_80158E96) {
            D_80158E96 = bits;
        }
        for (i = 0; i < D_80158E98; i++) {
            if (D_80097EC0 & 0xC000) {
                pal = ((bits >> i) & 1) | (D_800A5FB8.unk70[i] * 2);
                if ((D_80097EC0 & 0x80000) && D_800A5FB8.unk70[i] > 0) {
                    pal -= 2;
                }
            } else {
                pal = ((D_80154638[i].id & 2) | ((bits >> i) & 1)) + 2;
                if (D_800A5FB8.unk70[i] == 1 && (D_80097EC0 & 0x80000)) {
                    pal = 0;
                }
            }
            if (D_80154638[i].time < 2 && (func_8011D3C0(i) || D_80154638[i].spirit == 100)) {
                pal += 10;
            }
            if (pal != D_80154B78[i]) {
#ifdef TARGET_PC
                src = (u32 *)D_80154A08[pal].pal;
                dst = (u32 *)D_801549D8[i].pal;
#else
                src = D_80154A08[pal].palette;
                dst = D_801549D8[i].palette;
#endif
                for (j = 0; j < 8; j++) {
                    *dst++ = *src++;
                }
                D_80154B78[i] = pal;
            }
        }
    } else {
        for (i = 0; i < D_80158E98; i++) {
            pal = (D_80154638[i].id & 2) + 3;
            if (D_80154638[i].time < 2 && (func_8011D3C0(i) || D_80154638[i].spirit == 100)) {
                pal += 10;
            }
            if (pal != D_80154B78[i]) {
#ifdef TARGET_PC
                src = (u32 *)D_80154A08[pal].pal;
                dst = (u32 *)D_801549D8[i].pal;
#else
                src = D_80154A08[pal].palette;
                dst = D_801549D8[i].palette;
#endif
                for (j = 0; j < 8; j++) {
                    *dst++ = *src++;
                }
                D_80154B78[i] = pal;
            }
        }
    }

    for (i = 0; i < D_80158E98; i++) {
        old = D_80154638[i].spirit;
        if (func_8011D328(i, &D_80154638[i].spirit, &D_80154638[i].special)) {
            if (D_80154638[i].spirit != old) {
                if (old < D_80154638[i].spirit) {
                    D_80154638[i].id |= 0x40;
                } else {
                    D_80154638[i].id |= 0x80;
                }
                D_80154638[i].flash = 6;
            }
        }
        D_800A84F0[i] = D_80154638[i].spirit;
        if (D_80154638[i].spirit < 40) {
            r = 0;
            g = sqrtf((f32)D_80154638[i].spirit * 0.025) * 255.0f;
            b = sqrtf((f32)(40 - D_80154638[i].spirit) * 0.025) * 255.0f;
        } else {
            r = sqrtf((f32)(D_80154638[i].spirit - 40) * (1.0 / 60)) * 255.0f;
            g = sqrtf((f32)(100 - D_80154638[i].spirit) * (1.0 / 60)) * 255.0f;
            b = 0;
        }
        if (D_80154638[i].id & 0xC0) {
            t = (f32)D_80154638[i].flash * (1.0 / 6);
            if (D_80154638[i].id & 0x40) {
                r = r * (1.0 - t) + t * 255.0f;
                g = g * (1.0 - t) + t * 223.0f;
                b = b * (1.0 - t) + t * 191.0f;
            } else {
                r = r * (1.0 - t) + t * 64.0f;
                g = g * (1.0 - t) + t * 64.0f;
                b = b * (1.0 - t) + t * 127.0f;
            }
            D_80154638[i].flash--;
            if (D_80154638[i].flash == 0) {
                D_80154638[i].id &= 0x3F;
            }
        }
        if (D_80158E98 >= 3 && !((D_80158E96 >> i) & 1)) {
            r >>= 1;
            g >>= 1;
            b >>= 1;
        }
        if (D_80154638[i].spirit < 100) {
            speed = (100 - D_80154638[i].spirit) * 0.5 + 3.0;
        } else {
            speed = 5;
        }
        if (D_80154638[i].time <= speed * 0.15) {
            off = (D_80154638[i].time * 10) / (speed * 0.15);
        } else {
            off = ((speed - D_80154638[i].time) * 10) / (speed * 0.85);
        }
        if (!(D_80154638[i].id & 0xC0)) {
            D_80154638[i].time++;
            if (D_80154638[i].time > speed) {
                D_80154638[i].time = 0;
            }
        }
        p.x = D_80144BF0[D_80154638[i].id & 3];
        p.y = D_80144C10[D_80154638[i].id & 3];
        p.r = 0xFF;
        p.g = 0xFF;
        p.b = 0xFF;
        p.a = 0xFF;
        if ((func_800EE5D8() >> i) & 1) {
#ifdef TARGET_PC
            D_80154B80[i].work->key &= ~0x80;
#else
            D_80154B80[i].node->flags &= ~0x80;
#endif
            p.y -= 5;
            p.ax = 0.47f;
            p.ay = 0.0f;
            p.sx = off * 0.02 + 1.1;
            p.sy = off * 0.02 + 0.7;
            func_800DC85C(&D_80154B80[i], &D_80154F08[i], &p);
            off = 0;
        } else if (D_80154638[i].spirit == 100 || D_80154638[i].spirit == 0) {
#ifdef TARGET_PC
            D_80154B80[i].work->key &= ~0x80;
#else
            D_80154B80[i].node->flags &= ~0x80;
#endif
            if (D_80154638[i].spirit == 100) {
                p.y += 2;
                p.ax = 0.5f;
                p.ay = 0.5f;
                p.sx = off * 0.04 + 1.4;
                p.sy = off * 0.02 + 0.8;
                func_800DC85C(&D_80154B80[i], &D_80154FD8[i], &p);
                off = 10;
                if (D_80154638[i].special < 150) {
                    if (D_80154638[i].blink == 0) {
#ifdef TARGET_PC
                        D_80154B80[i].work->key |= 0x80;
#else
                        D_80154B80[i].node->flags |= 0x80;
#endif
                    }
                    D_80154638[i].blink++;
                    if (D_80154638[i].blink > D_80144C18[(s16) (D_80154638[i].special / 60)]) {
                        D_80154638[i].blink = 0;
                    }
                }
            } else {
                p.y -= 5;
                p.ax = 0.47f;
                p.ay = 0.0f;
                p.sx = off * 0.02 + 1.1;
                p.sy = off * 0.02 + 0.7;
                func_800DC85C(&D_80154B80[i], &D_801550A8[i], &p);
                off = 0;
            }
        } else {
#ifdef TARGET_PC
            D_80154B80[i].work->key |= 0x80;
#else
            D_80154B80[i].node->flags |= 0x80;
#endif
        }
        p.x = D_80144BF0[D_80154638[i].id & 3];
        p.y = D_80144C10[D_80154638[i].id & 3];
        p.x -= D_80144BF8[D_80154638[i].id & 3];
        p.ax = D_80144C00[D_80154638[i].id & 3];
        p.ay = 0.0f;
        p.sx = (D_80154638[i].spirit + off) * 0.5f + 5.0;
        p.sy = 4.0f;
        p.r = r;
        p.g = g;
        p.b = b;
        p.a = 0xFF;
        func_800DC85C(&D_801556F0[i], &D_80155A60[i], &p);
#ifdef TARGET_PC
        if (D_80154668[i].work->key & 0x80) {
            D_80154668[i].work->key &= ~0x80;
            D_80155B50[i].work->key &= ~0x80;
            D_801556F0[i].work->key &= ~0x80;
#else
        if (D_80154668[i].node->flags & 0x80) {
            D_80154668[i].node->flags &= ~0x80;
            D_80155B50[i].node->flags &= ~0x80;
            D_801556F0[i].node->flags &= ~0x80;
#endif
        }
        /* the picture next to the meter: shown while a partner or a run-in is possible (inferred; two copies of the hide line,
         * as the ROM's register choice needs; they end up as one) */
        if (D_801594D0 != 0) {
#ifdef TARGET_PC
            D_80155198[i].work->key |= 0x80;
#else
            D_80155198[i].node->flags |= 0x80;
#endif
            continue;
        }
        if (!(D_80097EC0 & 0x110000)) {
            if (!(D_801532C4 & 8) && func_80138B14(i) && D_800A8968 < 10) {
#ifdef TARGET_PC
                D_80155198[i].work->key &= ~0x80;
#else
                D_80155198[i].node->flags &= ~0x80;
#endif
                continue;
            }
        } else if ((func_800EE130() & (0x11 << i)) && D_801532C4 % 6 >= 4) {
#ifdef TARGET_PC
            D_80155198[i].work->key &= ~0x80;
#else
            D_80155198[i].node->flags &= ~0x80;
#endif
            continue;
        }
#ifdef TARGET_PC
        D_80155198[i].work->key |= 0x80;
#else
        D_80155198[i].node->flags |= 0x80;
#endif
    }
    D_801532C4++;
}
