"""viper_mutate.py with the rows widened: the rows --rows expected takes, plus every row of record 0087 item 5 at a loop (both places,
found by the map's text), so that the rows at the end of a body are mutated in the tests that expect the error at the `while` too."""
import os
import sys
sys.path.insert(0, os.environ['MUT_SCRIPTS'])
import viper_mutate as vm

NEW = 'may have kept part of it'
orig = vm.row_targets


def row_targets(case, classes, rows_mode):
    targets, measures = orig(case, classes, rows_mode)
    loop = [r.vpr_line for r in case.rows if NEW in '\t'.join(str(getattr(r, f)) for f in r.__dataclass_fields__)]
    every = set(vm.check_rows(case.lines, case.rows, None, case.test))
    return sorted(set(targets) | (set(loop) & every)), measures


vm.row_targets = row_targets
vm.rt.install_stop_handlers()
sys.exit(vm.main())
