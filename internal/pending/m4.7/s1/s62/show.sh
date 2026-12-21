# show.sh <dir> <tag>: each fixture's verdict and failing Viper lines
dir=$1; tag=$2
for f in $dir/*.vpr; do n=$(basename $f .vpr)$tag; echo "== $dir/$(basename $f .vpr): $(grep -oE 'finished verification successfully|found [0-9]+ error' logs/$n.log) $(grep -oE 'rc=[0-9]+ wall=[0-9.]+' logs/$n.log)"; grep -E "^\s+\[" logs/$n.log | sed -E 's/^ +\[[0-9]+\] //' | while IFS= read -r l; do ln=$(echo "$l" | grep -oE '@[0-9]+' | tr -d @); echo "     $ln: $(sed -n ${ln}p $f | sed 's/^ *//' | cut -c1-130)  || $(echo "${l% (*}" | cut -c1-90)"; done; done
