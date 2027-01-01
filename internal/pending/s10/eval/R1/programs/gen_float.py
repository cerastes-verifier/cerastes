#!/usr/bin/env python3
"""gen_float.py > spec_float.txt : floating constants that the front end folds to an integer (conversions, comparisons)."""
EXPRS = r'''(int)1e10
(int)2147483647.9
(int)2147483648.0
(int)-2147483648.9
(int)-2147483649.0
(unsigned)4294967295.9
(unsigned)4294967296.0
(unsigned)-0.5
(unsigned)-1.0
(unsigned char)255.9
(unsigned char)256.0
(unsigned char)-0.9
(signed char)128.0
(char)-128.9
(long long)9.3e18
(long long)9223372036854775807.0
(long long)-9223372036854775808.0
(unsigned long long)1.8446744073709552e19
(unsigned long long)1.8e19
(int)1e-400
(int)(1e308 * 10 > 1e308)
(int)(1.0 / 3.0 * 3.0 == 1.0)
0.1 + 0.2 == 0.3
0.1f + 0.2f == 0.3f
0.1L + 0.2L == 0.3L
0.1f == 0.1
(double)0.1f == 0.1
(float)0.1 == 0.1f
16777217.0f == 16777216.0f
(float)16777217 == 16777216.0f
(int)(float)16777217
(long long)(double)9007199254740993LL
(long long)(float)2147483647
(int)(float)2147483647 == 0
9007199254740993.0 == 9007199254740992.0
9007199254740995.0 == 9007199254740996.0
0.1 == 0.1000000000000000055511151231257827
4.9e-324 > 0
2.4e-324 > 0
2.5e-324 > 0
2.2250738585072011e-308 == 2.2250738585072014e-308
2.2250738585072012e-308 == 2.2250738585072014e-308
1.7976931348623158e308 < 1.7976931348623159e308
1e23 == 9.999999999999999e22
1e23 == 1.0000000000000001e23
5e-324 == 4.9406564584124654e-324
0x1p-1074 > 0
0x1.8p1 == 3.0
0x1.fffffffffffff8p0 == 2.0
0x1.fffffffffffff7p0 == 2.0
1.0f / 3.0f == 1.0 / 3.0
(double)(1.0f / 3.0f) < 1.0 / 3.0
3.0f * 1.1f == 3.3f
3.0 * 1.1 == 3.3
(int)(3.0 * 1.1 * 10)
(int)(0.29 * 100)
(int)(0.29f * 100)
(int)(1.15 * 100)
(int)(4.35 * 100)
(int)(1e15 + 0.3)
(int)-0.0
1 / 2.0 == 0.5
(int)(7 / 2 * 2.0)
(int)(7 / 2.0 * 2)
-7 / 2 == (int)-3.5
(int)-3.5
(int)-3.99999999999999999
(int)3.99999999999999999
(int)0.99999999999999999
(int)0.9999999999999999
(int)0.49999999999999997 + (int)0.5
(int)1.0e0f
(int)1.5L
(int)(1.5f + 1.5L)
(long)1e18
(long)1e18f
(int)1e9f
(int)3.4028235e38f == 0
3.4028235e38f == 3.4028234e38f
3.4028236e38f > 3.4028235e38f
1e-45f > 0
7e-46f > 0
1.17549435e-38f == 1.17549428e-38f
(int)(16777216.0f + 1.0f)
(int)(16777216.0 + 1.0)
(int)(16777216.0f + 1.0)
(int)(100000000.0f)
(int)123456789.0f
(int)0.1e1
(int).5e1
(int)5.e0
(int)0x10p0
(int)0x.8p1
(bool)0.0
(bool)-0.0
(bool)1e-320
(bool)0.1f
1.0 == 1
1.5 > 1
2 > 1.5f
(1.0, 2)
1.0 ? 2 : 3
0.0 ? 2 : 3
!0.5
!0.0
0.5 && 1
0.0 || 0.0
sizeof(1.0 + 1)
'''.strip().split('\n')
for n, e in enumerate(EXPRS):
    print(f'=== fl{n:03d}')
    print('int main(void)\n{')
    print(f'    RESULT: {e}')
    print('    return 0;\n}')
