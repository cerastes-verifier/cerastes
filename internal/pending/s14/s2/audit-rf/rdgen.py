import pathlib
S = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2'); A = S / 'audit-rf'
src = (A / 'p/k1.c').read_text(); head = src[:src.index('int f(struct node *h)')]
F = '''enum color { RED = 1, BLUE = 3 };
int f(struct node *h, int k)
    CERASTES_REQUIRES(nodes(h) && 1 <= k && k <= 20)
    CERASTES_ENSURES(r, nodes(h))
{
  struct node *n = h;
  int i = 0;
  static const int two = 2;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(true, %s)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
'''
g = 'nodes_count(n)'
P = dict(conv=f'{g} / (long)k >= 0', cond=f'{g} / (i == 0 ? k : 2) >= 0', paren=f'{g} / ((k)) >= 0', mix=f'{g} / (k + 0 * {g}) >= 0', sizeof=f'(unsigned long){g} / sizeof(int) < 5000000000UL',
 fold=f'{g} / (1 + 1) >= 0', shmask=f'{g} >> (k & 3) >= 0', shconv=f'{g} >> (unsigned)k >= 0', condboth=f'(i == 0 ? {g} : k) / (i == 0 ? 2 : {g} + 1) >= -5' .replace('+ 1)', '% 5 + 1)'), left=f'k / ({g} % 5 + 1) >= 0', leftshort=f'(short)k % ({g} % 5 + 1) >= 0',
 statc=f'{g} / two >= 0', enumc=f'{g} / BLUE >= 0', uplus=f'{g} / +2 >= 0', uminus=f'{g} / -2 <= 0', longg=f'(long){g} / 2 >= 0', nest=f'({g} / 2) / k >= 0', nestneg=f'-({g} / k) <= 0', nestnot=f'(!({g} % k) || true)', whole=f'cerastes_whole({g}) / k >= 0',
 boolc=f'{g} / (int)(k > 0) >= 0', kshl=f'k << ({g} % 3) >= 0', oneshl=f'1 << ({g} % 3) >= 1', constfold=f'{g} / (k - k + 2) >= 0', constsel=f'{g} / (true ? 2 : k) >= 0', castc=f'{g} / (short)2 >= 0', chr=f"{g} / 'a' >= 0", guarded0=f'(i == 0 || {g} / 2 >= 0)', guarded1=f'(i == 0 || {g} >> 1 >= 0)',
 guarded2=f'(i == 0 || 1 << ({g} % 3) >= 1)', guardedand=f'((i != 0 && {g} % 2 == 1) || true)', guardedg=f'({g} == 0 || {g} % 2 >= 0)', guardedmid=f'({g} == 0 || (i == 0 || {g} % 2 >= 0))', guardedtail=f'(i == 0 || ({g} == 0 || {g} % 2 >= 0))', guardedenum=f'(i == 0 ? true : {g} / BLUE >= 0)',
 mask=f'(i == 0 || ({g} & 1) >= 0)', mask0=f'(({g} & 0) + k >= 0)', orall=f'(({g} | -1) + k >= -1)', conv1=f'(i == 0 || (short)({g} % 7) >= 0)', enumconv=f'(i == 0 || (long){g} + 1L > 0L)', zero=f'{g} / 0 >= 0', gzero=f'(i == 0 || {g} / 0 >= 0)', big=f'{g} >> 40 >= 0')
for n, x in P.items(): (A / f'rd/c_{n}.c').write_text(head + F % x)
q = (S / 'f2-wt/tests/memory/pred_walk_contents.c').read_text().replace('// expect: verified\n// expect: native-ok\n// mode: c23, c++20\n', '').replace('void nodes_walk(struct node *head)', 'void nodes_walk(struct node *head, int k)').replace('CERASTES_REQUIRES(nodes(head))\n    CERASTES_ENSURES(nodes(head)', 'CERASTES_REQUIRES(nodes(head) && 0 <= k)\n    CERASTES_ENSURES(nodes(head)')
s, L = 'node_values(n)', 'cerastes_seq_len(node_values(n))'
Q = dict(takeconv=f'cerastes_seq_take({s}, (unsigned long)k) == {s} || true', drop=f'cerastes_seq_drop(cerastes_seq_concat(done, {s}), k) == {s} || true', at=f'{L} == 0 || cerastes_seq_at({s}, k * 0) == 0 || true', ghostseq=f'cerastes_seq_take(done, {L}) == done || true',
 condseq=f'cerastes_seq_take(k == 0 ? done : {s}, 0) == cerastes_seq_empty(int)', condcnt=f'cerastes_seq_take({s}, k == 0 ? k : 0) == {s} || true', take0=f'(k == 0 || cerastes_seq_take({s}, 0) == cerastes_seq_empty(int))', takelen=f'(k == 0 || cerastes_seq_take({s}, {L}) == {s})', atlit=f'(k == 0 || ({L} == 0 || (k == 1 || cerastes_seq_at({s}, 0) >= INT_MIN)))',
 inat=f'cerastes_seq_at(cerastes_seq_concat({s}, cerastes_seq_of(int, k)), 0) >= INT_MIN', emptytake=f'cerastes_seq_take(cerastes_seq_empty(int), {L} * 0) == done || true')
T = 'CERASTES_KEEPS(true, cerastes_whole(node_values(n)) == cerastes_seq_concat(done, node_values(n)))'
assert T in q
for n, x in Q.items(): (A / f'rd/s_{n}.c').write_text(q.replace(T, T[:-1] + f' && ({x}))'))
