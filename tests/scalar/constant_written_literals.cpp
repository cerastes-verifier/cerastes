// expect: verified
// expect: native-ok
// verify-options: "-DD_DEC=10" "-DD_SEP=1'0" "-DD_SEP_LONG=1'000'000" "-DD_HEX=0x1F" "-DD_OCT=017" "-DD_BIN=0b101" "-DD_UNSIGNED=7U" "-DD_LONG=6L" "-DD_LLONG=4LL" "-DD_ULONG=3UL" "-DD_ULLONG=2ULL" "-DD_HEX_U=0xFFu" "-DD_CHR='5'" "-DD_WCHR=L'9'" "-DD_NEWLINE='\\n'" "-DD_HEXESC='\\x41'" "-DD_OCTESC='\\102'" "-DD_BACKSLASH='\\\\'" "-DD_QUOTE='\\''" "-DD_YES=true" "-DD_NO=false" "-DD_NUL='\\0'" "-DD_INT_MAX=INT_MAX" "-DD_CHAR_BIT=CHAR_BIT" "-DD_SCHAR_MIN=SCHAR_MIN" "-DD_INT8_MAX=INT8_MAX" "-DD_UINT8_MAX=UINT8_MAX" "-DD_INT16_MIN=INT16_MIN" "-DD_UINT16_MAX=UINT16_MAX" "-DD_SIZEOF_SIZE_T=sizeof(std::size_t)" "-DD_SIZEOF_INT32=sizeof(std::int32_t)" "-DD_NULLPTR=nullptr"
// Pins: record 0020, question 1614: a written literal in any spelling is as written, straight, through a macro of the file, through a macro in a macro, through `-D` and from the library's headers, as a `case` label, an array element, a bound and an initializer
#include <cerastes.h>
#include <climits>
#include <cstddef>
#include <cstdint>

#define M_DEC 10
#define I_DEC 10
#define N_DEC I_DEC
#ifndef D_DEC
#define D_DEC 10
#endif
#define M_SEP 1'0
#define I_SEP 1'0
#define N_SEP I_SEP
#ifndef D_SEP
#define D_SEP 1'0
#endif
#define M_SEP_LONG 1'000'000
#define I_SEP_LONG 1'000'000
#define N_SEP_LONG I_SEP_LONG
#ifndef D_SEP_LONG
#define D_SEP_LONG 1'000'000
#endif
#define M_HEX 0x1F
#define I_HEX 0x1F
#define N_HEX I_HEX
#ifndef D_HEX
#define D_HEX 0x1F
#endif
#define M_OCT 017
#define I_OCT 017
#define N_OCT I_OCT
#ifndef D_OCT
#define D_OCT 017
#endif
#define M_BIN 0b101
#define I_BIN 0b101
#define N_BIN I_BIN
#ifndef D_BIN
#define D_BIN 0b101
#endif
#define M_UNSIGNED 7U
#define I_UNSIGNED 7U
#define N_UNSIGNED I_UNSIGNED
#ifndef D_UNSIGNED
#define D_UNSIGNED 7U
#endif
#define M_LONG 6L
#define I_LONG 6L
#define N_LONG I_LONG
#ifndef D_LONG
#define D_LONG 6L
#endif
#define M_LLONG 4LL
#define I_LLONG 4LL
#define N_LLONG I_LLONG
#ifndef D_LLONG
#define D_LLONG 4LL
#endif
#define M_ULONG 3UL
#define I_ULONG 3UL
#define N_ULONG I_ULONG
#ifndef D_ULONG
#define D_ULONG 3UL
#endif
#define M_ULLONG 2ULL
#define I_ULLONG 2ULL
#define N_ULLONG I_ULLONG
#ifndef D_ULLONG
#define D_ULLONG 2ULL
#endif
#define M_HEX_U 0xFFu
#define I_HEX_U 0xFFu
#define N_HEX_U I_HEX_U
#ifndef D_HEX_U
#define D_HEX_U 0xFFu
#endif
#define M_CHR '5'
#define I_CHR '5'
#define N_CHR I_CHR
#ifndef D_CHR
#define D_CHR '5'
#endif
#define M_WCHR L'9'
#define I_WCHR L'9'
#define N_WCHR I_WCHR
#ifndef D_WCHR
#define D_WCHR L'9'
#endif
#define M_NEWLINE '\n'
#define I_NEWLINE '\n'
#define N_NEWLINE I_NEWLINE
#ifndef D_NEWLINE
#define D_NEWLINE '\n'
#endif
#define M_HEXESC '\x41'
#define I_HEXESC '\x41'
#define N_HEXESC I_HEXESC
#ifndef D_HEXESC
#define D_HEXESC '\x41'
#endif
#define M_OCTESC '\102'
#define I_OCTESC '\102'
#define N_OCTESC I_OCTESC
#ifndef D_OCTESC
#define D_OCTESC '\102'
#endif
#define M_BACKSLASH '\\'
#define I_BACKSLASH '\\'
#define N_BACKSLASH I_BACKSLASH
#ifndef D_BACKSLASH
#define D_BACKSLASH '\\'
#endif
#define M_QUOTE '\''
#define I_QUOTE '\''
#define N_QUOTE I_QUOTE
#ifndef D_QUOTE
#define D_QUOTE '\''
#endif
#define M_YES true
#define I_YES true
#define N_YES I_YES
#ifndef D_YES
#define D_YES true
#endif
#define M_NO false
#define I_NO false
#define N_NO I_NO
#ifndef D_NO
#define D_NO false
#endif
#define M_NUL '\0'
#define I_NUL '\0'
#define N_NUL I_NUL
#ifndef D_NUL
#define D_NUL '\0'
#endif
#define M_INT_MAX INT_MAX
#define I_INT_MAX INT_MAX
#define N_INT_MAX I_INT_MAX
#ifndef D_INT_MAX
#define D_INT_MAX INT_MAX
#endif
#define M_CHAR_BIT CHAR_BIT
#define I_CHAR_BIT CHAR_BIT
#define N_CHAR_BIT I_CHAR_BIT
#ifndef D_CHAR_BIT
#define D_CHAR_BIT CHAR_BIT
#endif
#define M_SCHAR_MIN SCHAR_MIN
#define I_SCHAR_MIN SCHAR_MIN
#define N_SCHAR_MIN I_SCHAR_MIN
#ifndef D_SCHAR_MIN
#define D_SCHAR_MIN SCHAR_MIN
#endif
#define M_INT8_MAX INT8_MAX
#define I_INT8_MAX INT8_MAX
#define N_INT8_MAX I_INT8_MAX
#ifndef D_INT8_MAX
#define D_INT8_MAX INT8_MAX
#endif
#define M_UINT8_MAX UINT8_MAX
#define I_UINT8_MAX UINT8_MAX
#define N_UINT8_MAX I_UINT8_MAX
#ifndef D_UINT8_MAX
#define D_UINT8_MAX UINT8_MAX
#endif
#define M_INT16_MIN INT16_MIN
#define I_INT16_MIN INT16_MIN
#define N_INT16_MIN I_INT16_MIN
#ifndef D_INT16_MIN
#define D_INT16_MIN INT16_MIN
#endif
#define M_UINT16_MAX UINT16_MAX
#define I_UINT16_MAX UINT16_MAX
#define N_UINT16_MAX I_UINT16_MAX
#ifndef D_UINT16_MAX
#define D_UINT16_MAX UINT16_MAX
#endif
#define M_SIZEOF_SIZE_T sizeof(std::size_t)
#define I_SIZEOF_SIZE_T sizeof(std::size_t)
#define N_SIZEOF_SIZE_T I_SIZEOF_SIZE_T
#ifndef D_SIZEOF_SIZE_T
#define D_SIZEOF_SIZE_T sizeof(std::size_t)
#endif
#define M_SIZEOF_INT32 sizeof(std::int32_t)
#define I_SIZEOF_INT32 sizeof(std::int32_t)
#define N_SIZEOF_INT32 I_SIZEOF_INT32
#ifndef D_SIZEOF_INT32
#define D_SIZEOF_INT32 sizeof(std::int32_t)
#endif

