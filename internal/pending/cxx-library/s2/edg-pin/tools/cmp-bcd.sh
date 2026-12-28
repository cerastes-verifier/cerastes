#!/usr/bin/env bash
cd /work/pin || exit 1
norm() { sed 's#/work/pin/old#T#g; s#/work/pin/new#T#g; s#values/old#values/X#g; s#values/new#values/X#g' "$1"; }
echo "== values"
for f in values/old/*.log; do b=${f##*/}; cmp -s <(norm $f) <(norm values/new/$b) || echo "log differs old/new: $b"; done
for l in libcxx s16 s15; do cmp values/old/$l.differ.tsv values/new/$l.differ.tsv && echo "$l.differ.tsv old=new, $(wc -l < values/new/$l.differ.tsv) rows"; done
diff <(cut -f1,5 values/libcxx.differ.s1.tsv) <(cut -f1,5 values/new/libcxx.differ.tsv) && echo "libcxx rows and assertions = session 1's"
for n in libcxx21:clang-libcxx clang-libstdcxx16:clang-s16 clang-libstdcxx15:clang-s15 gxx16:gxx-16 gxx15:gxx-15; do
  echo "${n#*:}: first 598 rows against the planning's: $(diff values/planning-out/values.${n%:*}.out <(head -598 values/values.${n#*:}.out) | grep -c '^>') differ"
done
echo "== fingerprint"
tail -n1 fp-old.rc fp-new.rc; cmp <(norm fp-old.log) <(norm fp-new.log) && echo "fp logs old=new"; wc -l fp-new.log; tail -25 fp-new.log | cut -c1-200
echo "== macros"
tail -n1 sm-old.rc sm-new.rc; cmp <(norm sm-old.log) <(norm sm-new.log) && echo "sm logs old=new"; wc -l sm-new.log; tail -15 sm-new.log | cut -c1-200
