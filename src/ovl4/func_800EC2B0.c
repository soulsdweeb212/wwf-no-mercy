#include "common.h"

extern float D_80145060[];
extern float D_80145078[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
int func_80131BD0(void *, float *);
#endif

void func_800EC2B0(u8 *arg0) {
    float v[3];
    switch (*(s16 *)(arg0 + 0xA6)) {
    case 0x2EB1:
    case 0x2EB3:
        switch (*(s16 *)(arg0 + 0xCC)) {
        case 0:
            v[0] = 0.0f;
            v[2] = D_80145060[*(s16 *)(arg0 + 0xA4)];
            break;
        case 1:
            v[0] = D_80145060[*(s16 *)(arg0 + 0xA4)];
            v[2] = 0.0f;
            break;
        case 2:
            v[0] = 0.0f;
            v[2] = -D_80145060[*(s16 *)(arg0 + 0xA4)];
            break;
        case 3:
            v[0] = -D_80145060[*(s16 *)(arg0 + 0xA4)];
            v[2] = 0.0f;
            break;
        }
        v[1] = 0.0f;
        func_80131BD0(arg0, v);
        break;
    case 0x2EB2:
    case 0x2EB4:
        switch (*(s16 *)(arg0 + 0xCC)) {
        case 0:
            v[0] = 0.0f;
            v[2] = D_80145078[*(s16 *)(arg0 + 0xA4)];
            break;
        case 1:
            v[0] = D_80145078[*(s16 *)(arg0 + 0xA4)];
            v[2] = 0.0f;
            break;
        case 2:
            v[0] = 0.0f;
            v[2] = -D_80145078[*(s16 *)(arg0 + 0xA4)];
            break;
        case 3:
            v[0] = -D_80145078[*(s16 *)(arg0 + 0xA4)];
            v[2] = 0.0f;
            break;
        }
        v[1] = 0.0f;
        func_80131BD0(arg0, v);
        break;
    }
}