int label_dec_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 10;
  switch (k)
  {
    case 10:
      return 1;
    default:
      return 0;
  }
}

int label_sep_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'0;
  switch (k)
  {
    case 1'0:
      return 1;
    default:
      return 0;
  }
}

int label_sep_long_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'000'000;
  switch (k)
  {
    case 1'000'000:
      return 1;
    default:
      return 0;
  }
}

int label_hex_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0x1F;
  switch (k)
  {
    case 0x1F:
      return 1;
    default:
      return 0;
  }
}

int label_oct_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 017;
  switch (k)
  {
    case 017:
      return 1;
    default:
      return 0;
  }
}

int label_bin_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0b101;
  switch (k)
  {
    case 0b101:
      return 1;
    default:
      return 0;
  }
}

int label_unsigned_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 7U;
  switch (k)
  {
    case 7U:
      return 1;
    default:
      return 0;
  }
}

int label_long_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 6L;
  switch (k)
  {
    case 6L:
      return 1;
    default:
      return 0;
  }
}

int label_llong_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 4LL;
  switch (k)
  {
    case 4LL:
      return 1;
    default:
      return 0;
  }
}

int label_ulong_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 3UL;
  switch (k)
  {
    case 3UL:
      return 1;
    default:
      return 0;
  }
}

int label_ullong_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 2ULL;
  switch (k)
  {
    case 2ULL:
      return 1;
    default:
      return 0;
  }
}

int label_hex_u_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0xFFu;
  switch (k)
  {
    case 0xFFu:
      return 1;
    default:
      return 0;
  }
}

int label_chr_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '5';
  switch (k)
  {
    case '5':
      return 1;
    default:
      return 0;
  }
}

int label_u8chr_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = u8'6';
  switch (k)
  {
    case u8'6':
      return 1;
    default:
      return 0;
  }
}

int label_uchr_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = u'7';
  switch (k)
  {
    case u'7':
      return 1;
    default:
      return 0;
  }
}

int label_u32chr_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = U'8';
  switch (k)
  {
    case U'8':
      return 1;
    default:
      return 0;
  }
}

int label_wchr_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = L'9';
  switch (k)
  {
    case L'9':
      return 1;
    default:
      return 0;
  }
}

int label_newline_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\n';
  switch (k)
  {
    case '\n':
      return 1;
    default:
      return 0;
  }
}

int label_hexesc_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\x41';
  switch (k)
  {
    case '\x41':
      return 1;
    default:
      return 0;
  }
}

int label_octesc_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\102';
  switch (k)
  {
    case '\102':
      return 1;
    default:
      return 0;
  }
}

int label_backslash_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\\';
  switch (k)
  {
    case '\\':
      return 1;
    default:
      return 0;
  }
}

int label_quote_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\'';
  switch (k)
  {
    case '\'':
      return 1;
    default:
      return 0;
  }
}

int label_yes_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = true;
  switch (k)
  {
    case true:
      return 1;
    default:
      return 0;
  }
}

int label_no_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = false;
  switch (k)
  {
    case false:
      return 1;
    default:
      return 0;
  }
}

int label_nul_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\0';
  switch (k)
  {
    case '\0':
      return 1;
    default:
      return 0;
  }
}

int label_int_max_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT_MAX;
  switch (k)
  {
    case INT_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_char_bit_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = CHAR_BIT;
  switch (k)
  {
    case CHAR_BIT:
      return 1;
    default:
      return 0;
  }
}

int label_schar_min_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = SCHAR_MIN;
  switch (k)
  {
    case SCHAR_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_int8_max_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT8_MAX;
  switch (k)
  {
    case INT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_uint8_max_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT8_MAX;
  switch (k)
  {
    case UINT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_int16_min_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT16_MIN;
  switch (k)
  {
    case INT16_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_uint16_max_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT16_MAX;
  switch (k)
  {
    case UINT16_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_size_t_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::size_t);
  switch (k)
  {
    case sizeof(std::size_t):
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_int32_straight()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::int32_t);
  switch (k)
  {
    case sizeof(std::int32_t):
      return 1;
    default:
      return 0;
  }
}

[[maybe_unused]] constexpr long long global_straight_0[6] = {10, 1'0, 1'000'000, 0x1F, 017, 0b101};

int elements_straight_0()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {10, 1'0, 1'000'000, 0x1F, 017, 0b101};
  CERASTES_CHECK(global_straight_0[0] == 10 && local[0] == 10);
  CERASTES_CHECK(global_straight_0[1] == 10 && local[1] == 10);
  CERASTES_CHECK(global_straight_0[2] == 1000000 && local[2] == 1000000);
  CERASTES_CHECK(global_straight_0[3] == 31 && local[3] == 31);
  CERASTES_CHECK(global_straight_0[4] == 15 && local[4] == 15);
  CERASTES_CHECK(global_straight_0[5] == 5 && local[5] == 5);
  return 0;
}

[[maybe_unused]] constexpr long long global_straight_1[6] = {7U, 6L, 4LL, 3UL, 2ULL, 0xFFu};

int elements_straight_1()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {7U, 6L, 4LL, 3UL, 2ULL, 0xFFu};
  CERASTES_CHECK(global_straight_1[0] == 7 && local[0] == 7);
  CERASTES_CHECK(global_straight_1[1] == 6 && local[1] == 6);
  CERASTES_CHECK(global_straight_1[2] == 4 && local[2] == 4);
  CERASTES_CHECK(global_straight_1[3] == 3 && local[3] == 3);
  CERASTES_CHECK(global_straight_1[4] == 2 && local[4] == 2);
  CERASTES_CHECK(global_straight_1[5] == 255 && local[5] == 255);
  return 0;
}

[[maybe_unused]] constexpr long long global_straight_2[6] = {'5', u8'6', u'7', U'8', L'9', '\n'};

int elements_straight_2()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {'5', u8'6', u'7', U'8', L'9', '\n'};
  CERASTES_CHECK(global_straight_2[0] == 53 && local[0] == 53);
  CERASTES_CHECK(global_straight_2[1] == 54 && local[1] == 54);
  CERASTES_CHECK(global_straight_2[2] == 55 && local[2] == 55);
  CERASTES_CHECK(global_straight_2[3] == 56 && local[3] == 56);
  CERASTES_CHECK(global_straight_2[4] == 57 && local[4] == 57);
  CERASTES_CHECK(global_straight_2[5] == 10 && local[5] == 10);
  return 0;
}

[[maybe_unused]] constexpr long long global_straight_3[6] = {'\x41', '\102', '\\', '\'', true, false};

int elements_straight_3()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {'\x41', '\102', '\\', '\'', true, false};
  CERASTES_CHECK(global_straight_3[0] == 65 && local[0] == 65);
  CERASTES_CHECK(global_straight_3[1] == 66 && local[1] == 66);
  CERASTES_CHECK(global_straight_3[2] == 92 && local[2] == 92);
  CERASTES_CHECK(global_straight_3[3] == 39 && local[3] == 39);
  CERASTES_CHECK(global_straight_3[4] == 1 && local[4] == 1);
  CERASTES_CHECK(global_straight_3[5] == 0 && local[5] == 0);
  return 0;
}

[[maybe_unused]] constexpr long long global_straight_4[6] = {'\0', INT_MAX, CHAR_BIT, SCHAR_MIN, INT8_MAX, UINT8_MAX};

int elements_straight_4()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {'\0', INT_MAX, CHAR_BIT, SCHAR_MIN, INT8_MAX, UINT8_MAX};
  CERASTES_CHECK(global_straight_4[0] == 0 && local[0] == 0);
  CERASTES_CHECK(global_straight_4[1] == 2147483647 && local[1] == 2147483647);
  CERASTES_CHECK(global_straight_4[2] == 8 && local[2] == 8);
  CERASTES_CHECK(global_straight_4[3] == -128 && local[3] == -128);
  CERASTES_CHECK(global_straight_4[4] == 127 && local[4] == 127);
  CERASTES_CHECK(global_straight_4[5] == 255 && local[5] == 255);
  return 0;
}

