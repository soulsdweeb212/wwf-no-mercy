#include "common.h"

typedef struct { char p0[0x18]; u8 b18; char p19[0xC3]; } S;
typedef struct { u8 b; char p1[0xDB]; } S8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8002312C */
void func_8002312C(s16);
#endif
extern S8 D_80077EE8[];
extern S D_800785B0[];
extern u8 D_8007A2A8;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007A36C */
extern s32 D_8007A36C;
#endif
extern S8 D_8007A3C8[];
extern u8 D_8007AB40;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007AC04 */
extern s32 D_8007AC04;
#endif
extern S8 D_8007AC58[];
extern char D_8007B080[];
extern S8 D_8007B6F8[];
extern u8 D_8007B7D4;
extern u8 D_8007D78C;
extern s32 D_8007D790;
extern s32 D_8007D79C;
extern s32 D_80097EC0;
extern s32 D_800A9950;

void func_8001E7A4(s16 arg0) {
    s32 i;
    s32 j;
    S *p;
    u8 *q;
#ifdef TARGET_PC
    /* PC: b is an address. */
    u8 *b;
    s32 off;
#else
    s32 b;
    s32 off;
#endif

    if (arg0) {
        p = D_800785B0;
        for (i = 0; i < D_8007D790; i++, p++) {
            p->b18 &= 0x7F;
        }
        if (D_8007AC04) {
            for (i = 0xF; i < 0x19; i += 3) {
                p = &D_800785B0[i];
                p->b18 |= 0x80;
            }
        }
        if (D_8007A36C) {
            q = &D_8007A2A8;
            *q &= 0x7F;
        }
        if (D_80097EC0 & 0x10000) {
            for (i = 0; i < 7; i++) {
                D_8007A3C8[i].b &= 0x7F;
            }
            q = &D_8007AB40;
            *q &= 0x7F;
        }
        for (i = 1; i < 8; i++) {
            D_80077EE8[i].b &= 0x7F;
        }
        D_8007B7D4 &= 0x7F;
        if (!(D_800A9950 & 0x100000) && !(D_80097EC0 & 0x10000)) {
            for (i = 0; i < 4; i++) {
                D_8007AC58[i].b &= 0x7F;
            }
            D_8007D78C = 0;
            i = 0;
#ifdef TARGET_PC
            b = (u8 *)D_8007B080;
#else
            b = (s32)D_8007B080;
#endif
            off = 0;
            do {
#ifdef TARGET_PC
                q = b + off;
#else
                q = (u8 *)(off + b);
#endif
                j = 0;
                q += 0x18;
                do {
                    *q &= 0x7F;
                    j++;
                    q += 0xDC;
                } while (j < 3);
                i++;
                off += 0x294;
            } while (i < 2);
        }
    } else {
        for (i = 0; i < 0x19; i++) {
            D_800785B0[i].b18 |= 0x80;
        }
        if (D_8007A36C) {
            q = &D_8007A2A8;
            *q |= 0x80;
        }
        if (!D_8007D79C) {
            for (i = 0; i < 7; i++) {
                D_8007A3C8[i].b |= 0x80;
            }
            q = &D_8007AB40;
            *q |= 0x80;
        }
        for (i = 0; i < 8; i++) {
            D_80077EE8[i].b |= 0x80;
        }
        for (i = 0; i < 2; i++) {
            D_8007B6F8[i].b |= 0x80;
        }
        for (i = 0; i < 4; i++) {
            D_8007AC58[i].b |= 0x80;
        }
        D_8007D78C = 3;
        i = 0;
#ifdef TARGET_PC
        b = (u8 *)D_8007B080;
#else
        b = (s32)D_8007B080;
#endif
        off = 0;
        do {
#ifdef TARGET_PC
            q = b + off;
#else
            q = (u8 *)(off + b);
#endif
            j = 0;
            q += 0x18;
            do {
                *q |= 0x80;
                j++;
                q += 0xDC;
            } while (j < 3);
            i++;
            off += 0x294;
        } while (i < 2);
    }
    func_8002312C(arg0);
}
