#include "common.h"

extern s8 D_80063539;

/* func_80005BD8 - name: setPortsInUse(mask)
 * Sets D_80063539, a bit per port. func_80005818 copies it into D_80063538 ("ports the game uses") at its next read.
 * The match (func_800D9990) calls it with 0xF, so the game counts all four ports as in use; a port with no controller
 * still reads as nothing pressed, because func_80005818 zeroes a port whose read has an error. Overlay 1 calls it too.
 * D_80063538 is not the answer of the plugged-controllers query: that goes into D_80063388 (4 bytes per port, the
 * error byte at +3 is 0 for a controller that is there). */
void func_80005BD8(s8 arg0) {
    D_80063539 = arg0;
}