[[maybe_unused]] constexpr long long global_straight_5[4] = {INT16_MIN, UINT16_MAX, sizeof(std::size_t), sizeof(std::int32_t)};

int elements_straight_5()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[4] = {INT16_MIN, UINT16_MAX, sizeof(std::size_t), sizeof(std::int32_t)};
  CERASTES_CHECK(global_straight_5[0] == -32768 && local[0] == -32768);
  CERASTES_CHECK(global_straight_5[1] == 65535 && local[1] == 65535);
  CERASTES_CHECK(global_straight_5[2] == 8 && local[2] == 8);
  CERASTES_CHECK(global_straight_5[3] == 4 && local[3] == 4);
  return 0;
}

int bounds_straight()
    CERASTES_ENSURES(r, r == 1298)
{
  typedef char b_dec[10];
  typedef char b_sep[1'0];
  typedef char b_hex[0x1F];
  typedef char b_oct[017];
  typedef char b_bin[0b101];
  typedef char b_unsigned[7U];
  typedef char b_long[6L];
  typedef char b_llong[4LL];
  typedef char b_ulong[3UL];
  typedef char b_ullong[2ULL];
  typedef char b_hex_u[0xFFu];
  typedef char b_chr['5'];
  typedef char b_u8chr[u8'6'];
  typedef char b_uchr[u'7'];
  typedef char b_u32chr[U'8'];
  typedef char b_wchr[L'9'];
  typedef char b_newline['\n'];
  typedef char b_hexesc['\x41'];
  typedef char b_octesc['\102'];
  typedef char b_backslash['\\'];
  typedef char b_quote['\''];
  typedef char b_yes[true];
  typedef char b_char_bit[CHAR_BIT];
  typedef char b_int8_max[INT8_MAX];
  typedef char b_uint8_max[UINT8_MAX];
  typedef char b_sizeof_size_t[sizeof(std::size_t)];
  typedef char b_sizeof_int32[sizeof(std::int32_t)];
  [[maybe_unused]] int declared[0b101];
  return static_cast<int>(sizeof(b_dec) +
                          sizeof(b_sep) +
                          sizeof(b_hex) +
                          sizeof(b_oct) +
                          sizeof(b_bin) +
                          sizeof(b_unsigned) +
                          sizeof(b_long) +
                          sizeof(b_llong) +
                          sizeof(b_ulong) +
                          sizeof(b_ullong) +
                          sizeof(b_hex_u) +
                          sizeof(b_chr) +
                          sizeof(b_u8chr) +
                          sizeof(b_uchr) +
                          sizeof(b_u32chr) +
                          sizeof(b_wchr) +
                          sizeof(b_newline) +
                          sizeof(b_hexesc) +
                          sizeof(b_octesc) +
                          sizeof(b_backslash) +
                          sizeof(b_quote) +
                          sizeof(b_yes) +
                          sizeof(b_char_bit) +
                          sizeof(b_int8_max) +
                          sizeof(b_uint8_max) +
                          sizeof(b_sizeof_size_t) +
                          sizeof(b_sizeof_int32));
}

long long initializers_straight()
    CERASTES_ENSURES(r, r == 2148517584LL)
{
  long long i_dec = 10;
  long long i_sep = 1'0;
  long long i_sep_long = 1'000'000;
  long long i_hex = 0x1F;
  long long i_oct = 017;
  long long i_bin = 0b101;
  long long i_unsigned = 7U;
  long long i_long = 6L;
  long long i_llong = 4LL;
  long long i_ulong = 3UL;
  long long i_ullong = 2ULL;
  long long i_hex_u = 0xFFu;
  long long i_chr = '5';
  long long i_u8chr = u8'6';
  long long i_uchr = u'7';
  long long i_u32chr = U'8';
  long long i_wchr = L'9';
  long long i_newline = '\n';
  long long i_hexesc = '\x41';
  long long i_octesc = '\102';
  long long i_backslash = '\\';
  long long i_quote = '\'';
  long long i_yes = true;
  long long i_no = false;
  long long i_nul = '\0';
  long long i_int_max = INT_MAX;
  long long i_char_bit = CHAR_BIT;
  long long i_schar_min = SCHAR_MIN;
  long long i_int8_max = INT8_MAX;
  long long i_uint8_max = UINT8_MAX;
  long long i_int16_min = INT16_MIN;
  long long i_uint16_max = UINT16_MAX;
  long long i_sizeof_size_t = sizeof(std::size_t);
  long long i_sizeof_int32 = sizeof(std::int32_t);
  return i_dec +
         i_sep +
         i_sep_long +
         i_hex +
         i_oct +
         i_bin +
         i_unsigned +
         i_long +
         i_llong +
         i_ulong +
         i_ullong +
         i_hex_u +
         i_chr +
         i_u8chr +
         i_uchr +
         i_u32chr +
         i_wchr +
         i_newline +
         i_hexesc +
         i_octesc +
         i_backslash +
         i_quote +
         i_yes +
         i_no +
         i_nul +
         i_int_max +
         i_char_bit +
         i_schar_min +
         i_int8_max +
         i_uint8_max +
         i_int16_min +
         i_uint16_max +
         i_sizeof_size_t +
         i_sizeof_int32;
}

int label_dec_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 10;
  switch (k)
  {
    case M_DEC:
      return 1;
    default:
      return 0;
  }
}

int label_sep_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'0;
  switch (k)
  {
    case M_SEP:
      return 1;
    default:
      return 0;
  }
}

int label_sep_long_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'000'000;
  switch (k)
  {
    case M_SEP_LONG:
      return 1;
    default:
      return 0;
  }
}

int label_hex_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0x1F;
  switch (k)
  {
    case M_HEX:
      return 1;
    default:
      return 0;
  }
}

int label_oct_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 017;
  switch (k)
  {
    case M_OCT:
      return 1;
    default:
      return 0;
  }
}

int label_bin_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0b101;
  switch (k)
  {
    case M_BIN:
      return 1;
    default:
      return 0;
  }
}

int label_unsigned_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 7U;
  switch (k)
  {
    case M_UNSIGNED:
      return 1;
    default:
      return 0;
  }
}

int label_long_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 6L;
  switch (k)
  {
    case M_LONG:
      return 1;
    default:
      return 0;
  }
}

int label_llong_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 4LL;
  switch (k)
  {
    case M_LLONG:
      return 1;
    default:
      return 0;
  }
}

int label_ulong_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 3UL;
  switch (k)
  {
    case M_ULONG:
      return 1;
    default:
      return 0;
  }
}

int label_ullong_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 2ULL;
  switch (k)
  {
    case M_ULLONG:
      return 1;
    default:
      return 0;
  }
}

int label_hex_u_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0xFFu;
  switch (k)
  {
    case M_HEX_U:
      return 1;
    default:
      return 0;
  }
}

int label_chr_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '5';
  switch (k)
  {
    case M_CHR:
      return 1;
    default:
      return 0;
  }
}

int label_wchr_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = L'9';
  switch (k)
  {
    case M_WCHR:
      return 1;
    default:
      return 0;
  }
}

int label_newline_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\n';
  switch (k)
  {
    case M_NEWLINE:
      return 1;
    default:
      return 0;
  }
}

