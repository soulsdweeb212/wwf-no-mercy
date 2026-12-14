#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose fields have other names than here. */
typedef SceneNode S;
#define b18 unk18
#else
typedef struct { char p0[0x18]; u8 b18; char p19[0xC3]; } S;
typedef struct { u8 b; char p1[0xDB]; } S8;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8002312C */
void func_8002312C(s16);
#endif
#ifndef TARGET_PC /* on PC, the code uses the arrays of port_decls.h, whose unk18 fields the others are */
extern S8 D_80077EE8[];
extern S D_800785B0[];
extern u8 D_8007A2A8;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007A36C */
extern s32 D_8007A36C;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007A3B0 and D_8007AB28, whose unk18 fields these are */
extern S8 D_8007A3C8[];
extern u8 D_8007AB40;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007AC04 */
extern s32 D_8007AC04;
#endif
#ifndef TARGET_PC /* on PC, the code uses the arrays of port_decls.h, whose unk18 fields the others are */
extern S8 D_8007AC58[];
extern char D_8007B080[];
extern S8 D_8007B6F8[];
extern u8 D_8007B7D4;
#endif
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
#ifndef TARGET_PC /* on PC, the code below indexes the six records of D_8007B080 */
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
#ifdef TARGET_PC
            q = &D_8007A290.unk18;
#else
            q = &D_8007A2A8;
#endif
            *q &= 0x7F;
        }
        if (D_80097EC0 & 0x10000) {
            for (i = 0; i < 7; i++) {
#ifdef TARGET_PC
                D_8007A3B0[i].unk18 &= 0x7F;
#else
                D_8007A3C8[i].b &= 0x7F;
#endif
            }
#ifdef TARGET_PC
            q = &D_8007AB28.unk18;
#else
            q = &D_8007AB40;
#endif
            *q &= 0x7F;
        }
        for (i = 1; i < 8; i++) {
#ifdef TARGET_PC
            D_80077ED0[i].unk18 &= 0x7F;
#else
            D_80077EE8[i].b &= 0x7F;
#endif
        }
#ifdef TARGET_PC
        D_8007B6E0[1].unk18 &= 0x7F;
#else
        D_8007B7D4 &= 0x7F;
#endif
        if (!(D_800A9950 & 0x100000) && !(D_80097EC0 & 0x10000)) {
            for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
                D_8007AC40[i].unk18 &= 0x7F;
#else
                D_8007AC58[i].b &= 0x7F;
#endif
            }
            D_8007D78C = 0;
#ifdef TARGET_PC
            for (j = 0; j < 6; j++) {
                D_8007B080[j].unk18 &= 0x7F;
            }
#else
            i = 0;
            b = (s32)D_8007B080;
            off = 0;
            do {
                q = (u8 *)(off + b);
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
#endif
        }
    } else {
        for (i = 0; i < 0x19; i++) {
            D_800785B0[i].b18 |= 0x80;
        }
        if (D_8007A36C) {
#ifdef TARGET_PC
            q = &D_8007A290.unk18;
#else
            q = &D_8007A2A8;
#endif
            *q |= 0x80;
        }
        if (!D_8007D79C) {
            for (i = 0; i < 7; i++) {
#ifdef TARGET_PC
                D_8007A3B0[i].unk18 |= 0x80;
#else
                D_8007A3C8[i].b |= 0x80;
#endif
            }
#ifdef TARGET_PC
            q = &D_8007AB28.unk18;
#else
            q = &D_8007AB40;
#endif
            *q |= 0x80;
        }
        for (i = 0; i < 8; i++) {
#ifdef TARGET_PC
            D_80077ED0[i].unk18 |= 0x80;
#else
            D_80077EE8[i].b |= 0x80;
#endif
        }
        for (i = 0; i < 2; i++) {
#ifdef TARGET_PC
            D_8007B6E0[i].unk18 |= 0x80;
#else
            D_8007B6F8[i].b |= 0x80;
#endif
        }
        for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
            D_8007AC40[i].unk18 |= 0x80;
#else
            D_8007AC58[i].b |= 0x80;
#endif
        }
        D_8007D78C = 3;
#ifdef TARGET_PC
        for (j = 0; j < 6; j++) {
            D_8007B080[j].unk18 |= 0x80;
        }
#else
        i = 0;
        b = (s32)D_8007B080;
        off = 0;
        do {
            q = (u8 *)(off + b);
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
#endif
    }
    func_8002312C(arg0);
}
