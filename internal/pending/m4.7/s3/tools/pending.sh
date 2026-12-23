#!/usr/bin/env bash
# pending.sh: copy the session's evidence into internal/pending/m4.7/s3. RUN ONCE, before the scratch directories go (it empties its target first).
set -euo pipefail
S=build/m4.7/s3; D=internal/pending/m4.7/s3
rm -rf "$D"; mkdir -p "$D"/{briefings,tools,box,audits,probes,p94d}
cp $S/*report*.md $S/interface-notes.md $S/orchestrator-state.md "$D"/
cp $S/briefings/*.md "$D"/briefings/
cp $S/tools/*.sh $S/tools/*.py "$D"/tools/; cp $S/lint-owner-b/shard.py $S/lint-owner-b/mutall.py "$D"/tools/
cp $S/drafts/box-README.md "$D"/box/README.md
cp $S/b2/step-b2.sh $S/b2/step-b3.sh $S/b2/compare-b2.py $S/b2/timed.py $S/edg-fork/step2/step2.sh $S/edg-fork/step2/listing.py "$D"/box/
cp $S/edg-fork/step2/compare.py "$D"/box/compare-step2.py
for a in f 736 b; do
  (cd $S/audit-$a && find . \( -name '*.c' -o -name '*.cpp' -o -name '*.py' -o -name '*.sh' \) -size -64k -print0 | sort -z | tar --null -T - -czf "$OLDPWD/$D/audits/audit-$a.tar.gz")
done
(cd $S/p94d && find . \( -name '*.c' -o -name '*.cpp' -o -name '*.h' -o -name '*.py' -o -name '*.sh' \) -size -64k -print0 | sort -z | tar --null -T - -czf "$OLDPWD/$D/p94d/p94d.tar.gz")
cp $S/audit-736/p/p15b_other_name.c "$D"/probes/q738_this.c; cp $S/audit-736/p/other_void.c "$D"/probes/q738_other.c
cp $S/audit-f/p5/this_tagless.c "$D"/probes/q736_this.c; cp $S/audit-f/p5/other_tagless.c "$D"/probes/q736_other.c
cp $S/audit-736/p/p03r_array_count_rev.c "$D"/probes/q736_arrays_this.c; cp $S/audit-736/p/other_fam.c "$D"/probes/q736_arrays_other.c
cp $S/audit-b/plain/plain_slot.c "$D"/probes/lint_plain_slot.c
[ -f $S/test-mutator-c/mutate-owed.md ] && cp $S/test-mutator-c/mutate-owed.md "$D"/mutate-owed.md
if [ -d $S/part-c ]; then
  mkdir -p "$D"/part-c
  (cd $S/part-c && find tests spike/c spike/tools -type f -size -200k ! -name 'cerastes*' ! -name '*.pyc' -print0 | sort -z | tar --null -T - -cf - ) | tar -xf - -C "$D"/part-c
  mkdir -p "$D"/part-c/spike/logs; cp $S/part-c/spike/logs/rows.txt "$D"/part-c/spike/logs/
  (cd $S/part-c/spike && find fn -name '*.vpr' -print0 | sort -z | tar --null -T - -czf "$OLDPWD/$D/part-c/spike/fn-vpr.tar.gz")
fi
[ -f $S/box-full-check.log ] && gzip -9c $S/box-full-check.log > "$D"/box-full-check.log.gz
du -sh "$D"; find "$D" -type f | wc -l
