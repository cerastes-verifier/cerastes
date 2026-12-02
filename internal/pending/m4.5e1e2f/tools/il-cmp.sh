#!/usr/bin/env bash
# Run INSIDE the lane (bash -c via box_lane run): il-cmp.sh <new-dir> <base-dir>
new="$1"; base="$2"
nd=0; same=0; strip=0; onlynew=0; missing=0
for f in "$base"/*; do
  b="$(basename "$f")"
  if [[ ! -e "$new/$b" ]]; then echo "MISSING in new: $b"; missing=$((missing+1)); continue; fi
  if cmp -s "$f" "$new/$b"; then same=$((same+1)); continue; fi
  case "$b" in
    *.vpr)
      if sed -E 's# // cerastes:struct-types .*$##' "$new/$b" | cmp -s - "$f"; then strip=$((strip+1)); else echo "DIFFERS after strip: $b"; nd=$((nd+1)); fi ;;
    *) echo "DIFFERS: $b"; nd=$((nd+1)) ;;
  esac
done
for f in "$new"/*; do [[ -e "$base/$(basename "$f")" ]] || onlynew=$((onlynew+1)); done
echo "cmp: identical=$same differ-only-by-witness=$strip other-differences=$nd missing=$missing files-only-in-new=$onlynew"
