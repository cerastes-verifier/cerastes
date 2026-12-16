#!/bin/bash
for f in str_call_array_body str_call_array_nobody str_call_global_array_body str_call_global_array_nobody c12_body c12_nobody c123_body c123_nobody; do TMO=300 ../sil.sh $f.vpr; done
