import pathlib
A = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-rf')
src = (A / 'p/k1.c').read_text(); head = src[:src.index('int f(struct node *h)')]
F = '''int f(struct node *h, int k)
    CERASTES_REQUIRES(nodes(h) && 0 <= k)
    CERASTES_ENSURES(r, nodes(h)%s)
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(%s, %s)
  while (n != NULL) {%s
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
'''
g = 'nodes_count(n)'; O = g + ' + 1 > 0'; B = g + ' <= INT_MAX - i'; T = 'cerastes_whole(nodes_count(n)) == i + nodes_count(n)'
P = {  # name: (right clause, wrong clause)
 'c':   (f'(i == 0 ? true : {O})', f'(i == 0 ? {O} : true)'),
 'o':   (f'(i == 0 || {O})', f'(i != 0 || {O})'),
 'a':   (f'((i != 0 && {O}) || true)', f'((i == 0 && {O}) || true)'),
 'n':   (f'(!(i != 0 && !({O})))', f'(!(i == 0 && !({O})))'),
 'oo':  (f'(i == 0 || (k == 3 || {O}))', f'(i != 0 || (k == 3 || {O}))'),
 'aa':  (f'((i != 0 && (k == 3 && {O})) || true)', f'((i == 0 && (k == 3 && {O})) || true)'),
 'oa':  (f'(i == 0 || ((k == 3 && {O}) || true))', f'(k == 3 || ((i == 0 && {O}) || true))'),
 'ogo': (f'(i == 0 || ({g} >= 0 && (k == 3 || {O})))', f'(i != 0 || ({g} >= 0 && (k == 3 || {O})))'),
}
for n, (r, w) in P.items():
    for s, x in (('ok', r), ('bad', w)):
        (A / f's/t_{n}_{s}.c').write_text(head + F % (' && r == nodes_count(h)', B, f'{T} && {x}', ''))
        if n in ('c', 'oo', 'aa', 'ogo'):
            (A / f's/w_{n}_{s}.c').write_text(head + F % ('', f'{x} && {B}', T, '\n    if (i == k)\n      break;'))
