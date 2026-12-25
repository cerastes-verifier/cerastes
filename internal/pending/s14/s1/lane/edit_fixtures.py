import pathlib
d = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/tests/viper-smoke/memory')
note = ' It is the text of an earlier build of the encoder (frozen c1), before the ghost `w_r` (question 1417): what the encoder writes today has more.'
names = ['s14_walk', 's14_walk_end_row_fail', 's14_walk_giveback_held_fail', 's14_walk_giveback_liveness_fail',
         's14_walk_loop_back_edge_fail', 's14_walk_outer_own_shape_fail', 's14_walk_own_back_edge_fail',
         's14_walk_step_liveness_fail', 's14_walk_wrapper_row_fail', 's14_link_row_fail', 's14_link_hole']
link = ' The link row below is a hand form, `(w_p != null) ==> (..)`, of the encoder\'s `(w_p != null) && (..)`.'
for n in names:
    p = d / (n + '.vpr')
    L = p.read_text().split('\n')
    # the last line of the leading description: the one before the memory model line
    i = next(k for k, s in enumerate(L) if s.startswith('// the memory model'))
    assert L[i - 1].startswith('// ') and not L[i - 1].startswith(('// expect:', '// mode:', '// twin:')), (n, L[i - 1])
    assert 'frozen c1), before the ghost' not in L[i - 1]
    before = len(L)
    L[i - 1] += note + (link if n == 's14_link_row_fail' else '')
    assert len(L) == before
    p.write_text('\n'.join(L))
