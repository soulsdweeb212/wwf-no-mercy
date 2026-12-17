#include "common.h"

void func_8001B548(s16);
#ifdef TARGET_PC
/* PC: the type of func_8001C62C's definition (an s32, s16 here). */
void func_8001C62C(s32);
#else
void func_8001C62C(s16);
#endif
void func_8001E7A4(int);
void func_8001F2D8(s16, f32, f32 *);
void func_80020B58(s16, f32, f32 *);
void func_8002173C(int);
void func_8002312C(int);
extern f32 D_80050690[][4];
extern s8 D_8007D796;
extern s8 D_8007D797;
extern s16 D_800A8968;

void func_8001B3E4(s16 arg0) {
    f32 v[4];
    s16 t;
    if (arg0 >= 10) {
        func_8001E7A4(0);
        t = arg0 - 10;
        v[0] = D_80050690[t][0];
        v[1] = D_80050690[t][1];
        v[2] = D_80050690[t][2];
        v[3] = D_80050690[t][3];
        if (D_800A8968 < 10) {
            D_800A8968 = arg0;
            if (D_8007D797 != 0) {
                func_80020B58(t, 1.0f, v);
                return;
            }
            D_8007D797 = 1;
            func_8001F2D8(t, 1.0f, v);
            return;
        }
        D_800A8968 = arg0;
        func_80020B58(t, 1.0f, v);
        return;
    }
    func_8002312C(1);
    if (D_800A8968 < 10 || (func_8002173C(0), D_8007D796 != 0)) {
        func_8001C62C(arg0);
        return;
    }
    D_8007D796 = 1;
    func_8001B548(arg0);
}
