#!/usr/bin/env bash
# inside s19-lane: clone cerastes at s19 with submodules from GitHub, then bootstrap
set -e
cd /work/cerastes
if [ ! -d .git ]; then
  git init -q .
  git remote add origin https://github.com/cerastes-verifier/cerastes.git
  git fetch -q origin main
fi
git fetch -q /work/cerastes.bundle s19:refs/tmp/s19
git checkout -q -f --detach refs/tmp/s19
git submodule update -q --init --recursive
git log --oneline -1
git submodule status --recursive
CERASTES_BUILD_JOBS=4 CERASTES_JOBS=4 scripts/bootstrap.sh
echo "BOOTSTRAP rc=$?"
