# boxcheck run 2 of the combined full check (160g): stopped on the oom_kill rule, waiting for the coordinator's word
All [R] unless marked [I].

- Commit 994d35924b, container ci-check, memory.max 171798691840 (swap.max 0), 48 jobs, same command as run 1. Start 23:50:12Z; load 79 at the start (decaying from run 1's kill), 3 at 23:58.
- Stages: edg tree 23:50:12, vlibc tree 23:50:13, build 23:50:13, lint 23:50:17, edg configuration 23:51:09, harness self-test 23:51:17, tests 23:59:27. Log PASS 3119 FAIL 0 at the stop (output is in test order, so the killed runs had not printed).
- memory.events before the run: max 67827, oom 55, oom_kill 6. At 00:01:58Z: oom_kill 7 (2 min 31 s into the tests stage, load 130, memory.current 155 GiB). At the snapshot 00:02:19Z: max 87777, oom 58, oom_kill 8, current 170845446144. After the kill 00:02:27Z: max 98464, oom 71, oom_kill 11. So 5 kills in run 2.
- Snapshot 00:02:19Z: 47 java (139.3 GiB rss), 739 z3 (22.8 GiB), 47 cerastes; 45 of the 47 java runs were tests/long programs started within the same 70 s; largest: merge_sort_array.c c23 9.3 GiB, negative/merge_sort_array_leak.c c23 8.7, negative/merge_sort_array_flip.c c++20 7.3 (20 s old), owning_field_loop_chain3_drop.c 5.0; the rest 0.1 to 4.3 GiB.
- JVM default in the container: MaxHeapSize 32178700288 (30 GiB) per JVM (src/driver/silicon.cpp passes -Xss128m and no -Xmx, with a clean environment).
- Stopped: all process groups in ci-check but docker-init and sleep infinity killed (00:02:27Z); docker top confirms; no exit file. Logs: build/ci-full.log in the lane (copy build/ci-full-2.log; local copy boxcheck/ci-full-2.log). s15-check not touched.
