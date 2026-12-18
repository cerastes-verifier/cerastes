from lib import *

LONG = ("abcdefghijklmnopqrstuvwxyz" * 10)[:256]
assert len(LONG) == 256

T("lit_bytes_high", "pos", "items 8 and 10",
  "a byte >= 128 of a literal read back through plain char: EDG holds the bytes unsigned, the cell is signed, so \\xff reads -1 and \\x80 reads -128 (S61 (b) s61_b_highbyte); the length counts the bytes",
  "verifies in both modes",
  """
@SL@
int ff(void)
    CERASTES_ENSURES(r, r == -1)
{
  const char *p = "\\xff";
  return p[0];
}

int pair(void)
    CERASTES_ENSURES(r, r == -128 + 127)
{
  return "\\x80\\x7f"[0] + "\\x80\\x7f"[1];
}

size_t length(void)
    CERASTES_ENSURES(r, r == 6)
{
  return my_strlen("\\xc3\\xa9" "ca" "\\x66\\xe9");
}

int accent(void)
    CERASTES_ENSURES(r, r == -87)
{
  return ("\\xc3\\xa9" "ca" "\\x66\\xe9")[1];
}
""")

T("lit_bytes_high_other_reading", "neg", "items 8 and 10",
  "the other reading of a byte >= 128: \\xff read through plain char is claimed to be 255 (the unsigned reading)",
  "postcondition at the marked line",
  """
int ff(void)
    CERASTES_ENSURES(r, r == 255)
{
  const char *p = "\\xff";
  return p[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_bytes_high.c")

T("lit_bytes_embedded_zero", "pos", "items 8 and 10",
  "an embedded zero (\"ab\\0cd\", 5 bytes and a terminator): subscripts see every byte, a string argument measures to the first zero (2), and the part after the zero is a string of its own (from index 3 it measures 2)",
  "verifies in both modes",
  """
@SL@
int bytes(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 0 + 99 + 100 + 0)
{
  return "ab\\0cd"[0] + "ab\\0cd"[1] + "ab\\0cd"[2] + "ab\\0cd"[3] + "ab\\0cd"[4] + "ab\\0cd"[5];
}

size_t first_part(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen("ab\\0cd");
}

size_t second_part(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(&"ab\\0cd"[3]);
}
""")

T("lit_bytes_embedded_zero_wrong", "neg", "items 8 and 10",
  "the length of \"ab\\0cd\" as a string is claimed to be 5 (the number of bytes before the terminator): the string stops at the embedded zero",
  "postcondition at the marked line",
  """
@SL@
size_t whole(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen("ab\\0cd");  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_bytes_embedded_zero.c")

T("lit_bytes_escapes", "pos", "items 8 and 10",
  "the escape forms read back exactly: \\n \\t \\\\ \\\" \\' \\a \\b \\f \\r \\v, a hex escape, an octal escape, \\0 alone (one byte, length 0), the DEL byte",
  "verifies in both modes",
  """
@SL@
int control(void)
    CERASTES_ENSURES(r, r == 10 + 9 + 7 + 8 + 12 + 13 + 11)
{
  const char *p = "\\n\\t\\a\\b\\f\\r\\v";
  return p[0] + p[1] + p[2] + p[3] + p[4] + p[5] + p[6];
}

int punctuation(void)
    CERASTES_ENSURES(r, r == 92 + 34 + 39)
{
  const char *p = "\\\\\\"\\'";
  return p[0] + p[1] + p[2];
}

int numeric(void)
    CERASTES_ENSURES(r, r == 65 + 65 + 127)
{
  const char *p = "\\x41\\101\\177";
  return p[0] + p[1] + p[2];
}

size_t zero_alone(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen("\\0");
}

size_t counted(void)
    CERASTES_ENSURES(r, r == 7)
{
  return my_strlen("\\n\\t\\a\\b\\f\\r\\v");
}
""")

T("lit_bytes_escapes_wrong", "neg", "items 8 and 10",
  "\\n is claimed to read back as 13 (carriage return)",
  "postcondition at the marked line",
  """
int newline(void)
    CERASTES_ENSURES(r, r == 13)
{
  const char *p = "\\n";
  return p[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_bytes_escapes.c")

T("lit_adjacent_concat", "pos", "items 8 and 10",
  "adjacent literals are one literal after translation phase 6: \"ab\" \"cd\" is the bytes of \"abcd\" (EDG's ck_string holds the concatenation)",
  "verifies in both modes",
  """
@SL@
size_t joined(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen("ab" "cd");
}

int third(void)
    CERASTES_ENSURES(r, r == 99)
{
  return ("ab" "cd")[2];
}
""")

T("lit_adjacent_concat_wrong", "neg", "items 8 and 10",
  "the length of \"ab\" \"cd\" is claimed to be 2 (the first piece)",
  "postcondition at the marked line",
  """
@SL@
size_t joined(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen("ab" "cd");  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_adjacent_concat.c")

T("lit_empty", "pos", "items 8 and 10",
  "the empty literal: one byte (the terminator), length 0, read at index 0",
  "verifies in both modes",
  """
@SL@
size_t length(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen("");
}

int terminator(void)
    CERASTES_ENSURES(r, r == 0)
{
  return ""[0];
}
""")

T("lit_empty_past", "neg", "items 8 and 10",
  "the empty literal has one cell: index i <= 1 may name the cell after it (bound row, and the read permission at the same line;) Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN",
  "out-of-bounds and permission at the marked line",
  """
int at(size_t i)
    CERASTES_REQUIRES(i <= 1)
{
  return ""[i];  // <- here
}
""", ["error out-of-bounds @ L{0}", "error permission @ L{0}"], twin="tests/memory/lit_empty.c")

def chain(n):
    lit = LONG[:n]
    last = ord(lit[n - 1])
    second = ord(lit[1])
    body = """
@SL@
int g(void)
    CERASTES_ENSURES(r, r == %d)
{
  size_t n = my_strlen("%s");
  CERASTES_CHECK(n == %d);
  (void)n;
  return "%s"[%d];
}

int f(void)
    CERASTES_ENSURES(r, r == %d)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == %d);
  (void)c;
  return 0;
}
""" % (last, lit, n, lit, n - 1, last, last)
    return body, lit, last


# lit_long_256 and its twin were cut (the orchestrator, after report 1: Silicon did not finish in 900 s on frozen/c1);
# lit_long_64 and its twin moved to tests/long/memory/ (54 to 93 s a run here under -j 5; the long tier, decision 0057).
for n, secs in ((16, "4 s"), (64, "5 s")):
    body, lit, last = chain(n)
    long_tier = n == 64
    T("lit_long_%d" % n, "lpos" if long_tier else "pos", "items 8 and 18 (S61 (b)'s measured limit)",
      "a %d-byte literal through main -> f -> g (S61 (b) s61_b_scale%d: about %s on the workstation, one value row per byte, no limit): g measures it (%d) and reads its last byte (%d), f and main hold the block through the call edges%s" % (
          n, n, secs, n, last,
          ". LONG TIER (the orchestrator's decision after the first C1 run, M4.6 session 5): 54 s (c++20) to 93 s (c23) a run at -j 5 on the workstation, too slow for the default run (decision 0057's long tier); `timeout: 900` is a ceiling, not a measured need" if long_tier else ""),
      "verifies in both modes", body, timeout=900 if long_tier else None)
    # the wrong twin: every claim says last + 1; only g's body disagrees (one error, at g's return)
    body_w = body.replace("r == %d)" % last, "r == %d)" % (last + 1)).replace("c == %d)" % last, "c == %d)" % (last + 1))
    body_w = body_w.replace("  return \"%s\"[%d];" % (lit, n - 1), "  return \"%s\"[%d];  // <- here" % (lit, n - 1))
    T("lit_long_%d_wrong" % n, "lneg" if long_tier else "neg", "items 8 and 18",
      "the last byte of the %d-byte literal is claimed to be %d where it is %d%s" % (
          n, last + 1, last, ". LONG TIER with its positive twin (33 to 38 s a run at -j 5)" if long_tier else ""),
      "postcondition at the marked line", body_w, ["error postcondition @ L{0}"],
      twin=("tests/long/memory/lit_long_%d.c" if long_tier else "tests/memory/lit_long_%d.c") % n,
      timeout=900 if long_tier else None)

zlit = LONG[:40] + "\\0" + LONG[41:64]
T("lit_long_64_zero_wrong", "neg", "items 8 and 10 (S61 (b) s61_b_scale64_zero_fail)",
  "a 64-byte literal with a zero at byte 40: as a string it is 40 long, and 64 is claimed (the string stops at the embedded zero)",
  "postcondition at the marked line",
  """
@SL@
size_t whole(void)
    CERASTES_ENSURES(r, r == 64)
{
  return my_strlen("%s");  // <- here
}
""" % zlit, ["error postcondition @ L{0}"], twin="tests/long/memory/lit_long_64.c")

T("lit_bytes_high_vacuity", "neg", "items 8 and 9 (S61 (b) s61_b_highbyte_vacuity_fail)",
  "vacuity of the high-byte literal's rows: CERASTES_CHECK(false) after the reads fails",
  "check at the marked line",
  """
int accent(void)
{
  int c = ("\\xc3\\xa9" "ca" "\\x66\\xe9")[1];
  CERASTES_CHECK(c == -87);
  CERASTES_CHECK(false);  // <- here
  return c;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_bytes_high.c")

# ---------------------------------------------------------------- non-value sites (item 8)
T("lit_assert_beside", "pos", "items 8 and 10",
  "an assert and a static_assert (with a message) beside a literal value: the assert's expansion (record 0015) and the static_assert message are non-value sites and make no block; the one literal read makes exactly one",
  "verifies in both modes",
  """
@SL@
static_assert(sizeof(char) == 1, "char is one byte");

int next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  static_assert(sizeof(int) >= 2, "int is at least 16 bits");
  int y = x + 1;
  assert(y > 0 && y <= 101);
  return y;
}

size_t hello(void)
    CERASTES_ENSURES(r, r == 5)
{
  assert(1 + 1 == 2);
  return my_strlen("hello");
}
""", includes=["<assert.h>", "<cerastes.h>", "<stddef.h>"])

T("lit_assert_beside_wrong", "neg", "items 8 and 10",
  "the same unit: the literal's length is claimed to be 6 beside the assert",
  "postcondition at the marked line",
  """
@SL@
size_t hello(void)
    CERASTES_ENSURES(r, r == 6)
{
  assert(1 + 1 == 2);
  return my_strlen("hello");  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_assert_beside.c",
  includes=["<assert.h>", "<cerastes.h>", "<stddef.h>"])

T("lit_nonvalue_only", "pos", "item 8",
  "a unit whose only literals are at non-value sites (an assert's expansion, a static_assert message, an attribute's argument): no literal block, no implicit atom, no program_start rows. PROOF OF 'Viper byte for byte': this file verifies on the tree before C1 (session 4's binary) as well; the orchestrator compares scripts/regen_vpr.py's .vpr and .map of this file under the pre-C1 binary and under C1's (scripts/vprdiff.py), and greps the C1 .vpr for LIT_ (none)",
  "verifies in both modes; the Viper has no LIT_ and equals the pre-C1 binary's",
  """
static_assert(sizeof(int) >= 2, "int is at least 16 bits");

[[deprecated("use next instead")]] int old_next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

int next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  static_assert(1 == 1, "block scope message");
  int y = x + 1;
  assert(y > 0 && y <= 101);
  return y;
}

int main(void)
{
  int v = next(3);
  CERASTES_CHECK(v == 4);
  (void)v;
  return 0;
}
""", includes=["<assert.h>", "<cerastes.h>", "<stddef.h>"])

T("lit_nonvalue_only_wrong", "neg", "item 8",
  "the same unit with a wrong postcondition (a check of the program's own claim, so the missing block is not a vacuous pass)",
  "postcondition at the marked line",
  """
static_assert(sizeof(int) >= 2, "int is at least 16 bits");

int next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 2)
{
  static_assert(1 == 1, "block scope message");
  int y = x + 1;
  assert(y > 0 && y <= 101);
  return y;  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_nonvalue_only.c",
  includes=["<assert.h>", "<cerastes.h>", "<stddef.h>"])