int label_hexesc_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\x41';
  switch (k)
  {
    case M_HEXESC:
      return 1;
    default:
      return 0;
  }
}

int label_octesc_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\102';
  switch (k)
  {
    case M_OCTESC:
      return 1;
    default:
      return 0;
  }
}

int label_backslash_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\\';
  switch (k)
  {
    case M_BACKSLASH:
      return 1;
    default:
      return 0;
  }
}

int label_quote_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\'';
  switch (k)
  {
    case M_QUOTE:
      return 1;
    default:
      return 0;
  }
}

int label_yes_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = true;
  switch (k)
  {
    case M_YES:
      return 1;
    default:
      return 0;
  }
}

int label_no_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = false;
  switch (k)
  {
    case M_NO:
      return 1;
    default:
      return 0;
  }
}

int label_nul_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\0';
  switch (k)
  {
    case M_NUL:
      return 1;
    default:
      return 0;
  }
}

int label_int_max_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT_MAX;
  switch (k)
  {
    case M_INT_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_char_bit_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = CHAR_BIT;
  switch (k)
  {
    case M_CHAR_BIT:
      return 1;
    default:
      return 0;
  }
}

int label_schar_min_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = SCHAR_MIN;
  switch (k)
  {
    case M_SCHAR_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_int8_max_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT8_MAX;
  switch (k)
  {
    case M_INT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_uint8_max_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT8_MAX;
  switch (k)
  {
    case M_UINT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_int16_min_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT16_MIN;
  switch (k)
  {
    case M_INT16_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_uint16_max_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT16_MAX;
  switch (k)
  {
    case M_UINT16_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_size_t_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::size_t);
  switch (k)
  {
    case M_SIZEOF_SIZE_T:
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_int32_macro()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::int32_t);
  switch (k)
  {
    case M_SIZEOF_INT32:
      return 1;
    default:
      return 0;
  }
}

[[maybe_unused]] constexpr long long global_macro_0[6] = {M_DEC, M_SEP, M_SEP_LONG, M_HEX, M_OCT, M_BIN};

int elements_macro_0()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {M_DEC, M_SEP, M_SEP_LONG, M_HEX, M_OCT, M_BIN};
  CERASTES_CHECK(global_macro_0[0] == 10 && local[0] == 10);
  CERASTES_CHECK(global_macro_0[1] == 10 && local[1] == 10);
  CERASTES_CHECK(global_macro_0[2] == 1000000 && local[2] == 1000000);
  CERASTES_CHECK(global_macro_0[3] == 31 && local[3] == 31);
  CERASTES_CHECK(global_macro_0[4] == 15 && local[4] == 15);
  CERASTES_CHECK(global_macro_0[5] == 5 && local[5] == 5);
  return 0;
}

[[maybe_unused]] constexpr long long global_macro_1[6] = {M_UNSIGNED, M_LONG, M_LLONG, M_ULONG, M_ULLONG, M_HEX_U};

int elements_macro_1()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {M_UNSIGNED, M_LONG, M_LLONG, M_ULONG, M_ULLONG, M_HEX_U};
  CERASTES_CHECK(global_macro_1[0] == 7 && local[0] == 7);
  CERASTES_CHECK(global_macro_1[1] == 6 && local[1] == 6);
  CERASTES_CHECK(global_macro_1[2] == 4 && local[2] == 4);
  CERASTES_CHECK(global_macro_1[3] == 3 && local[3] == 3);
  CERASTES_CHECK(global_macro_1[4] == 2 && local[4] == 2);
  CERASTES_CHECK(global_macro_1[5] == 255 && local[5] == 255);
  return 0;
}

[[maybe_unused]] constexpr long long global_macro_2[6] = {M_CHR, M_WCHR, M_NEWLINE, M_HEXESC, M_OCTESC, M_BACKSLASH};

int elements_macro_2()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {M_CHR, M_WCHR, M_NEWLINE, M_HEXESC, M_OCTESC, M_BACKSLASH};
  CERASTES_CHECK(global_macro_2[0] == 53 && local[0] == 53);
  CERASTES_CHECK(global_macro_2[1] == 57 && local[1] == 57);
  CERASTES_CHECK(global_macro_2[2] == 10 && local[2] == 10);
  CERASTES_CHECK(global_macro_2[3] == 65 && local[3] == 65);
  CERASTES_CHECK(global_macro_2[4] == 66 && local[4] == 66);
  CERASTES_CHECK(global_macro_2[5] == 92 && local[5] == 92);
  return 0;
}

[[maybe_unused]] constexpr long long global_macro_3[6] = {M_QUOTE, M_YES, M_NO, M_NUL, M_INT_MAX, M_CHAR_BIT};

int elements_macro_3()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {M_QUOTE, M_YES, M_NO, M_NUL, M_INT_MAX, M_CHAR_BIT};
  CERASTES_CHECK(global_macro_3[0] == 39 && local[0] == 39);
  CERASTES_CHECK(global_macro_3[1] == 1 && local[1] == 1);
  CERASTES_CHECK(global_macro_3[2] == 0 && local[2] == 0);
  CERASTES_CHECK(global_macro_3[3] == 0 && local[3] == 0);
  CERASTES_CHECK(global_macro_3[4] == 2147483647 && local[4] == 2147483647);
  CERASTES_CHECK(global_macro_3[5] == 8 && local[5] == 8);
  return 0;
}

[[maybe_unused]] constexpr long long global_macro_4[6] = {M_SCHAR_MIN, M_INT8_MAX, M_UINT8_MAX, M_INT16_MIN, M_UINT16_MAX, M_SIZEOF_SIZE_T};

int elements_macro_4()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {M_SCHAR_MIN, M_INT8_MAX, M_UINT8_MAX, M_INT16_MIN, M_UINT16_MAX, M_SIZEOF_SIZE_T};
  CERASTES_CHECK(global_macro_4[0] == -128 && local[0] == -128);
  CERASTES_CHECK(global_macro_4[1] == 127 && local[1] == 127);
  CERASTES_CHECK(global_macro_4[2] == 255 && local[2] == 255);
  CERASTES_CHECK(global_macro_4[3] == -32768 && local[3] == -32768);
  CERASTES_CHECK(global_macro_4[4] == 65535 && local[4] == 65535);
  CERASTES_CHECK(global_macro_4[5] == 8 && local[5] == 8);
  return 0;
}

[[maybe_unused]] constexpr long long global_macro_5[1] = {M_SIZEOF_INT32};

int elements_macro_5()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[1] = {M_SIZEOF_INT32};
  CERASTES_CHECK(global_macro_5[0] == 4 && local[0] == 4);
  return 0;
}

int bounds_macro()
    CERASTES_ENSURES(r, r == 1133)
{
  typedef char b_dec[M_DEC];
  typedef char b_sep[M_SEP];
  typedef char b_hex[M_HEX];
  typedef char b_oct[M_OCT];
  typedef char b_bin[M_BIN];
  typedef char b_unsigned[M_UNSIGNED];
  typedef char b_long[M_LONG];
  typedef char b_llong[M_LLONG];
  typedef char b_ulong[M_ULONG];
  typedef char b_ullong[M_ULLONG];
  typedef char b_hex_u[M_HEX_U];
  typedef char b_chr[M_CHR];
  typedef char b_wchr[M_WCHR];
  typedef char b_newline[M_NEWLINE];
  typedef char b_hexesc[M_HEXESC];
  typedef char b_octesc[M_OCTESC];
  typedef char b_backslash[M_BACKSLASH];
  typedef char b_quote[M_QUOTE];
  typedef char b_yes[M_YES];
  typedef char b_char_bit[M_CHAR_BIT];
  typedef char b_int8_max[M_INT8_MAX];
  typedef char b_uint8_max[M_UINT8_MAX];
  typedef char b_sizeof_size_t[M_SIZEOF_SIZE_T];
  typedef char b_sizeof_int32[M_SIZEOF_INT32];
  [[maybe_unused]] int declared[M_BIN];
  return static_cast<int>(sizeof(b_dec) +
                          sizeof(b_sep) +
                          sizeof(b_hex) +
                          sizeof(b_oct) +
                          sizeof(b_bin) +
                          sizeof(b_unsigned) +
                          sizeof(b_long) +
                          sizeof(b_llong) +
                          sizeof(b_ulong) +
                          sizeof(b_ullong) +
                          sizeof(b_hex_u) +
                          sizeof(b_chr) +
                          sizeof(b_wchr) +
                          sizeof(b_newline) +
                          sizeof(b_hexesc) +
                          sizeof(b_octesc) +
                          sizeof(b_backslash) +
                          sizeof(b_quote) +
                          sizeof(b_yes) +
                          sizeof(b_char_bit) +
                          sizeof(b_int8_max) +
                          sizeof(b_uint8_max) +
                          sizeof(b_sizeof_size_t) +
                          sizeof(b_sizeof_int32));
}

