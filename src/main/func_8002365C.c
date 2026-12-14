#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's SpritePair, two addresses. */
typedef SpritePair Tex;
#else
typedef struct Tex {
    u8 *unk0;
    u32 unk4;
} Tex;
#endif
#ifdef TARGET_PC
/* PC: port_decls.h declares the record and D_80085720. */
typedef EffectLists Fx;
#else
typedef struct Fx {
    Gfx dl[3][0x40];
    u8 frame;
    u8 type;
    u8 idx;
    s8 timer;
    char pad604[4];
} Fx;
#endif
typedef struct S8C {
    u8 unk0;
    char pad1[2];
    s8 unk3;
    char pad4[0x88];
} S8C;
#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode, which is larger than on the N64. */
typedef SceneNode SDC;
#else
typedef struct SDC {
    char pad0[0xDC];
} SDC;
#endif
#ifdef TARGET_PC
/* PC: a word is as wide as a pointer, so a 32-bit command word is cast to u32, and an address goes through DL_ADDR.
 * */
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define GFX_ADDR(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
#else
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#endif
extern u16 D_80047EB0;
extern u8 D_80052CB4[];
extern u8 D_80052CBC[];
extern u8 D_80052CC4[];
extern u8 D_80052CCC[];
extern u8 D_80052CD4[];
extern u8 D_80052CDC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80084630 */
extern SDC D_80084630[];
#endif
extern Fx D_80085720[];
extern s32 D_80088158;
extern Tex D_80088198[];
extern S8C D_800A9C70[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80023250 */
Gfx *func_80023250(Tex *, Gfx *, u16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80023598 */
void func_80023598(SDC *, s32 *, Gfx *, s32);
#endif
u32 func_80034AE0(s32 *);

/* Steps the effect sprite n (D_80085720[n]) every second call: writes the next of its three display lists and hands
 * it on with the sprite's four vertices (func_80023598). A sprite of kind k shows D_80052CB4[k] frames, from the slot
 * D_80052CBC[k] of D_80088198 on. A frame: the primitive colour of the kind, from four tables of one byte per kind
 * (red D_80052CC4, green D_80052CCC, blue D_80052CD4, alpha D_80052CDC), or in the grey mode (D_80047EB0 is 1) a
 * fixed grey (white for kind 6); the material list (func_80023250); IA16 palettes on; the four vertices D_80088158,
 * drawn as two triangles; then palettes back to RGBA16. After the last frame the list is only the end, and
 * D_800A9C70[n] gets 1 at +0x00 and -1 at +0x03. */
void func_8002365C(s16 n) {
    u16 frame;
    u16 type;
    u8 idx;
    Gfx *gfx;
    SDC *fx;

    D_80085720[n].timer--;
    if (D_80085720[n].timer < 0) {
        frame = D_80085720[n].frame;
        idx = D_80085720[n].idx;
        gfx = D_80085720[n].dl[frame];
        type = D_80085720[n].type;
        fx = &D_80084630[n];
        if (idx < D_80052CB4[type]) {
            if (D_80047EB0 == 1) {
                if (type == 6) {
                    GFX(gfx++, 0xFA000000, 0xFFFFFF7F);
                } else {
                    GFX(gfx++, 0xFA000000, 0x7F7F7F7F);
                }
            } else {
                GFX(gfx++, 0xFA000000,
                    (D_80052CC4[type] << 24) | (D_80052CCC[type] << 16) | (D_80052CD4[type] << 8) | D_80052CDC[type]);
            }
            gfx = func_80023250(&D_80088198[idx + D_80052CBC[type]], gfx, type);
            GFX(gfx++, 0xD9DFFFFB, 0);
            GFX(gfx++, 0xE3001001, 0xC000);
#ifdef TARGET_PC
            GFX_ADDR(gfx++, 0x01004008, &D_80088158);
#else
            GFX(gfx++, 0x01004008, func_80034AE0(&D_80088158));
#endif
            GFX(gfx++, 0x06000204, 0x40206);
            GFX(gfx++, 0xE7000000, 0);
            GFX(gfx++, 0xD9FFFFFF, 0x200004);
            GFX(gfx++, 0xE2001E01, 0);
            GFX(gfx++, 0xE3001001, 0x8000);
            GFX(gfx++, 0xDF000000, 0);
            D_80085720[n].idx++;
        } else {
            D_800A9C70[n].unk0 = 1;
            D_800A9C70[n].unk3 = -1;
            GFX(gfx, 0xDF000000, 0);
        }
        func_80023598(fx, &D_80088158, D_80085720[n].dl[frame], 4);
        D_80085720[n].timer = 1;
        frame++;
        D_80085720[n].frame = frame % 3;
    }
}
