#!/usr/bin/env bash
# a host whose libstdc++ 16 was removed after bootstrap; 15 stays
exec bwrap --dev-bind / / --tmpfs /usr/include/c++ --ro-bind /usr/include/c++/15 /usr/include/c++/15 --symlink ../../lib/llvm-21/include/c++/v1 /usr/include/c++/v1 --tmpfs /usr/include/x86_64-linux-gnu/c++ --ro-bind /usr/include/x86_64-linux-gnu/c++/15 /usr/include/x86_64-linux-gnu/c++/15 --tmpfs /usr/lib/gcc/x86_64-linux-gnu --ro-bind /usr/lib/gcc/x86_64-linux-gnu/15 /usr/lib/gcc/x86_64-linux-gnu/15 "$@"