long long initializers_macro()
    CERASTES_ENSURES(r, r == 2148517419LL)
{
  long long i_dec = M_DEC;
  long long i_sep = M_SEP;
  long long i_sep_long = M_SEP_LONG;
  long long i_hex = M_HEX;
  long long i_oct = M_OCT;
  long long i_bin = M_BIN;
  long long i_unsigned = M_UNSIGNED;
  long long i_long = M_LONG;
  long long i_llong = M_LLONG;
  long long i_ulong = M_ULONG;
  long long i_ullong = M_ULLONG;
  long long i_hex_u = M_HEX_U;
  long long i_chr = M_CHR;
  long long i_wchr = M_WCHR;
  long long i_newline = M_NEWLINE;
  long long i_hexesc = M_HEXESC;
  long long i_octesc = M_OCTESC;
  long long i_backslash = M_BACKSLASH;
  long long i_quote = M_QUOTE;
  long long i_yes = M_YES;
  long long i_no = M_NO;
  long long i_nul = M_NUL;
  long long i_int_max = M_INT_MAX;
  long long i_char_bit = M_CHAR_BIT;
  long long i_schar_min = M_SCHAR_MIN;
  long long i_int8_max = M_INT8_MAX;
  long long i_uint8_max = M_UINT8_MAX;
  long long i_int16_min = M_INT16_MIN;
  long long i_uint16_max = M_UINT16_MAX;
  long long i_sizeof_size_t = M_SIZEOF_SIZE_T;
  long long i_sizeof_int32 = M_SIZEOF_INT32;
  return i_dec +
         i_sep +
         i_sep_long +
         i_hex +
         i_oct +
         i_bin +
         i_unsigned +
         i_long +
         i_llong +
         i_ulong +
         i_ullong +
         i_hex_u +
         i_chr +
         i_wchr +
         i_newline +
         i_hexesc +
         i_octesc +
         i_backslash +
         i_quote +
         i_yes +
         i_no +
         i_nul +
         i_int_max +
         i_char_bit +
         i_schar_min +
         i_int8_max +
         i_uint8_max +
         i_int16_min +
         i_uint16_max +
         i_sizeof_size_t +
         i_sizeof_int32;
}

int label_dec_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 10;
  switch (k)
  {
    case N_DEC:
      return 1;
    default:
      return 0;
  }
}

int label_sep_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'0;
  switch (k)
  {
    case N_SEP:
      return 1;
    default:
      return 0;
  }
}

int label_sep_long_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'000'000;
  switch (k)
  {
    case N_SEP_LONG:
      return 1;
    default:
      return 0;
  }
}

int label_hex_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0x1F;
  switch (k)
  {
    case N_HEX:
      return 1;
    default:
      return 0;
  }
}

int label_oct_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 017;
  switch (k)
  {
    case N_OCT:
      return 1;
    default:
      return 0;
  }
}

int label_bin_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0b101;
  switch (k)
  {
    case N_BIN:
      return 1;
    default:
      return 0;
  }
}

int label_unsigned_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 7U;
  switch (k)
  {
    case N_UNSIGNED:
      return 1;
    default:
      return 0;
  }
}

int label_long_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 6L;
  switch (k)
  {
    case N_LONG:
      return 1;
    default:
      return 0;
  }
}

int label_llong_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 4LL;
  switch (k)
  {
    case N_LLONG:
      return 1;
    default:
      return 0;
  }
}

int label_ulong_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 3UL;
  switch (k)
  {
    case N_ULONG:
      return 1;
    default:
      return 0;
  }
}

int label_ullong_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 2ULL;
  switch (k)
  {
    case N_ULLONG:
      return 1;
    default:
      return 0;
  }
}

int label_hex_u_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0xFFu;
  switch (k)
  {
    case N_HEX_U:
      return 1;
    default:
      return 0;
  }
}

int label_chr_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '5';
  switch (k)
  {
    case N_CHR:
      return 1;
    default:
      return 0;
  }
}

int label_wchr_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = L'9';
  switch (k)
  {
    case N_WCHR:
      return 1;
    default:
      return 0;
  }
}

int label_newline_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\n';
  switch (k)
  {
    case N_NEWLINE:
      return 1;
    default:
      return 0;
  }
}

int label_hexesc_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\x41';
  switch (k)
  {
    case N_HEXESC:
      return 1;
    default:
      return 0;
  }
}

int label_octesc_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\102';
  switch (k)
  {
    case N_OCTESC:
      return 1;
    default:
      return 0;
  }
}

int label_backslash_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\\';
  switch (k)
  {
    case N_BACKSLASH:
      return 1;
    default:
      return 0;
  }
}

int label_quote_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\'';
  switch (k)
  {
    case N_QUOTE:
      return 1;
    default:
      return 0;
  }
}

int label_yes_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = true;
  switch (k)
  {
    case N_YES:
      return 1;
    default:
      return 0;
  }
}

int label_no_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = false;
  switch (k)
  {
    case N_NO:
      return 1;
    default:
      return 0;
  }
}

int label_nul_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\0';
  switch (k)
  {
    case N_NUL:
      return 1;
    default:
      return 0;
  }
}

int label_int_max_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT_MAX;
  switch (k)
  {
    case N_INT_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_char_bit_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = CHAR_BIT;
  switch (k)
  {
    case N_CHAR_BIT:
      return 1;
    default:
      return 0;
  }
}

