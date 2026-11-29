#include "common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Pl {
    char p0[0x14]; s32 u14; s32 u18; char p1C[0x44]; s32 u60; s32 u64;
    char p68[0x18]; u16 u80; u16 u82; char p84[6]; u16 u8A; char p8C[0x12];
    s16 u9E; s16 uA0; char pA2[0x5E]; f32 u100; char p104[8]; s32 u10C;
    char p110[0x10]; V3 u120; char p12C[0x358 - 0x12C];
} Pl;
typedef struct Item { s32 id; s32 u4; f32 u8; V3 a; V3 b; s32 u24; } Item;
typedef struct Obj { char p0[4]; s32 u4; char p8[0x18]; u16 u20; char p22[0x22]; V3 u44; char p50[0x64]; } Obj;
extern Pl D_80159990[4];
extern Obj D_8016AE10[7];
extern f64 D_8014E820;
extern f64 D_8014E828;
f32 func_8012E0F0(f32);
void func_8012E578(void *, void *);
void func_8012EB34(void *, void *, void *);

void func_800EBD2C(Pl *arg0, Item *arg1) {
    Item tmp;
    f32 sp38[10];
    s32 n, i, j, k;
    Obj *o;
    u16 f82, f8A;
    j = 10;
    for (i = 0; i < 11; i++) { arg1[j].id = -1; j--; }
    if ((arg0->u80 & 8) || (arg0->u8A & 0x2000) || (arg0->u82 & 0x400)) {
        func_8012E578(arg0, &arg1[10].a);
    } else {
        arg1[10].u24 = arg0->u10C;
        arg1[10].a.y = 0;
        arg1[10].a.x = 33.0f;
        arg1[10].a.z = 33.0f;
        arg1[10].b = arg0->u120;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (D_80159990[i].uA0 == -1) continue;
        if (D_80159990[i].u9E == arg0->u9E) continue;
        if (D_80159990[i].u14 == 0xA3 && D_80159990[i].u18 < 0xF) continue;
        f82 = D_80159990[i].u82;
        if (!((arg0->u82 & 0x7FF & f82) || ((arg0->u82 | f82) & 0x1000))) continue;
        f8A = D_80159990[i].u8A;
        if (f8A & 0x40) continue;
        if ((f82 & 0x400) && D_80159990[i].u64 != arg0->u60) continue;
        if ((D_80159990[i].u80 & 8) || (f8A & 0x2000) || (f82 & 0x400)) {
            func_8012E578(&D_80159990[i], &arg1[n].a);
        } else {
            arg1[n].u24 = D_80159990[i].u10C;
            arg1[n].a.x = 33.0f;
            arg1[n].a.z = 33.0f;
            arg1[n].a.y = 0;
            arg1[n].b = D_80159990[i].u120;
        }
        func_8012EB34(&arg1[10].b, &arg1[n].b, sp38);
        arg1[n].id = i;
        arg1[n].u8 = sp38[4];
        arg1[n].u4 = (s32)sp38[7];
        n++;
    }
    if (!(arg0->u82 & 2)) {
        for (i = 0; i < 7; i++) {
            o = &D_8016AE10[i];
            if (o->u4 != 0x19) continue;
            if (!(o->u20 & 4)) continue;
            if (!(o->u20 & 0x100)) continue;
            {
                f32 f = (f32)((f64)o->u44.y - D_8014E820);
                if (arg0->u82 & 0x1000) f = arg0->u100;
                if ((f64)func_8012E0F0(f - arg0->u100) < D_8014E828) {
                    arg1[n].a.x = 60.0f;
                    arg1[n].a.z = 60.0f;
                    arg1[n].a.y = 0;
                    arg1[n].u24 = 0;
                    arg1[n].b = o->u44;
                    func_8012EB34(&arg1[10].b, &arg1[n].b, sp38);
                    arg1[n].id = i + 0x64;
                    arg1[n].u8 = sp38[4];
                    arg1[n].u4 = (s32)sp38[7];
                    n++;
                }
            }
        }
    }
    for (i = 0; i < n - 1; i++) {
        for (k = i + 1; k < n; k++) {
            if (arg1[i].u8 > arg1[k].u8) {
                tmp = arg1[i];
                arg1[i] = arg1[k];
                arg1[k] = tmp;
            }
        }
    }
}
