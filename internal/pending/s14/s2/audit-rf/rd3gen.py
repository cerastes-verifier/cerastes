import sys; sys.argv=['x']
exec(open('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-rf/rdgen.py').read())
D = A / 'rd3'
h2 = head.replace('CERASTES_PURE int nodes_count', 'CERASTES_PURE long nodes_count').replace('1 + nodes_count(n->next)', '1L + nodes_count(n->next)')
F2 = F.replace('  static const int two = 2;\n', '')
for n, x in dict(longdiv=f'{g} / 2 >= 0', longrem=f'{g} % 2 >= 0', longdivL=f'{g} / 2L >= 0', longshr=f'{g} >> 1 >= 0', divlong=f'100 / ({g} % 5L + 1) >= 0').items(): (D / f'l_{n}.c').write_text(h2 + F2 % x)
for n, x in dict(lendiv=f'{L} / 2 >= 0', lenrem=f'{L} % 2 >= 0', lendivul=f'{L} / 2UL >= 0', takevar=f'cerastes_seq_take({s}, 0UL) == cerastes_seq_empty(int)').items(): (D / f's_{n}.c').write_text(q.replace(T, T[:-1] + f' && ({x}))'))
