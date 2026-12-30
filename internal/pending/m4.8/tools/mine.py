# The list of this agent's test files (new and flipped), for runs on a frozen build.
from pathlib import Path
W = Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8')
M = W / 'tests/memory'
def globs(*pats):
    return sorted({p for pat in pats for d in (M, M / 'negative') for p in d.glob(pat)})
NOTE = globs('reads_beside_range_loop_write*', 'guarded_second_owns_*', 'pass_through_*tied*', 'return_member_*range*',
             'call_member_address_*', 'fnptr_result_after_fill_*', 'forall_ensures_with_atom*', 'forall_ensures_without_atom_*',
             'forall_ensures_on_range*', 'forall_ensures_off_range_*', 'requires_count_*')
PARTP = globs('ptr_order_member_*', 'ptr_spec_order_members*', 'ch2o_*', 'str_result_reject_double_negated_order.c') \
    + [M / 'negative/ptr_arith_order_two_objects.c', M / 'negative/pred_walk_reject_keeps_ordering.c',
       W / 'doc/modules/ROOT/examples/memory/pointer_order_members.c',
       W / 'doc/modules/ROOT/examples/memory/pointer_order_members_error.c']

if __name__ == '__main__':
    import sys
    print(' '.join(str(p.relative_to(W)) for p in {'note': NOTE, 'partp': PARTP}[sys.argv[1]]))
