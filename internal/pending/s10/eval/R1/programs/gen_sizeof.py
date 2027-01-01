#!/usr/bin/env python3
"""gen_sizeof.py > spec_sizeof.txt : one program per expression under sizeof (the forms the page says all three readers agree on)."""
DECL = '''enum e { E0, E1 };
enum en { N0 = -1, N1 };
struct s { char m; short h; int a[3]; char str[5]; };
'''
LOCALS = '''    char c = 1;
    signed char sc = 1;
    unsigned char uc = 1;
    short sh = 1;
    unsigned short us = 1;
    int i = 1;
    unsigned u = 1;
    long l = 1;
    unsigned long ul = 1;
    long long ll = 1;
    bool b = 1;
    enum e ev = E1;
    enum en nv = N1;
    int arr[3] = {1, 2, 3};
    int *p = &arr[0];
    int *q = &arr[1];
    struct s st = {1, 2, {3, 4, 5}, {6, 7, 8, 9, 10}};
    struct s *ps = &st;
'''
EXPRS = '''c + c
+c
-uc
~us
sh * sh
b + b
!b
!p
u + ll
u + l
i + u
ul + ll
l + ll
sc << 40L
i << ll
ll >> i
us % uc
p - q
p + 1
&arr
*&arr
arr + 0
*arr
&arr[1]
&st
st.a
*st.a
st.str
&st.str
ps->a
&ps->h
ps->a[0] + ps->m
1 ? c : c
1 ? sh : sh
1 ? b : b
1 ? uc : uc
1 ? ev : ev
1 ? p : p
1 ? arr : arr
1 ? st : st
1 ? u : u
ev
E1
ev + 0
-ev
nv + 0
E1 + 0
ev == E1
i == i + 0
i && u
(char)i
(bool)i
(enum e)i
(unsigned char)c + (unsigned char)c
(int[]){1, 2, 3}
(char[]){'a', 'b'}
(char[]){"abc"}
(int[3]){1}
(struct s){1, 2, {3}, {4}}
(int){1}
(char){1}
"abc"
*"abc"
&"abc"
"abc" + 0
"a" "bc"
""
__func__
'a'
'\\xff'
'a' + 0
u8'a'
u'a' + 0
U'a' + 0
L'a' + 0
true
true + 0
1 ? true : false
nullptr
2147483647
2147483648
0x7fffffff
0x80000000
0xffffffff
0x100000000
4294967295
4294967296
9223372036854775807
0x7fffffffffffffff
0x8000000000000000
0xffffffffffffffff
9223372036854775808
18446744073709551615
1u
1l
1ul
1ll
1ull
-2147483648
-1u
0b1
0177777777777
1.0f
1.0
1.0L
1.0f + 1.0
1.0f + 1
1 + 1.0L
sizeof(int)
_Alignof(int)
sizeof(i)
i ? 1 : 2
i ? 1L : 2L
i ? c : c
1 ? 1u : 1u
(1, 2)
i = 1
i++
(c)
((c))
(long)p - (long)q
c ? &st : &st
c ? ps : ps
c ? &arr : &arr
*(c ? &arr : &arr)
&*p
&p[2]
p[0] + p[1]
*p + *q
&ps->a[1]
(char)1 + (char)1
(short)1 + (short)1
-(short)1
(unsigned short)1 + 0
0 ? 0 : 0
0 ? 0L : 0L
'a' == 'a'
1 < 2
1 + 1
1 + 1L
1L + 1U
1LL + 1UL
1 - 2U
2U - 1
1 << 1L
1L << 1
1U << 31
1 << 1
-1
-1L
!1
~1
~1U
~1L
+1
'a' + 'b'
'a' * 1L
(char)'a'
(signed char)-1
(unsigned char)300
(unsigned char)1
'''.strip().split('\n')
for n, e in enumerate(EXPRS):
    print(f'=== sz{n:03d}')
    print(DECL, end='')
    print('int main(void)\n{')
    print(LOCALS, end='')
    print(f'    RESULT: sizeof({e})')
    print('    return 0;\n}')
