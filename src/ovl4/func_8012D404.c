#include "common.h"

extern double D_80151078;
extern float func_8012E0F0(float);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
extern float func_8012EA74();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C and func_8012EE14 */
extern int func_8012EC5C();
extern void func_8012EE14();
#endif
extern void func_8012EE4C(void *, float, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F000 */
extern float func_8012F000();
#endif
extern int func_8012F328();

int func_8012D404(char *a, void *b, float c, float *out) {
    float sp10[4];
    float sp20[4];
    float sp30[4];
    float t, fs0, fs2;
    double fs1;
    char *p = a + 0x18;
    t = func_8012F000(func_8012EC5C(a, sp30), p, b);
    fs2 = t - c;
    if ((double)fs2 < 0.0 && ((fs1 = (double)c) == 0.0 || -c < t)) {
        func_8012EE4C(p, -t, sp10);
        func_8012EE14(b, sp10, sp20);
        fs0 = fs1 * D_80151078;
        if (func_8012F328(a, sp20) || func_8012EA74(func_8012EC5C(a, sp30), sp20) < fs0 || func_8012EA74(func_8012EC5C(a + 6, sp30), sp20) < fs0) {
            *out = func_8012E0F0(fs2);
            return 1;
        }
    }
    return 0;
}