int label_schar_min_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = SCHAR_MIN;
  switch (k)
  {
    case N_SCHAR_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_int8_max_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT8_MAX;
  switch (k)
  {
    case N_INT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_uint8_max_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT8_MAX;
  switch (k)
  {
    case N_UINT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_int16_min_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT16_MIN;
  switch (k)
  {
    case N_INT16_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_uint16_max_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT16_MAX;
  switch (k)
  {
    case N_UINT16_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_size_t_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::size_t);
  switch (k)
  {
    case N_SIZEOF_SIZE_T:
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_int32_nested()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::int32_t);
  switch (k)
  {
    case N_SIZEOF_INT32:
      return 1;
    default:
      return 0;
  }
}

[[maybe_unused]] constexpr long long global_nested_0[6] = {N_DEC, N_SEP, N_SEP_LONG, N_HEX, N_OCT, N_BIN};

int elements_nested_0()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {N_DEC, N_SEP, N_SEP_LONG, N_HEX, N_OCT, N_BIN};
  CERASTES_CHECK(global_nested_0[0] == 10 && local[0] == 10);
  CERASTES_CHECK(global_nested_0[1] == 10 && local[1] == 10);
  CERASTES_CHECK(global_nested_0[2] == 1000000 && local[2] == 1000000);
  CERASTES_CHECK(global_nested_0[3] == 31 && local[3] == 31);
  CERASTES_CHECK(global_nested_0[4] == 15 && local[4] == 15);
  CERASTES_CHECK(global_nested_0[5] == 5 && local[5] == 5);
  return 0;
}

[[maybe_unused]] constexpr long long global_nested_1[6] = {N_UNSIGNED, N_LONG, N_LLONG, N_ULONG, N_ULLONG, N_HEX_U};

int elements_nested_1()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {N_UNSIGNED, N_LONG, N_LLONG, N_ULONG, N_ULLONG, N_HEX_U};
  CERASTES_CHECK(global_nested_1[0] == 7 && local[0] == 7);
  CERASTES_CHECK(global_nested_1[1] == 6 && local[1] == 6);
  CERASTES_CHECK(global_nested_1[2] == 4 && local[2] == 4);
  CERASTES_CHECK(global_nested_1[3] == 3 && local[3] == 3);
  CERASTES_CHECK(global_nested_1[4] == 2 && local[4] == 2);
  CERASTES_CHECK(global_nested_1[5] == 255 && local[5] == 255);
  return 0;
}

[[maybe_unused]] constexpr long long global_nested_2[6] = {N_CHR, N_WCHR, N_NEWLINE, N_HEXESC, N_OCTESC, N_BACKSLASH};

int elements_nested_2()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {N_CHR, N_WCHR, N_NEWLINE, N_HEXESC, N_OCTESC, N_BACKSLASH};
  CERASTES_CHECK(global_nested_2[0] == 53 && local[0] == 53);
  CERASTES_CHECK(global_nested_2[1] == 57 && local[1] == 57);
  CERASTES_CHECK(global_nested_2[2] == 10 && local[2] == 10);
  CERASTES_CHECK(global_nested_2[3] == 65 && local[3] == 65);
  CERASTES_CHECK(global_nested_2[4] == 66 && local[4] == 66);
  CERASTES_CHECK(global_nested_2[5] == 92 && local[5] == 92);
  return 0;
}

[[maybe_unused]] constexpr long long global_nested_3[6] = {N_QUOTE, N_YES, N_NO, N_NUL, N_INT_MAX, N_CHAR_BIT};

int elements_nested_3()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {N_QUOTE, N_YES, N_NO, N_NUL, N_INT_MAX, N_CHAR_BIT};
  CERASTES_CHECK(global_nested_3[0] == 39 && local[0] == 39);
  CERASTES_CHECK(global_nested_3[1] == 1 && local[1] == 1);
  CERASTES_CHECK(global_nested_3[2] == 0 && local[2] == 0);
  CERASTES_CHECK(global_nested_3[3] == 0 && local[3] == 0);
  CERASTES_CHECK(global_nested_3[4] == 2147483647 && local[4] == 2147483647);
  CERASTES_CHECK(global_nested_3[5] == 8 && local[5] == 8);
  return 0;
}

[[maybe_unused]] constexpr long long global_nested_4[6] = {N_SCHAR_MIN, N_INT8_MAX, N_UINT8_MAX, N_INT16_MIN, N_UINT16_MAX, N_SIZEOF_SIZE_T};

int elements_nested_4()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {N_SCHAR_MIN, N_INT8_MAX, N_UINT8_MAX, N_INT16_MIN, N_UINT16_MAX, N_SIZEOF_SIZE_T};
  CERASTES_CHECK(global_nested_4[0] == -128 && local[0] == -128);
  CERASTES_CHECK(global_nested_4[1] == 127 && local[1] == 127);
  CERASTES_CHECK(global_nested_4[2] == 255 && local[2] == 255);
  CERASTES_CHECK(global_nested_4[3] == -32768 && local[3] == -32768);
  CERASTES_CHECK(global_nested_4[4] == 65535 && local[4] == 65535);
  CERASTES_CHECK(global_nested_4[5] == 8 && local[5] == 8);
  return 0;
}

[[maybe_unused]] constexpr long long global_nested_5[1] = {N_SIZEOF_INT32};

int elements_nested_5()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[1] = {N_SIZEOF_INT32};
  CERASTES_CHECK(global_nested_5[0] == 4 && local[0] == 4);
  return 0;
}

int bounds_nested()
    CERASTES_ENSURES(r, r == 1133)
{
  typedef char b_dec[N_DEC];
  typedef char b_sep[N_SEP];
  typedef char b_hex[N_HEX];
  typedef char b_oct[N_OCT];
  typedef char b_bin[N_BIN];
  typedef char b_unsigned[N_UNSIGNED];
  typedef char b_long[N_LONG];
  typedef char b_llong[N_LLONG];
  typedef char b_ulong[N_ULONG];
  typedef char b_ullong[N_ULLONG];
  typedef char b_hex_u[N_HEX_U];
  typedef char b_chr[N_CHR];
  typedef char b_wchr[N_WCHR];
  typedef char b_newline[N_NEWLINE];
  typedef char b_hexesc[N_HEXESC];
  typedef char b_octesc[N_OCTESC];
  typedef char b_backslash[N_BACKSLASH];
  typedef char b_quote[N_QUOTE];
  typedef char b_yes[N_YES];
  typedef char b_char_bit[N_CHAR_BIT];
  typedef char b_int8_max[N_INT8_MAX];
  typedef char b_uint8_max[N_UINT8_MAX];
  typedef char b_sizeof_size_t[N_SIZEOF_SIZE_T];
  typedef char b_sizeof_int32[N_SIZEOF_INT32];
  [[maybe_unused]] int declared[N_BIN];
  return static_cast<int>(sizeof(b_dec) +
                          sizeof(b_sep) +
                          sizeof(b_hex) +
                          sizeof(b_oct) +
                          sizeof(b_bin) +
                          sizeof(b_unsigned) +
                          sizeof(b_long) +
                          sizeof(b_llong) +
                          sizeof(b_ulong) +
                          sizeof(b_ullong) +
                          sizeof(b_hex_u) +
                          sizeof(b_chr) +
                          sizeof(b_wchr) +
                          sizeof(b_newline) +
                          sizeof(b_hexesc) +
                          sizeof(b_octesc) +
                          sizeof(b_backslash) +
                          sizeof(b_quote) +
                          sizeof(b_yes) +
                          sizeof(b_char_bit) +
                          sizeof(b_int8_max) +
                          sizeof(b_uint8_max) +
                          sizeof(b_sizeof_size_t) +
                          sizeof(b_sizeof_int32));
}

long long initializers_nested()
    CERASTES_ENSURES(r, r == 2148517419LL)
{
  long long i_dec = N_DEC;
  long long i_sep = N_SEP;
  long long i_sep_long = N_SEP_LONG;
  long long i_hex = N_HEX;
  long long i_oct = N_OCT;
  long long i_bin = N_BIN;
  long long i_unsigned = N_UNSIGNED;
  long long i_long = N_LONG;
  long long i_llong = N_LLONG;
  long long i_ulong = N_ULONG;
  long long i_ullong = N_ULLONG;
  long long i_hex_u = N_HEX_U;
  long long i_chr = N_CHR;
  long long i_wchr = N_WCHR;
  long long i_newline = N_NEWLINE;
  long long i_hexesc = N_HEXESC;
  long long i_octesc = N_OCTESC;
  long long i_backslash = N_BACKSLASH;
  long long i_quote = N_QUOTE;
  long long i_yes = N_YES;
  long long i_no = N_NO;
  long long i_nul = N_NUL;
  long long i_int_max = N_INT_MAX;
  long long i_char_bit = N_CHAR_BIT;
  long long i_schar_min = N_SCHAR_MIN;
  long long i_int8_max = N_INT8_MAX;
  long long i_uint8_max = N_UINT8_MAX;
  long long i_int16_min = N_INT16_MIN;
  long long i_uint16_max = N_UINT16_MAX;
  long long i_sizeof_size_t = N_SIZEOF_SIZE_T;
  long long i_sizeof_int32 = N_SIZEOF_INT32;
  return i_dec +
         i_sep +
         i_sep_long +
         i_hex +
         i_oct +
         i_bin +
         i_unsigned +
         i_long +
         i_llong +
         i_ulong +
         i_ullong +
         i_hex_u +
         i_chr +
         i_wchr +
         i_newline +
         i_hexesc +
         i_octesc +
         i_backslash +
         i_quote +
         i_yes +
         i_no +
         i_nul +
         i_int_max +
         i_char_bit +
         i_schar_min +
         i_int8_max +
         i_uint8_max +
         i_int16_min +
         i_uint16_max +
         i_sizeof_size_t +
         i_sizeof_int32;
}

