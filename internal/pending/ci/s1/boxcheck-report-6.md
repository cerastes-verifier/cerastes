# boxcheck report 6: cleanup on clang4. Done; nothing of this session is left there.
All [R] unless marked [I].

## Before (2026-12-26T07:44:06Z)
- Zombies: 0.
- Our processes (user matt, naming the lane, the container or the helper scripts): none; ci-mem.sh, ci-alone.sh, ci-raise.sh, ci-scale.sh, ci-new.sh had all ended; no docker exec left.
- docker ps -a: ci-check 24154e869a20 cerastes-e1d:26.04 Up 11 hours. Inside: docker-init and sleep infinity only. Created 2026-12-25T21:11:31Z; mount /home/matt/cerastes-ci/base -> /work/cerastes.
- ls -la ~/cerastes-ci: one entry, base (no bundle or other file beside it). No file in the lane owned by another user than matt, so no throwaway container was needed.

## Steps
1. Logs: all 40 build/ci-* files and build/check-time-limits.txt (41 files, 5.4 MB, server names kept) copied to build/ci/s1/boxcheck/server/, sha256 of each verified against the server's (boxcheck/server.sha256). No build tree or Viper directory copied.
2. ci-check: id, mount and idle state checked again in the removing script, then docker rm -f ci-check (the id is the one docker run printed for this session).
3. Lane: /home/matt/cerastes-ci, only entry base (HEAD c6b9265ebf, origin https://github.com/cerastes-verifier/cerastes), nothing mounted under it; rm -rf -- /home/matt/cerastes-ci. The lane's refs/tmp/ci-box and refs/tmp/ci-newlimits went with it.
4. Outside the lane: nothing of ours. I created no file in the home directory or /tmp there. (Entries changed there since the lane was made, ~/tmp, ~/edg-cir-config, /tmp/nn.sh, /tmp/m67g-*, are not mine and were not touched.)

## After (2026-12-26T07:47:00Z)
- Zombies: not zero but none ours. 1 to 2 at 07:47:00 (root, dpkg-deb), 9 fifteen or so seconds later (root, git), each git one a child of a `git clone ... /drone/boost-root` inside another docker container (other people's drone CI). Transient.
- Our processes: none. docker ps -a for ci-check: none. /home/matt/cerastes-ci: does not exist.
- Untouched: image cerastes-e1d:26.04 (present), containers cerastes-vlibc-shim and cerastes-vlibc-shim-ref, directories ~/cerastes-e1e2, ~/cerastes-m4.5d1, ~/cerastes-s8, ~/cerastes-vlibc-shim. (s15-check and ~/cerastes-s15 no longer exist; not removed by me.)

## For the workstation side (yours)
- Bundles I created: build/ci/s1/boxcheck/ci-box.bundle and build/ci/s1/boxcheck/newlimits.bundle.
- The ref refs/tmp/ci-box in the repository.
