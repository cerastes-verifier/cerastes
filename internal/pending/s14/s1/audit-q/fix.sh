W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; A=$S/audit-q
. $W/build/env.sh
# does the fixture deep_payload_d1.vpr equal what the snapshot build writes for its source without the three header lines?
mkdir -p $A/fx; git -C $W show 9077700de839151515910c68aa135fdbefb7d73f:scripts/testdata/predicates/deep_payload_d1.c | tail -n +4 > $A/fx/deep_payload_d1.c
git -C $W show 9077700de839151515910c68aa135fdbefb7d73f:scripts/testdata/predicates/deep_payload_d1.vpr > $A/fx/want1.vpr
git -C $W show 9077700de839151515910c68aa135fdbefb7d73f:scripts/testdata/predicates/deep_payload_d2.c | tail -n +4 > $A/fx/deep_payload_d2.c
git -C $W show 9077700de839151515910c68aa135fdbefb7d73f:scripts/testdata/predicates/deep_payload_d2.vpr > $A/fx/want2.vpr
for k in 1 2; do
timeout 60 $S/frozen/base/cerastes verify $A/fx/deep_payload_d$k.c --std=c23 --keep-vpr=$A/fx/got$k.vpr --cerastes_verify_selftest=silicon_timeout 2>&1 | cut -c1-200
diff $A/fx/want$k.vpr $A/fx/got$k.vpr > $A/fx/d$k.diff && echo "fixture $k: same .vpr" || { echo "fixture $k differs:"; head -6 $A/fx/d$k.diff | cut -c1-200; }
git -C $W show 9077700de839151515910c68aa135fdbefb7d73f:scripts/testdata/predicates/deep_payload_d$k.vpr.map | cut -f1,2,3,5- > $A/fx/m1; cut -f1,2,3,5- $A/fx/got$k.vpr.map > $A/fx/m2; cmp $A/fx/m1 $A/fx/m2 && echo "fixture $k: same map but for the file name"
done
