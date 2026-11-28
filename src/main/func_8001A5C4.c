#include "common.h"

typedef struct { s16 b[21]; } S;
extern S D_80077120[];
void func_8001A5C4(s16 i, S *dst) {
    *dst = D_80077120[i];
}
