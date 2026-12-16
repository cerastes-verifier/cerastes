#!/bin/bash
for f in trc_body trc_nobody trc_orig; do TMO=400 ../sil.sh $f.vpr; done
cp ../v_c12.vpr c12_orig.vpr; TMO=500 ../sil.sh c12_orig.vpr
