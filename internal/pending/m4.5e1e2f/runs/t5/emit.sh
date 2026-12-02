cd /work/cerastes
git rev-parse --short HEAD; echo status=[$(git status --short | wc -l)]
while read n p m; do
  f=$(ls build/e1e2f-t5/src/$n.*)
  build/cerastes verify $f --std=$m --keep-vpr=build/e1e2f-t5/out/$n.vpr --cerastes_verify_selftest=silicon_timeout > build/e1e2f-t5/out/$n.log 2>&1
  echo "$n rc=$? $(tail -1 build/e1e2f-t5/out/$n.log | cut -c1-100)"
done < build/e1e2f-t5/srcmap.txt
