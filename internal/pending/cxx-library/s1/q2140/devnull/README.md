Question 2143: a header that is a link to `/dev/null`. The links are not kept (scripts/check_paths.py refuses symbolic links); make them:

    mkdir -p dn/inc && ln -s /dev/null dn/inc/limits.h      # dn/p.c:  cerastes verify -I dn/inc dn/p.c
    ln -s /dev/null dn3/limits.h                            # dn3/p.c: cerastes verify dn3/p.c

Each program verifies; the binaries of gcc 16 and clang 21 read behind an array (AddressSanitizer).
