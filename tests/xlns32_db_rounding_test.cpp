// Test file for xlns32 ideal subtraction next to the singularity: -1 + 2^(-z/2^23)
// Here the Gaussian log db is negative, and it must be rounded to nearest.
// The expected logs are log2(1 - 2^(-z/2^23)) * 2^23 computed with 40 digits,
// then rounded to nearest. The Python xlns package (xl.xlnssetF(23)) is not
// exact here: its base xlnsB = 2.0**(2**-23) is a rounded double, so for some z,
// such as z = 1, it gives a log one unit off.
// Usage:  g++ -std=c++11 xlns32_db_rounding_test.cpp -o xlns32_db_rounding_test && ./xlns32_db_rounding_test
//         (also with -Dxlns32_alt; exit status is 1 if any result differs)

#define xlns32_ideal
#include "../xlns32.cpp"

#include <cstdio>

int main() {
    static const struct { long z, expected; } cases[] = {
        {       1, -197373598 },
        {       2, -188984991 },
        {       3, -184077970 },
        {       5, -177895856 },
        {      10, -169507250 },
        {     100, -141640943 },
        {    1000, -113775040 },
        {   10000,  -85913187 },
        { 1000000,  -30672040 },
        { 4194304,  -14860866 },
        { 8388607,   -8388609 },
    };
    printf("xlns32 db rounding test\n");
    printf("        z         got    expected\n");
    int bad = 0;
    for (auto& c : cases) {
        xlns32 y = (xlns32)(((-c.z) & xlns32_logmask) ^ xlns32_logsignmask);  // 2^(-z/2^23)
        xlns32 r = xlns32_add(xlns32_neg_one, y);
        long got = (long)(r & xlns32_logmask) - (long)xlns32_logsignmask;
        printf("  %7ld  %10ld  %10ld\n", c.z, got, c.expected);
        if (got != c.expected || !xlns32_sign(r)) bad++;
    }
    printf("%d of %d differ\n", bad, (int)(sizeof(cases) / sizeof(cases[0])));
    return bad != 0;
}
