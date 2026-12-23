from dm import *
def vals(exprs, pre=''):
    return pre + ''.join('#if %s\nint M_%d = 1;\n#else\nint M_%d = 0;\n#endif\n' % (e, i, i) for i, e in enumerate(exprs))
cc = ["'\\xff' < 0", "'\\377' < 0", "'ab' == 0x6162", "'ab' == 'b'", "'abcd' == 0x61626364", "'é' == 0xC3A9", "'é' < 0", "'\\u00e9' == 233", "'\\u00e9' > 0",
      "u8'\\xff' < 0", "u8'a' == 97", "u'\\xffff' < 0", "U'\\xffffffff' < 0", "L'\\xffffffff' < 0", "L'\\xffffffff' > 0", "u'a' - 98 > 0", "U'a' - 98 > 0", "u8'a' - 98 > 0", "'a' - 98 > 0", "L'a' - 98 > 0",
      "'\\0' - 1 < 0", "'\\1234' == 0", "'\\x41\\x42' == 0x4142", "'' == 0", "'\\e' == 27", "'\\%' == 37", "'\\(' == 40", "'\\{' == 123", "'\\q' == 113"]
ints = ["-1 < 0u", "-1 > 0x7fffffffffffffff", "0xffffffffffffffff > 0", "-0x8000000000000000 < 0", "9223372036854775808 > 0", "18446744073709551615 > 0", "18446744073709551616 > 0",
        "(1 << 63) < 0", "(1 << 64) == 0", "(1 << 64) == 1", "(1 >> 64) == 0", "(-1 >> 1) < 0", "(1u << 63) > 0", "(1 << -1) == 0", "-8 / -1 == 8", "(-9223372036854775807 - 1) / -1 < 0",
        "(-9223372036854775807 - 1) % -1 == 0", "9223372036854775807 + 1 < 0", "1 / 0", "0 && 1 / 0", "1 || 1 / 0", "1 ? 2 : 1 / 0", "-7 / 2 == -3", "-7 % 2 == -1",
        "10wb > 0", "10uwb - 11 > 0", "0xFFwb < 0", "1z < 2", "1uz - 2 > 0", "0b101 == 5", "017 == 15", "0o17 == 15", "1ll - 2 < 0", "1LLu - 2 < 0", "4294967295u + 1 == 0",
        "-1 < sizeof 0", "true", "false", "true + true == 2", "not 0", "1 and 1", "0 or 1", "compl 0 < 0", "1 bitand 1", "true == 1u", "false - 1 < 0", "nullptr", "1'000'000 == 1000000", "0x1'F == 31",
        "1 <=> 2", "(1, 0)", "(0, 1)", "1.0 > 0", "sizeof(int) == 4", "'a' == 97.0", "__LINE__ > 0x7fffffff", "UNDEF == 0", "int == 0", "new == 0", "class + 1 == 1", "this", "restrict", "_Bool", "asm == 0", "typeof == 0", "and_eq", "alignof == 0", "_Pragma == 0", "constexpr == 0"]
for i, e in enumerate(cc):
    case('cc%02d' % i, vals([e]))
for i, e in enumerate(ints):
    case('it%02d' % i, vals([e]))
print('--- names')
for i, e in enumerate(cc): pass
