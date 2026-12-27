#!/usr/bin/env python3
"""verdict.py MAP OUT...   the reports the driver would print for each Silicon output, as (category, C line) x count (viper_mutate's map_errors)."""
import sys
sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/scripts')
import run_tests as rt
import viper_mutate as vm
rows = vm.parse_map(open(sys.argv[1]).read())
for out in sys.argv[2:]:
    text = open(out).read()
    r = rt.parse_silicon_output(text, 0 if 'finished verification successfully' in text else 1)
    errors, problems = r.errors, r.problem
    mapped, pr = vm.map_errors(errors, rows)
    print(out.split('/')[-1], '|', sorted((f"{c} @ L{l}", n) for (c, _, l), n in mapped.items()) or 'verified', problems or '', pr or '')