int label_dec_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 10;
  switch (k)
  {
    case D_DEC:
      return 1;
    default:
      return 0;
  }
}

int label_sep_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'0;
  switch (k)
  {
    case D_SEP:
      return 1;
    default:
      return 0;
  }
}

int label_sep_long_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 1'000'000;
  switch (k)
  {
    case D_SEP_LONG:
      return 1;
    default:
      return 0;
  }
}

int label_hex_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0x1F;
  switch (k)
  {
    case D_HEX:
      return 1;
    default:
      return 0;
  }
}

int label_oct_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 017;
  switch (k)
  {
    case D_OCT:
      return 1;
    default:
      return 0;
  }
}

int label_bin_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0b101;
  switch (k)
  {
    case D_BIN:
      return 1;
    default:
      return 0;
  }
}

int label_unsigned_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 7U;
  switch (k)
  {
    case D_UNSIGNED:
      return 1;
    default:
      return 0;
  }
}

int label_long_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 6L;
  switch (k)
  {
    case D_LONG:
      return 1;
    default:
      return 0;
  }
}

int label_llong_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 4LL;
  switch (k)
  {
    case D_LLONG:
      return 1;
    default:
      return 0;
  }
}

int label_ulong_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 3UL;
  switch (k)
  {
    case D_ULONG:
      return 1;
    default:
      return 0;
  }
}

int label_ullong_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 2ULL;
  switch (k)
  {
    case D_ULLONG:
      return 1;
    default:
      return 0;
  }
}

int label_hex_u_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = 0xFFu;
  switch (k)
  {
    case D_HEX_U:
      return 1;
    default:
      return 0;
  }
}

int label_chr_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '5';
  switch (k)
  {
    case D_CHR:
      return 1;
    default:
      return 0;
  }
}

int label_wchr_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = L'9';
  switch (k)
  {
    case D_WCHR:
      return 1;
    default:
      return 0;
  }
}

int label_newline_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\n';
  switch (k)
  {
    case D_NEWLINE:
      return 1;
    default:
      return 0;
  }
}

int label_hexesc_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\x41';
  switch (k)
  {
    case D_HEXESC:
      return 1;
    default:
      return 0;
  }
}

int label_octesc_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\102';
  switch (k)
  {
    case D_OCTESC:
      return 1;
    default:
      return 0;
  }
}

int label_backslash_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\\';
  switch (k)
  {
    case D_BACKSLASH:
      return 1;
    default:
      return 0;
  }
}

int label_quote_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\'';
  switch (k)
  {
    case D_QUOTE:
      return 1;
    default:
      return 0;
  }
}

int label_yes_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = true;
  switch (k)
  {
    case D_YES:
      return 1;
    default:
      return 0;
  }
}

int label_no_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = false;
  switch (k)
  {
    case D_NO:
      return 1;
    default:
      return 0;
  }
}

int label_nul_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = '\0';
  switch (k)
  {
    case D_NUL:
      return 1;
    default:
      return 0;
  }
}

int label_int_max_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT_MAX;
  switch (k)
  {
    case D_INT_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_char_bit_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = CHAR_BIT;
  switch (k)
  {
    case D_CHAR_BIT:
      return 1;
    default:
      return 0;
  }
}

int label_schar_min_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = SCHAR_MIN;
  switch (k)
  {
    case D_SCHAR_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_int8_max_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT8_MAX;
  switch (k)
  {
    case D_INT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_uint8_max_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT8_MAX;
  switch (k)
  {
    case D_UINT8_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_int16_min_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = INT16_MIN;
  switch (k)
  {
    case D_INT16_MIN:
      return 1;
    default:
      return 0;
  }
}

int label_uint16_max_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = UINT16_MAX;
  switch (k)
  {
    case D_UINT16_MAX:
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_size_t_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::size_t);
  switch (k)
  {
    case D_SIZEOF_SIZE_T:
      return 1;
    default:
      return 0;
  }
}

int label_sizeof_int32_command()
    CERASTES_ENSURES(r, r == 1)
{
  int k = sizeof(std::int32_t);
  switch (k)
  {
    case D_SIZEOF_INT32:
      return 1;
    default:
      return 0;
  }
}

[[maybe_unused]] constexpr long long global_command_0[6] = {D_DEC, D_SEP, D_SEP_LONG, D_HEX, D_OCT, D_BIN};

int elements_command_0()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {D_DEC, D_SEP, D_SEP_LONG, D_HEX, D_OCT, D_BIN};
  CERASTES_CHECK(global_command_0[0] == 10 && local[0] == 10);
  CERASTES_CHECK(global_command_0[1] == 10 && local[1] == 10);
  CERASTES_CHECK(global_command_0[2] == 1000000 && local[2] == 1000000);
  CERASTES_CHECK(global_command_0[3] == 31 && local[3] == 31);
  CERASTES_CHECK(global_command_0[4] == 15 && local[4] == 15);
  CERASTES_CHECK(global_command_0[5] == 5 && local[5] == 5);
  return 0;
}

[[maybe_unused]] constexpr long long global_command_1[6] = {D_UNSIGNED, D_LONG, D_LLONG, D_ULONG, D_ULLONG, D_HEX_U};

int elements_command_1()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {D_UNSIGNED, D_LONG, D_LLONG, D_ULONG, D_ULLONG, D_HEX_U};
  CERASTES_CHECK(global_command_1[0] == 7 && local[0] == 7);
  CERASTES_CHECK(global_command_1[1] == 6 && local[1] == 6);
  CERASTES_CHECK(global_command_1[2] == 4 && local[2] == 4);
  CERASTES_CHECK(global_command_1[3] == 3 && local[3] == 3);
  CERASTES_CHECK(global_command_1[4] == 2 && local[4] == 2);
  CERASTES_CHECK(global_command_1[5] == 255 && local[5] == 255);
  return 0;
}

[[maybe_unused]] constexpr long long global_command_2[6] = {D_CHR, D_WCHR, D_NEWLINE, D_HEXESC, D_OCTESC, D_BACKSLASH};

int elements_command_2()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {D_CHR, D_WCHR, D_NEWLINE, D_HEXESC, D_OCTESC, D_BACKSLASH};
  CERASTES_CHECK(global_command_2[0] == 53 && local[0] == 53);
  CERASTES_CHECK(global_command_2[1] == 57 && local[1] == 57);
  CERASTES_CHECK(global_command_2[2] == 10 && local[2] == 10);
  CERASTES_CHECK(global_command_2[3] == 65 && local[3] == 65);
  CERASTES_CHECK(global_command_2[4] == 66 && local[4] == 66);
  CERASTES_CHECK(global_command_2[5] == 92 && local[5] == 92);
  return 0;
}

[[maybe_unused]] constexpr long long global_command_3[6] = {D_QUOTE, D_YES, D_NO, D_NUL, D_INT_MAX, D_CHAR_BIT};

