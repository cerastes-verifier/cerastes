# edg-backend, briefing 4: Part L's proofs, and the owning gate (role name `edg-backend-c`; you replace edg-backend-b)

Read `$S/briefings/common.md`; record 0078 items 1 to 3; `$S/edg-backend-b-report-1.md` and its state file; `$S/part-l-rows.md`; `$S/tools/README` and `unfreeze.py`'s header; briefing `edg-backend-2.md` part 3.
**Your files:** `src/backend/`, `internal/encoding.md`, `$S/tools/`, builds, lanes. **Share:** 2 verifier runs here; regenerations (no Silicon) at most 8 jobs, one at a time; look at `uptime`: S14 works beside us.
1. **The proofs over snapshot l1** (its frozen build `$S/frozen/l1`, checkout `$S/l1-wt`; ready when its README is there): `proof.sh`: self-test, regeneration, rejections with raw texts. Then against `$S/base`:
   (a) every old self-test file byte-identical; (b) every changed Viper file explained by `unfreeze.py` byte for byte, and the map files; **the exact list of changed programs = table T-L** (`$S/table-t-l.md` predicts 16): a changed program without a frozen local, or one that `unfreeze.py` does not explain, is a STOP; (c) the rejection corpus: tag, line and text identical but for Part L's flips (the plan's four, and question 1521's three) and the moved files; every newly refused program is a STOP.
   Write `$S/proof-l1.md`.
2. **The owning gate:** when `$S/il-analyst-c-ready.md` stands, remove the encoder's refusal of a `const` `owning` local whose address is taken (encode.cpp about 42528) and run `edg-backend-b/rej/owning.c` and variants (freed, leaked, returned, freed twice), both modes; compare with the base binary's verdicts.
3. Part C is yours next (`$S/briefings/edg-backend-3.md`): read it when 1 and 2 are done; do not edit for it before I say that Commit 1 has landed.
Report 1: `$S/edg-backend-c-report-1.md` after 1 and 2.
