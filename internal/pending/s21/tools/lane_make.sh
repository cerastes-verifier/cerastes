#!/usr/bin/env bash
# lane_make.sh: the row's lane on clang4: ~/cerastes-lanes/s21 and the container cerastes-s21 (--init, 40g), with what every
# frozen build shares: this workstation's system headers (mounted over the image's), Silicon, Z3, the EDG base, stock cpfe and
# the generated diagnostics, vlibc.  Running it again brings the files up to date and keeps a container that is there.
. "$(dirname "$0")/lane_common.sh"
set -euo pipefail
lssh "mkdir -p $LANE/{w,runs,tmp,t,bin,slots,hdr}"
lsync --delete /usr/include/ "$BOX:$LANE/hdr/usr-include/"
lsync --delete /usr/lib/llvm-21/include/ "$BOX:$LANE/hdr/llvm-include/"
lsync --delete /usr/lib/llvm-21/lib/clang/21/include/ "$BOX:$LANE/hdr/clang-include/"
mirror "$W/third_party/silicon/target/scala-2.13/silicon.jar"
mirror "$W/build/tools/z3-4.16.0-x64-glibc-2.39"
mirror "$W/third_party/edg/bases/docker/dev-env"
mirror "$W/third_party/vlibc" --delete --exclude=.git
mirror "$W/build/edg/bin/cpfe"
mirror "$W/build/edg/src/includes" --delete
if [[ -z "$(lssh "docker ps -aq --filter name='^$CTR\$'")" ]]; then
    lssh "docker run -d --init --memory 40g --memory-swap 40g --user \$(id -u):\$(id -g) --name $CTR \
        -v \$HOME/$LANE:/lane -v \$HOME/$LANE/w:$W \
        -v \$HOME/$LANE/hdr/usr-include:/usr/include:ro -v \$HOME/$LANE/hdr/llvm-include:/usr/lib/llvm-21/include:ro \
        -v \$HOME/$LANE/hdr/clang-include:/usr/lib/llvm-21/lib/clang/21/include:ro \
        $IMAGE sleep infinity > /dev/null"
fi
lssh "docker inspect -f 'init={{.HostConfig.Init}} running={{.State.Running}} memory={{.HostConfig.Memory}}' $CTR"
