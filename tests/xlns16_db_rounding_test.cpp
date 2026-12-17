// Test file for xlns16 subtraction next to the singularity: -1 + 2^(-z/128), z = 1..127
// Here the Gaussian log db is negative, and it must be rounded to nearest.
// The expected logs come from the Python xlns package:
//   xl.xlnssetF(7); [(xl.xlns(-1)+xl.xlnsB**(-z)).x for z in range(1,128)]
// All options in xlns16testcase.h use the ideal db here, so all must pass.
// Usage:  g++ -std=c++11 -Dxlns16case=1 xlns16_db_rounding_test.cpp -o xlns16_db_rounding_test && ./xlns16_db_rounding_test
//         (xlns16case may be 0 to 5; exit status is 1 if any result differs)

#include "../xlns16testcase.h"
#include "../xlns16.cpp"

#include <cstdio>

static const int expected[127] = {
    -964, -837, -762, -710, -669, -636, -608, -584, -562, -543, -526, -511, -496, -483, -471, -460,
    -449, -439, -429, -420, -412, -404, -396, -389, -382, -375, -368, -362, -356, -350, -345, -339,
    -334, -329, -324, -320, -315, -311, -306, -302, -298, -294, -290, -286, -283, -279, -276, -272,
    -269, -266, -263, -259, -256, -253, -250, -248, -245, -242, -239, -237, -234, -232, -229, -227,
    -224, -222, -220, -217, -215, -213, -211, -209, -207, -205, -203, -201, -199, -197, -195, -193,
    -191, -189, -188, -186, -184, -182, -181, -179, -178, -176, -174, -173, -171, -170, -168, -167,
    -165, -164, -162, -161, -160, -158, -157, -156, -154, -153, -152, -150, -149, -148, -147, -146,
    -144, -143, -142, -141, -140, -139, -137, -136, -135, -134, -133, -132, -131, -130, -129,
};

int main() {
    printf("xlns16 db rounding test: %s", xlns16_whatcase);
    printf("    z  got  expected\n");
    int bad = 0;
    for (int z = 1; z <= 127; z++) {
        xlns16 y = (xlns16)(((-z) & xlns16_logmask) ^ xlns16_logsignmask);  // 2^(-z/128)
        xlns16 r = xlns16_add(xlns16_neg_one, y);
        int got = (int)(r & xlns16_logmask) - xlns16_logsignmask;
        if (got != expected[z-1] || !xlns16_sign(r)) {
            printf("  %3d  %4d  %4d\n", z, got, expected[z-1]);
            bad++;
        }
    }
    printf("%d of 127 differ\n", bad);
    return bad != 0;
}