int elements_command_3()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {D_QUOTE, D_YES, D_NO, D_NUL, D_INT_MAX, D_CHAR_BIT};
  CERASTES_CHECK(global_command_3[0] == 39 && local[0] == 39);
  CERASTES_CHECK(global_command_3[1] == 1 && local[1] == 1);
  CERASTES_CHECK(global_command_3[2] == 0 && local[2] == 0);
  CERASTES_CHECK(global_command_3[3] == 0 && local[3] == 0);
  CERASTES_CHECK(global_command_3[4] == 2147483647 && local[4] == 2147483647);
  CERASTES_CHECK(global_command_3[5] == 8 && local[5] == 8);
  return 0;
}

[[maybe_unused]] constexpr long long global_command_4[6] = {D_SCHAR_MIN, D_INT8_MAX, D_UINT8_MAX, D_INT16_MIN, D_UINT16_MAX, D_SIZEOF_SIZE_T};

int elements_command_4()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[6] = {D_SCHAR_MIN, D_INT8_MAX, D_UINT8_MAX, D_INT16_MIN, D_UINT16_MAX, D_SIZEOF_SIZE_T};
  CERASTES_CHECK(global_command_4[0] == -128 && local[0] == -128);
  CERASTES_CHECK(global_command_4[1] == 127 && local[1] == 127);
  CERASTES_CHECK(global_command_4[2] == 255 && local[2] == 255);
  CERASTES_CHECK(global_command_4[3] == -32768 && local[3] == -32768);
  CERASTES_CHECK(global_command_4[4] == 65535 && local[4] == 65535);
  CERASTES_CHECK(global_command_4[5] == 8 && local[5] == 8);
  return 0;
}

[[maybe_unused]] constexpr long long global_command_5[1] = {D_SIZEOF_INT32};

int elements_command_5()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] const long long local[1] = {D_SIZEOF_INT32};
  CERASTES_CHECK(global_command_5[0] == 4 && local[0] == 4);
  return 0;
}

int bounds_command()
    CERASTES_ENSURES(r, r == 1133)
{
  typedef char b_dec[D_DEC];
  typedef char b_sep[D_SEP];
  typedef char b_hex[D_HEX];
  typedef char b_oct[D_OCT];
  typedef char b_bin[D_BIN];
  typedef char b_unsigned[D_UNSIGNED];
  typedef char b_long[D_LONG];
  typedef char b_llong[D_LLONG];
  typedef char b_ulong[D_ULONG];
  typedef char b_ullong[D_ULLONG];
  typedef char b_hex_u[D_HEX_U];
  typedef char b_chr[D_CHR];
  typedef char b_wchr[D_WCHR];
  typedef char b_newline[D_NEWLINE];
  typedef char b_hexesc[D_HEXESC];
  typedef char b_octesc[D_OCTESC];
  typedef char b_backslash[D_BACKSLASH];
  typedef char b_quote[D_QUOTE];
  typedef char b_yes[D_YES];
  typedef char b_char_bit[D_CHAR_BIT];
  typedef char b_int8_max[D_INT8_MAX];
  typedef char b_uint8_max[D_UINT8_MAX];
  typedef char b_sizeof_size_t[D_SIZEOF_SIZE_T];
  typedef char b_sizeof_int32[D_SIZEOF_INT32];
  [[maybe_unused]] int declared[D_BIN];
  return static_cast<int>(sizeof(b_dec) +
                          sizeof(b_sep) +
                          sizeof(b_hex) +
                          sizeof(b_oct) +
                          sizeof(b_bin) +
                          sizeof(b_unsigned) +
                          sizeof(b_long) +
                          sizeof(b_llong) +
                          sizeof(b_ulong) +
                          sizeof(b_ullong) +
                          sizeof(b_hex_u) +
                          sizeof(b_chr) +
                          sizeof(b_wchr) +
                          sizeof(b_newline) +
                          sizeof(b_hexesc) +
                          sizeof(b_octesc) +
                          sizeof(b_backslash) +
                          sizeof(b_quote) +
                          sizeof(b_yes) +
                          sizeof(b_char_bit) +
                          sizeof(b_int8_max) +
                          sizeof(b_uint8_max) +
                          sizeof(b_sizeof_size_t) +
                          sizeof(b_sizeof_int32));
}

long long initializers_command()
    CERASTES_ENSURES(r, r == 2148517419LL)
{
  long long i_dec = D_DEC;
  long long i_sep = D_SEP;
  long long i_sep_long = D_SEP_LONG;
  long long i_hex = D_HEX;
  long long i_oct = D_OCT;
  long long i_bin = D_BIN;
  long long i_unsigned = D_UNSIGNED;
  long long i_long = D_LONG;
  long long i_llong = D_LLONG;
  long long i_ulong = D_ULONG;
  long long i_ullong = D_ULLONG;
  long long i_hex_u = D_HEX_U;
  long long i_chr = D_CHR;
  long long i_wchr = D_WCHR;
  long long i_newline = D_NEWLINE;
  long long i_hexesc = D_HEXESC;
  long long i_octesc = D_OCTESC;
  long long i_backslash = D_BACKSLASH;
  long long i_quote = D_QUOTE;
  long long i_yes = D_YES;
  long long i_no = D_NO;
  long long i_nul = D_NUL;
  long long i_int_max = D_INT_MAX;
  long long i_char_bit = D_CHAR_BIT;
  long long i_schar_min = D_SCHAR_MIN;
  long long i_int8_max = D_INT8_MAX;
  long long i_uint8_max = D_UINT8_MAX;
  long long i_int16_min = D_INT16_MIN;
  long long i_uint16_max = D_UINT16_MAX;
  long long i_sizeof_size_t = D_SIZEOF_SIZE_T;
  long long i_sizeof_int32 = D_SIZEOF_INT32;
  return i_dec +
         i_sep +
         i_sep_long +
         i_hex +
         i_oct +
         i_bin +
         i_unsigned +
         i_long +
         i_llong +
         i_ulong +
         i_ullong +
         i_hex_u +
         i_chr +
         i_wchr +
         i_newline +
         i_hexesc +
         i_octesc +
         i_backslash +
         i_quote +
         i_yes +
         i_no +
         i_nul +
         i_int_max +
         i_char_bit +
         i_schar_min +
         i_int8_max +
         i_uint8_max +
         i_int16_min +
         i_uint16_max +
         i_sizeof_size_t +
         i_sizeof_int32;
}

#define M_NULLPTR nullptr
#define I_NULLPTR nullptr
#define N_NULLPTR I_NULLPTR
#ifndef D_NULLPTR
#define D_NULLPTR nullptr
#endif

int pointers()
    CERASTES_ENSURES(r, r == 4)
{
  int* straight = nullptr;
  int* macro = M_NULLPTR;
  int* nested = N_NULLPTR;
  int* command = D_NULLPTR;
  return (straight == nullptr ? 1 : 0) + (macro == nullptr ? 1 : 0) + (nested == nullptr ? 1 : 0) + (command == nullptr ? 1 : 0);
}

#define M_INT64_MAX INT64_MAX
#define M_SIZE_MAX SIZE_MAX
#define M_UINT_MAX UINT_MAX
#define M_INT_MIN INT_MIN

int widest()
    CERASTES_ENSURES(r, r == 0)
{
  [[maybe_unused]] long long large = INT64_MAX;
  [[maybe_unused]] long long large_macro = M_INT64_MAX;
  [[maybe_unused]] std::size_t size = SIZE_MAX;
  [[maybe_unused]] std::size_t size_macro = M_SIZE_MAX;
  [[maybe_unused]] unsigned wide = UINT_MAX;
  [[maybe_unused]] unsigned wide_macro = M_UINT_MAX;
  [[maybe_unused]] int small = INT_MIN;
  [[maybe_unused]] int small_macro = M_INT_MIN;
  CERASTES_CHECK(large == large_macro && size == size_macro && wide == wide_macro && small == small_macro);
  CERASTES_CHECK(large == 9223372036854775807LL && wide == 4294967295U && small == -2147483647 - 1);
  return 0;
}
