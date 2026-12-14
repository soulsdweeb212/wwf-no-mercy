#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's and port_decls.h's, which are larger than on the N64. */
typedef SpritePair T8;
typedef MeshPart T10;
typedef TexPart T14;
typedef MeshRing T24;
void func_8000D610(T10 *);
#else
typedef struct { char p[8]; } T8;
typedef struct { char p[0x10]; } T10;
typedef struct { char p[0x14]; } T14;
typedef struct { char p[0x24]; } T24;
void func_8000D610(T10 *);
#endif
void func_8000DD30(T14 *);
void func_8000DE40(T24 *);
void func_80010120(T8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800105B4 */
void func_800105B4(void *, s32, s32);
#endif
#ifdef TARGET_PC
void func_80010938(ModelPool *);
#else
void func_80010938(T10 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80084DF0 */
extern s32 D_80084DF0[];
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
extern ModelPart D_80084E78[2], D_80084EE0[2], D_80084F48[1], D_80084F80[2], D_80084FE8[1], D_80085020[1];
extern ModelPart D_80085058[1], D_80085090[1], D_800850C8[1], D_80085100[1], D_80085138[1], D_80085170[1];
extern ModelPart D_800851A8[2], D_80085210[1], D_80085248[1], D_80085280[1], D_800852B8[1], D_800852F0[1];
extern ModelPart D_80085328[1], D_80085360[1], D_80085398[1], D_800853D0[1], D_80085408[1], D_80085440[2];
extern ModelPart D_800854A8[2], D_800855E0[1], D_80085618[2], D_80085680[1], D_800856B8[2];
#else
extern char D_80084E78[], D_80084EE0[], D_80084F48[], D_80084F80[], D_80084FE8[], D_80085020[], D_80085058[], D_80085090[], D_800850C8[], D_80085100[], D_80085138[], D_80085170[], D_800851A8[], D_80085210[], D_80085248[], D_80085280[], D_800852B8[], D_800852F0[], D_80085328[], D_80085360[], D_80085398[], D_800853D0[], D_80085408[], D_80085440[], D_800854A8[], D_800855E0[], D_80085618[], D_80085680[], D_800856B8[];
#endif
extern T8 D_80088198[];
extern T24 D_800885E8[];
extern T10 D_80088678[];
extern T14 D_800886B8[];
#ifdef TARGET_PC
extern ModelPool D_80088708[];
#else
extern T10 D_80088708[];
#endif
extern T8 D_80088AB8[];
extern u8 D_80097FD8;

void func_80024AE4(void) {
    u32 i;

    func_800105B4(D_80084E78, D_80084DF0[0], 2);
    D_80084DF0[0] = 0;
    func_800105B4(D_80084EE0, D_80084DF0[1], 2);
    D_80084DF0[1] = 0;
    func_800105B4(D_80084F48, D_80084DF0[2], 1);
    D_80084DF0[2] = 0;
    func_800105B4(D_80084F80, D_80084DF0[3], 2);
    D_80084DF0[3] = 0;
    func_800105B4(D_80084FE8, D_80084DF0[4], 1);
    D_80084DF0[4] = 0;
    func_800105B4(D_80085020, D_80084DF0[5], 1);
    D_80084DF0[5] = 0;
    func_800105B4(D_80085058, D_80084DF0[6], 1);
    D_80084DF0[6] = 0;
    func_800105B4(D_80085090, D_80084DF0[7], 1);
    D_80084DF0[7] = 0;
    func_800105B4(D_800850C8, D_80084DF0[8], 1);
    D_80084DF0[8] = 0;
    func_800105B4(D_80085100, D_80084DF0[9], 1);
    D_80084DF0[9] = 0;
    func_800105B4(D_80085138, D_80084DF0[10], 1);
    D_80084DF0[10] = 0;
    func_800105B4(D_80085210, D_80084DF0[13], 1);
    D_80084DF0[13] = 0;
    func_800105B4(D_80085170, D_80084DF0[11], 1);
    D_80084DF0[11] = 0;
    func_800105B4(D_800851A8, D_80084DF0[12], 2);
    D_80084DF0[12] = 0;
    func_800105B4(D_80085248, D_80084DF0[14], 1);
    D_80084DF0[14] = 0;
    func_800105B4(D_80085280, D_80084DF0[15], 1);
    D_80084DF0[15] = 0;
    func_800105B4(D_800852B8, D_80084DF0[16], 1);
    D_80084DF0[16] = 0;
    func_800105B4(D_800852F0, D_80084DF0[17], 1);
    D_80084DF0[17] = 0;
    func_800105B4(D_80085328, D_80084DF0[18], 1);
    D_80084DF0[18] = 0;
    func_800105B4(D_800853D0, D_80084DF0[19], 1);
    D_80084DF0[19] = 0;
    func_800105B4(D_80085360, D_80084DF0[20], 1);
    D_80084DF0[20] = 0;
    func_800105B4(D_80085398, D_80084DF0[21], 1);
    D_80084DF0[21] = 0;
    func_800105B4(D_80085408, D_80084DF0[22], 1);
    D_80084DF0[22] = 0;
    func_800105B4(D_80085440, D_80084DF0[23], 2);
    D_80084DF0[23] = 0;
    func_800105B4(D_800854A8, D_80084DF0[24], 2);
    D_80084DF0[24] = 0;
    if (D_80097FD8 == 2 || D_80097FD8 == 3) {
        func_800105B4(D_800855E0, D_80084DF0[26], 1);
        D_80084DF0[26] = 0;
        func_800105B4(D_80085618, D_80084DF0[27], 2);
        D_80084DF0[27] = 0;
        func_800105B4(D_80085680, D_80084DF0[28], 1);
        D_80084DF0[28] = 0;
        func_800105B4(D_800856B8, D_80084DF0[29], 2);
        D_80084DF0[29] = 0;
    }
    for (i = 0; i < 0x1A; i++) {
        func_80010120(&D_80088198[i]);
    }
    for (i = 0; i < 4; i++) {
        func_8000DE40(&D_800885E8[i]);
    }
    for (i = 0; i < 4; i++) {
        func_8000D610(&D_80088678[i]);
        func_80010938(&D_80088708[i]);
    }
    for (i = 0; i < 4; i++) {
        func_8000DD30(&D_800886B8[i]);
    }
    func_80010120(&D_80088AB8[0]);
    func_80010120(&D_80088AB8[1]);
}
