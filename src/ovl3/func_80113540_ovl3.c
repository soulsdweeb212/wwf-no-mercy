#include "common.h"

typedef struct {
    u8 *text;
    char unk4[4];
    s32 size;
    s16 width;
    s16 height;
    u16 textWidth;
    s32 unk14[3];
} TextInfo;

void func_80008E9C(TextInfo *, s32);

/* width in pixels of a text */
s16 func_80113540_ovl3(u8 *text) {
    TextInfo info;

    info.text = text;
    func_80008E9C(&info, 0);
    return info.textWidth;
}
