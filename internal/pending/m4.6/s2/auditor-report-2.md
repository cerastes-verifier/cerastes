PASS

# Soundness re-read A2 — Audit A's blocking fix (B1) in M4.6 Part A (record 0075 item 2), scoped to the fix's diff

(Saved by the orchestrator from the auditor's hand-back.) Snapshot refs/tmp/m4.6-s2-a2 (198e29a0) vs refs/tmp/m4.6-s2-a1
(61fc7e06); probes on the frozen a2 binary (sha256 7600658d…); ~26 of 30 min; at most 1 verifier run at a time.

## Verdict
The B1 fix is sound. The emitted bytes always come from EDG's `ck_string` constant; `initializer_is_written_literals`
only decides acceptance. A macro's `initializer_range` text always begins with `=`/`{`/`(` then an identifier, never a
quote, and the parser requires an opener immediately followed by `"`. No exploit found along any route of the briefing.

## Reproduced
- B1 cases refused at the variable's line (unsupported_declaration): `__DATE__` local and global, `static char
  v[]=__VERSION__`, `__TIME__`; user macro `#define S "abc"`; `"ab" S`, `S "ab"`, across lines.
- `#line` / linemarkers in a verified file are banned at a separate gate (`line_directive_in_verify`): the decoy-file
  attack cannot reach the encoder.
- `#include` spanning the initializer refused (path mismatch, fail closed); a literal wholly in an included header is
  accepted (the encoder reads the header's real text via `f->full_name`).
- Parenthesized forms refused: C `=("abc")`, `{("abc")}`; C++ `a[4](("ab"))`. Raw `R"(abc)"` and `"a" u8"b"` refused.
- 150 column/byte layouts (decoy literals, 0–29 stray 0x80 bytes in comments around a macro init, a user-macro
  variant): no macro init accepted; EDG and `column_offset` disagree only on stray lone continuation bytes, and every
  mismatch fails closed.
- Accepted as the record says: `char a[4]="abc"`, adjacent literals (same and across lines), `{"abc"}`, typedef'd
  element, `signed`/`unsigned char`, C++ `a[4]("ab")`, `a[8]{"xy"}`, static `= "abc"`; escapes `"x\"y\\z"`, `"\101\x42"`.
- Bytes through the gate: `char a[4]="abc"` verifies `a[0]=='a' && a[3]==0`, fails `a[0]=='b'`.
- Isolation: `git diff a1 a2 -- src/vir src/driver src/viper` empty; `string_array_elems` has two callers
  (encode.cpp:3934, :17088), both updated. The full regeneration was not rerun (time box; report 4's numbers stand).
- Invariant 2: `char_reject_macro_{date,time,timestamp,file,version,user,stamp_global}.c`, `char_reject_paren_init.c`.

## Notes (not blocking; fail-closed over-rejections)
1. encode.cpp ~3700 (`blank`): skips only space, tab, newline; a form feed or vertical tab between tokens
   (`char a[] =\f"abc"`, `"a"\v"b"`) is refused (reproduced): the same category as a comment inside.
2. encode.cpp:3796: the refusal text names only a macro or parentheses; for those over-rejections it misadvises
   (cosmetic).

## Not determined
- Full behavioural isolation over all 10738 programs not rerun here (structural argument + report 4's regeneration).
- Environment-dependent bytes of a genuinely written literal (source encoding, execution charset): Audit A item 2's.
