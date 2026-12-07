#!/usr/bin/env python3
# Question 563's fixtures (A3): a node whose owning member holds NULL handed over at a return.  Built from out/s58_a_stack.vpr (create_stack's text with the node steps of stack_push).
import re, sys
src = open('out/s58_a_stack.vpr').read().split('\n')
head = src[:36]
assert src[35] == '}' , src[35]
cs = src[37:104]
tail = src[688:722]
HEADN = 'loc(member(res, 0), 0).v_ptr_struct_0_node'
NL = 'loc(member(%s, 0), 0).v_ptr_struct_0_node' % HEADN
def build(variant):
    """variant: guard text of the null fold ('' none), 'two': the twin (n->next = m, a second block that is not a list)."""
    out = []
    for l in cs:
        out.append(l)
    txt = '\n'.join(out)
    txt = txt.replace('f_create_stack__1', 'f_stack_one__1')
    txt = txt.replace('// C/C++ function `create_stack`', '// C/C++ function `stack_one` (S58 question 563: a node whose owning member holds NULL, handed over at the return)')
    txt = txt.replace('true && (loc(member(res, 0), 0).v_ptr_struct_0_node == null)\n', 'true && (loc(member(res, 0), 0).v_ptr_struct_0_node != null)\n')
    txt = txt.replace('  var exm_L0__0: Ref\n', '  var v_n__2: Ref\n  var v_m__3: Ref\n  var t__2: Ref\n  var t__3: Ref\n  var t__4: Ref\n  var t__5: Ref\n  var t__6: Ref\n  var exm_L0__0: Ref\n')
    # the head store of create_stack (s->head = NULL) becomes: allocate n, n->next = NULL (or m), n->value = 1, s->head = n
    old_store = ('  t__1 := loc(member(v_s__0, 0), 0)\n'
                 '  assert !((perm(t__1.v_ptr_struct_0_node) != write) || (perm(t__1.d_ptr_struct_0_node) != write))\n'
                 '  t__1.v_ptr_struct_0_node := null\n'
                 '  t__1.d_ptr_struct_0_node := true\n')
    assert old_store in txt
    def alloc(var, t):
        return (f'  {t} := f_malloc__8()\n'
                f'  assert ({t} != null) ==> (perm(lvloc(block_of({t})).lv) > none)\n'
                f'  {var} := {t}\n'
                f'  assert ({var} != null) ==> (perm(lvloc(block_of({var})).lv) > none)\n'
                f'  if ((({var} == null) ? 1 : 0) != 0) {{\n    f_abort__9()\n  }}\n'
                f'  assert {var} != null\n')
    def store_next(nvar, t, value):
        return (f'  t__1 := loc(member({nvar}, 0), 0)\n'
                f'  assert !((perm(t__1.v_ptr_struct_0_node) != write) || (perm(t__1.d_ptr_struct_0_node) != write))\n'
                f'  // permission: owning field receives a pointer that is neither the start of a block the function holds nor a list it holds\n'
                f'  if (!(({value} != null) ==> (((offset_of({value}) == 0) && (perm(loc(block_of({value}), (-1)).tok) == write)) || (perm(PL_node__0({value})) >= write)))) {{\n    assert false\n  }}\n'
                f'  t__1.v_ptr_struct_0_node := {value}\n'
                f'  t__1.d_ptr_struct_0_node := true\n')
    new = alloc('v_n__2', 't__2')
    if variant == 'two':
        new += alloc('v_m__3', 't__3')
        new += store_next('v_n__2', 't__1', 'v_m__3')
    else:
        new += store_next('v_n__2', 't__1', 'null')
    new += ('  assert v_n__2 != null\n'
            '  t__4 := loc(member(v_n__2, 1), 0)\n'
            '  assert !((perm(t__4.v_int) != write) || (perm(t__4.d_int) != write))\n'
            '  t__4.v_int := 1\n  t__4.d_int := true\n'
            '  assert v_s__0 != null\n'
            '  t__5 := loc(member(v_s__0, 0), 0)\n'
            '  assert !((perm(t__5.v_ptr_struct_0_node) != write) || (perm(t__5.d_ptr_struct_0_node) != write))\n'
            '  // permission: owning field receives a pointer that is neither the start of a block the function holds nor a list it holds\n'
            '  if (!((v_n__2 != null) ==> (((offset_of(v_n__2) == 0) && (perm(loc(block_of(v_n__2), (-1)).tok) == write)) || (perm(PL_node__0(v_n__2)) >= write)))) {\n    assert false\n  }\n'
            '  t__5.v_ptr_struct_0_node := v_n__2\n  t__5.d_ptr_struct_0_node := true\n')
    txt = txt.replace(old_store, new)
    # the fold on demand's null fold: before the nested row
    nested = '    assert (%s != null) ==> (perm(PL_node__0(%s)) >= write)\n' % (HEADN, NL)
    assert nested in txt, nested
    if variant not in ('', 'two'):
        txt = txt.replace(nested, '    if (%s) {\n      fold acc(PL_node__0(null), write)\n    }\n' % variant + nested)
    return '\n'.join(head) + '\n\n' + txt + '\n' + '\n'.join(tail) + '\n'
G_NN = f'({HEADN} != null) && (perm({NL}) > none) && ({NL} == null)'
variants = {
  'null_leaf': G_NN + ' && (perm(PL_node__0(null)) < write)',
  'null_leaf_nowrite': G_NN,
  'null_leaf_noguard_fail': '',
  'null_leaf_two_fail': 'two',
}
for name, g in variants.items():
    t = build(g)
    verdict = 'verified' if not name.endswith('_fail') else 'error'
    t = t.replace('// expect: verified', '// expect: ' + verdict, 1)
    t = t.replace('// S58 (a) the consumer whole', '// S58 question 563 fixture `%s`: stack_one hands over a node whose owning member holds NULL; guard of the fold of the null instance: %s\n// (derived from s58_a_stack.vpr by gen_null_leaf.py)\n// S58 (a) the consumer whole' % (name, g if g not in ('', 'two') else {'': 'none', 'two': "none needed; the twin stores a second block, not a list"}[g]), 1)
    open('out/s58_a_%s.vpr' % name, 'w').write(t)
