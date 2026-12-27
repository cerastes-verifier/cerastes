#!/usr/bin/env bash
# mbase-setup.sh: Merge M's baseline tree: a detached worktree S/m-base-wt of main's 1d95a36f9e with submodules of its
# OWN at the new pins (cloned from the main checkout's, read only, no network), bootstrapped with --build-only (tools,
# doc/node_modules and silicon.jar copied from W: unchanged pins), frozen into S/frozen/mbase (README last).
set -euo pipefail
M=/home/matt/Documents/cerastes/cerastes
W=$M/.claude/worktrees/m4.5e1f
S=$W/build/m4.5e1f/s1
D=$S/m-base-wt
F=$S/frozen/mbase
REV=1d95a36f9e
unset CERASTES_EDG_SRC CERASTES_VLIBC_SRC CERASTES_ROOT
git -C "$M" worktree add --detach "$D" "$REV"
git -C "$D" -c protocol.file.allow=always \
    -c submodule.third_party/edg.url="$M/third_party/edg" \
    -c submodule.third_party/vlibc.url="$M/third_party/vlibc" \
    -c submodule.third_party/silicon.url="$M/third_party/silicon" \
    submodule update --init third_party/edg third_party/vlibc third_party/silicon
git -C "$D/third_party/silicon" -c protocol.file.allow=always \
    -c submodule.silver.url="$M/third_party/silicon/silver" submodule update --init silver
git -C "$D" submodule status --recursive
mkdir -p "$D/build" "$D/third_party/silicon/target/scala-2.13"
cp -a "$W/build/tools" "$D/build/tools"
cp -a "$W/build/toolchain.env" "$W/build/doc-npm.stamp" "$W/build/silicon.stamp" "$D/build/"
cp -a "$W/doc/node_modules" "$D/doc/node_modules"
cp -a "$W/third_party/silicon/target/scala-2.13/silicon.jar" "$D/third_party/silicon/target/scala-2.13/silicon.jar"
CERASTES_BUILD_JOBS=4 flock "$W/build/m4.5e1f/build.lock" nice -n 5 "$D/scripts/bootstrap.sh" --build-only
mkdir -p "$F"
for b in cerastes cerastes-fe cerastes-vir-selftest; do cp -L "$D/build/$b" "$F/$b"; rm -f "$D/build/$b"; ln -s "$F/$b" "$D/build/$b"; done
printf '#!/usr/bin/env bash\nexec "%s/scripts/cerastes-fe.sh" "$@"\n' "$D" > "$F/cerastes-fe.sh"
chmod +x "$F/cerastes-fe.sh"
(cd "$F" && sha256sum cerastes cerastes-fe cerastes-vir-selftest > SHA256SUMS)
sed -i -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$F/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$F/cerastes\"#" "$D/build/env.sh"
echo "$REV built $(date -u +%FT%TZ) from $D (keep it: its include/ is compiled in)" > "$F/README"
