# boxcheck report 1 (step 1: lane prepared and built)
All [R] unless marked [I].

- Lane: ~/cerastes-ci/base on clang4, detached at cb7bdb8383e16c982f7bbf1713a64234a11bb343 (head of ci), tree clean.
  Submodules at their gitlinks: EDG c8a18a5c47, silicon 6b540aa45e (silver f02e701063), vlibc 3e4d20f8fe. 6.5 GB.
- Build: full scripts/bootstrap.sh (new lane, no tools), CERASTES_BUILD_JOBS=48, exit 0, 21:11:32Z to 21:14:08Z. Last lines of build/ci-boot.log:
      ==> ninja -C build/cmake
      ==> toolchain ready; source build/env.sh to use it
          gcc      /usr/bin/g++-16
          build    clang (/usr/bin/clang++-21)
          silicon  third_party/silicon/target/scala-2.13/silicon.jar
          node     v22.22.1, npm 9.2.0
          antora   3.2.3
  Then scripts/bootstrap.sh --build-only (no change): exit 0 in 4 s (build/ci-boot2.log).
- Container: ci-check, image cerastes-e1d:26.04, --init true, --memory 120g (220 GB was available), env CERASTES_CI_PROFILE=ubuntu-26.04 only,
  running, idle (sleep infinity), oom-killed false. CERASTES_TIME_SCALE not set.
- Server at 21:14:32Z: load 41.19 / 52.31 / 49.42 (172 cores), 221 GB of 251 available, 398 GB disk free before the lane. Zombies 1, ours 0 (the same before).
- s15-check: the container is up, but docker top shows only its sleep infinity: no check process runs in it now. Not touched.
- Update to a new commit plus rebuild (step 2 before the check starts): about 1 to 3 minutes [I]: bundle and checkout under a minute, --build-only seconds if no C++ changed,
  a few minutes at most if the back end did (the whole first bootstrap was 2 min 36 s).
- Left behind for step 2: refs/tmp/ci-box in the repository, build/ci/s1/boxcheck/{prep.sh,ci-box.bundle}. No test run was started. No counsel call.

Commands: build/ci/s1/boxcheck/prep.sh ci (git update-ref refs/tmp/ci-box, git bundle create ^origin/main, scp, clone, fetch, checkout --detach,
submodule update --init --recursive; exit 0); docker run -d --init --memory 120g --name ci-check; docker exec -d ci-check scripts/bootstrap.sh;
docker exec ci-check scripts/bootstrap.sh --build-only; read-only uptime, free, docker ps/top/inspect, ps.
