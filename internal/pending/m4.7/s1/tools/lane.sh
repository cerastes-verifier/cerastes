#!/usr/bin/env bash
# Makes the lane ~/cerastes-m4.7/base on the box.  Only reads ~/cerastes-e1e2/base.
set -euo pipefail
src="$HOME/cerastes-e1e2/base"
top="$HOME/cerastes-m4.7"
lane="$top/base"
want=a66e596e225e11ee25b5db9f574c5066505f9b99
[[ ! -e "$lane" ]] || { echo "lane.sh: $lane exists" >&2; exit 1; }
git clone --no-hardlinks --no-checkout "$src" "$lane"
git -C "$lane" fetch "$top/m4.7-s1.bundle" m4.7:refs/heads/m4.7
git -C "$lane" checkout --detach "$want"
git -C "$lane" remote remove origin
# submodules: cloned from the base lane's module stores (copies, no alternates), then pointed back at their real URLs
sub() {
  local repo="$1" path="$2" store="$3"
  git -C "$repo" submodule init -- "$path"
  git -C "$repo" config "submodule.$path.url" "$store"
  git -C "$repo" -c protocol.file.allow=always submodule update --no-recommend-shallow -- "$path"
  git -C "$repo" submodule sync -- "$path"
  # the base's remote-tracking refs: the tree checks ask that each pin be on its remote branch
  git -C "$repo/$path" fetch "$store" '+refs/remotes/origin/*:refs/remotes/origin/*'
}
sub "$lane" third_party/edg "$src/.git/modules/third_party/edg"
sub "$lane" third_party/silicon "$src/.git/modules/third_party/silicon"
sub "$lane" third_party/vlibc "$src/.git/modules/third_party/vlibc"
sub "$lane/third_party/silicon" silver "$src/.git/modules/third_party/silicon/modules/silver"
git -C "$lane" log --oneline -1
git -C "$lane" status --porcelain --ignore-submodules=none | head
git -C "$lane" submodule status --recursive
for p in third_party/edg third_party/silicon third_party/silicon/silver third_party/vlibc; do
  printf '%s origin=%s\n' "$p" "$(git -C "$lane/$p" config --get remote.origin.url)"
done
find "$lane/.git" -name alternates
du -sh "$lane"
