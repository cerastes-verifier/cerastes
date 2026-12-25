W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; A=$S/audit-q; Q=$S/il-analyst-l/q-vpr/tests/memory
nice -n 5 python3 -u $A/lintcmp.py $S/base-wt/scripts/lint_viper.py $Q/negative/own_deep_limit_root_payload_site.c.c23.vpr 330 > $A/lint/m2.txt 2>&1
nice -n 5 python3 -u $A/lintcmp.py $S/base-wt/scripts/lint_viper.py $Q/fnptr_node_payload.c.c23.vpr 200 > $A/lint/m3.txt 2>&1
