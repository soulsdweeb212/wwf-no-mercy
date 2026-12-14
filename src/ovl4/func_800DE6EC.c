#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef SceneNode Model;
typedef ModelPart Sprite;
typedef SpritePair Image;
#else
/* scene object */
typedef struct Model {
    u8 pad0[0xDC];
} Model;

typedef struct Sprite {
    u8 pad0[0x34];
} Sprite;

typedef struct Image {
    s32 unk0;
    s32 unk4;
} Image;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_801532E0[];
#endif
extern Image D_80153730[];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Sprite D_80153948[];
extern Sprite D_801539E8[];
extern Sprite D_80153E00[][10];
extern Sprite D_80154210[][10];
#endif
extern Image D_801549D8[];
extern Image D_801549F8[];
extern Image D_80154A08[];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Sprite D_80154AA8[];
#endif
extern Image D_80154EF0;
extern Image D_80154EF8;
extern Image D_80154F00;
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Sprite D_80154F08[];
extern Sprite D_80154FD8[];
extern Sprite D_801550A8[];
#endif
extern Image D_80155178[];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Sprite D_80155508[];
extern Sprite D_801556B8;
extern Sprite D_80155A60[];
extern Sprite D_80155EC0[];
#endif
extern Image D_80157CD0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Sprite D_80157E10;
extern Sprite D_80157F28;
extern Model D_80157F60[][3];
#endif

void func_8000FFE4(Model *);
void func_80010034(Sprite *);
void func_80010120(Image *);
void func_800DCBF0(void);

void func_800DE6EC(void) {
    u32 i;
    u32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            func_8000FFE4(&D_80157F60[i][j]);
        }
    }
    for (i = 0; i < 5; i++) {
        func_8000FFE4(&D_801532E0[i]);
    }
    for (i = 0; i < 11; i++) {
        func_80010120(&D_80153730[i]);
    }
    for (i = 0; i < 3; i++) {
        func_80010034(&D_80153948[i]);
        func_80010034(&D_801539E8[i]);
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 10; i++) {
            func_80010034(&D_80153E00[j][i]);
            func_80010034(&D_80154210[j][i]);
        }
    }
    for (i = 0; i < 12; i++) {
        func_80010120(&D_80157CD0[i]);
    }
    func_80010034(&D_80157E10);
    func_80010034(&D_80157F28);
    for (i = 0; i < 4; i++) {
        func_80010120(&D_801549D8[i]);
    }
    for (i = 0; i < 2; i++) {
        func_80010120(&D_801549F8[i]);
    }
    for (i = 0; i < 20; i++) {
        func_80010120(&D_80154A08[i]);
    }
    func_80010120(&D_80154EF0);
    func_80010120(&D_80154EF8);
    func_80010120(&D_80154F00);
    for (i = 0; i < 4; i++) {
        func_80010120(&D_80155178[i]);
    }
    for (i = 0; i < 4; i++) {
        func_80010034(&D_80154AA8[i]);
        func_80010034(&D_80155A60[i]);
        func_80010034(&D_80154F08[i]);
        func_80010034(&D_80154FD8[i]);
        func_80010034(&D_801550A8[i]);
        func_80010034(&D_80155508[i]);
        func_80010034(&D_80155EC0[i]);
    }
    func_80010034(&D_801556B8);
    func_800DCBF0();
}
