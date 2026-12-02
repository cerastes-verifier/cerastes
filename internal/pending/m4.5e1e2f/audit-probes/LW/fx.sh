#!/usr/bin/env bash
# LW: re-emit a sample of the hand-edited fixtures' sources with this snapshot and compare every method head's (name, witness) with the fixture's
cd build/audit-LW/fx
heads() { awk '/^(method|function) /{n=$2; sub(/\(.*/,"",n); w=""; i=index($0,"cerastes:struct-types"); if(i) w=substr($0,i); print n " | " w}' "$1" | sort; }
while read src mode fx; do
  ../../cerastes verify $src --std=$mode --keep-vpr=$src.vpr --cerastes_verify_selftest=silicon_timeout >/dev/null 2>&1
  heads $src.vpr > $src.heads; heads ../../../scripts/testdata/$fx.vpr > $src.fxheads
  echo "$fx: $(grep -c 'struct-types' $src.heads) witnessed heads emitted, $(grep -c 'struct-types' $src.fxheads) in the fixture; (name, witness) per head equal: $(cmp -s $src.heads $src.fxheads && echo yes || echo NO)"
  grep struct-types $src.heads | head -2 | cut -c1-160
done <<'L'
G2.cpp c++20 lint_step/real_five_global_shapes_g2
p1.c c23 part_e/real_srange_two_receivers
e1_two_sarr_explicit.c c23 lint_step/real_twotypes_e1
v1c_reassign_fill.c c23 part_d/emitted_owner_reassigned
qq03_348.c c23 part_e/real_mmp_cell_atom_result
L
