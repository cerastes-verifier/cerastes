import pathlib
A = pathlib.Path(__file__).parent
src = (A / 'p/k1.c').read_text(); head = src[:src.index('int f(struct node *h)')]; h2 = head.replace('CERASTES_PURE int nodes_count', 'CERASTES_PURE long nodes_count').replace('1 + nodes_count(n->next)', '1L + nodes_count(n->next)')
F = '''enum color { ZERO = 0, RED = 1, BLUE = 3, NEG = -4 };
int f(struct node *h)
    CERASTES_REQUIRES(nodes(h))
    CERASTES_ENSURES(r, nodes(h) && r == nodes_count(h))
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n) && (i == 0 || (%s)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
'''
g = 'nodes_count(n)'
OK = dict(div2=f'{g} / 2 >= 0', remblue=f'{g} % BLUE >= 0', shr31=f'{g} >> 31 >= 0', shr0=f'{g} >> 0 >= 0', divneg=f'{g} / -2 <= 0', divm1=f'{g} / -1 <= 0', divsub=f'{g} / (3 - 1) >= 0', shl1=f'1 << ({g} % 3) >= 1', shl0=f'0 << ({g} % 3) == 0', divmin=f'{g} / (-INT_MAX - 1) == 0', shru=f'(unsigned){g} >> 31U >= 0U', shl64=f'(long)({g} % 2) << 40 >= 0L', shr63=f'(long){g} >> 63 >= 0L', charc=f"{g} % 'a' >= 0", divul=f'(unsigned long){g} / 2 < 5000000000UL')
BAD = dict(div0=f'{g} / 0 >= 0', rem0=f'{g} % 0 >= 0', div11=f'{g} / (1 - 1) >= 0', divenum=f'{g} / ZERO >= 0', div0L=f'(long){g} / 0L >= 0', div0c=f'(long){g} / 0 >= 0', shr32=f'{g} >> 32 >= 0', shrneg=f'{g} >> -1 >= 0', shl32=f'({g} % 2) << 32 >= 0', shl33l=f'({g} % 2) << 33L >= 0', shr64=f'(long){g} >> 64 >= 0', shlneg=f'-1 << ({g} % 3) <= 0', shlnegenum=f'NEG << ({g} % 3) <= 0', shrneg0=f'{g} >> (0 - 1) >= 0', divneg0=f'{g} / -0 >= 0', shru32=f'(unsigned){g} >> 32U >= 0U', cast0=f'{g} / (int)0L >= 0', char0=f"{g} / '\\0' >= 0", castwrap=f'{g} / (unsigned char)256 >= 0', wrap0=f'(unsigned){g} / (UINT_MAX + 1u) >= 0u', falsediv=f'{g} / false >= 0', truediv=f'{g} / true >= 0', wrapshift=f'{g} >> (UINT_MAX + 2u) >= 0', negsz=f'{g} / (int)(0u - 1u) <= 0')
MIN = dict(minm1=f'(-INT_MAX - 1) / ({g} - 1) <= INT_MAX', minrem=f'(-INT_MAX - 1) % ({g} - 1) <= INT_MAX', getm1=f'(-{g} - 1) / -1 >= 0', chr=f'(short)({g} + 0) >= 0', shl2=f'{g} << 1 >= 0', shl30=f'2 << ({g} % 31) >= 0')
for n, x in OK.items(): (A / f'ob/ok_{n}.c').write_text(head + F % x)
for n, x in BAD.items(): (A / f'ob/bad_{n}.c').write_text(head + F % x)
for n, x in MIN.items(): (A / f'ob/row_{n}.c').write_text(head + (F % x).replace('i == 0 ||', 'i != 0 ||'))
