#include "common.h"

typedef struct { f32 x, y, z; } V;
typedef struct {
    char p0[0x2C]; int f2C; char p30[0xA2]; s16 hD2; char pD4[0x28]; f32 fFC; char p100[4]; f32 f104; char p108[4]; int f10C;
    char p110[0x10]; f32 f120; f32 f124; f32 f128; char p12C[0x16C]; int f298;
} A;
typedef struct { char p0[0x2C]; int f2C; char p30[0x48]; int f78; char p7c[0x2A]; s16 hA6; char pA8[0x54]; V vFC; } B;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_8012E294 */
extern int func_8012E13C();
extern int func_8012E294();
#endif
extern void func_8012E374();
extern void func_800EBB28();
extern void func_800EBBF4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848();
#endif

void func_80128014(A *a, B *b) {
    V v1, v2;
    int s3;
    a->hD2 = 6;
    if (b->f78 & 0x800) {
        s3 = 0x2E86;
        if (b->f78 & 0x80) {
            a->f2C = b->f2C;
        } else {
            s3 = 0x2E82;
            a->f2C = func_8012E13C(b->f2C, 0x800);
        }
    }
    if (b->f78 & 0x100) {
        s3 = 0x2E8E;
        if (b->f78 & 0x80) {
            a->f2C = b->f2C;
        } else {
            s3 = 0x2E8A;
            a->f2C = func_8012E13C(b->f2C, 0x800);
        }
    }
    if (b->f78 & 0x200) {
        s3 = 0x2E92;
        a->f2C = func_8012E13C(b->f2C, 0x800);
        func_800EBBF4(a, (char *)a + 0xFC);
    }
    if (b->f78 & 0x400) {
        a->f2C = func_8012E13C(b->f2C, 0x800);
        v1.x = 0;
        v1.y = 0;
        v1.z = 82.5f;
        func_8012E374((char *)b + 0xFC, &v1, func_8012E13C(a->f2C, 0x800), &v2);
        s3 = 0x2E96;
        v2.y = a->f124;
        func_800EBB28(a, (char *)a + 0x120, &v2, a->hD2);
    }
    if (b->f78 & 0xC80) {
        a->fFC = a->f120;
        a->f104 = a->f128;
    }
    if (b->f78 & 0x200000) {
        s3 = b->hA6 + 1;
    }
    a->f298 = func_8012E294(a->f2C, a->f10C) / a->hD2;
    func_8012F848(a, s3, 2);
}
