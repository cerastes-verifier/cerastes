from dm import *
def iff(e, pre=''): return pre + '#if %s\nint M_0 = 1;\n#else\nint M_0 = 0;\n#endif\n' % e
M=[('ls1','int R_1 = 0;\n\\\n\\\nint M_0 = __LINE__;\n'),('ls2','#define F(a) \\\n a\nint M_0 = __LINE__;\n'),('ls3','int M_0 = 1 ? \\\n\\\n__LINE__ : 0;\n'),
 ('ls4','\\\n#define A\nint M_0 = __LINE__;\n'),('ls5','\n\\\n\nint M_0 = __LINE__;\n'),
 ('cu1',iff("C - 98 > 0","#define C u'a'\n")),('cu2',iff("u'a' - 98 > 0")),('big1',iff('18446744073709551616')),('big2',iff('99999999999999999999 > 1')),
]
for n,t in M: case(n,t,verbose=False)
