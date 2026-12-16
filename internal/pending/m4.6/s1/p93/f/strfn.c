// P93 (f): the draft bodies of vlibc's src/string.c as USER code (non-reserved names), item 3's atoms replaced by ranges with a count.
#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>

CERASTES_PURE bool byte_same(size_t k, const char* a, const char* b, size_t n)
{
    return !(k < n) || a[k] == b[k];
}

CERASTES_PURE bool byte_is(size_t k, const char* s, int c, size_t n)
{
    return !(k < n) || s[k] == (c > 127 ? c - 256 : c);
}

CERASTES_PURE bool nonzero_at(size_t k, const char* s, size_t n)
{
    return !(k < n) || s[k] != 0;
}

CERASTES_PURE bool bytes_equal(const char* a, const char* b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n)) CERASTES_DECREASES(n - i)
{
    return i == n || (a[i] == b[i] && bytes_equal(a, b, i + 1, n));
}

// strlen: the string atom replaced by a range (s, len + 1) over an extra count len, the terminator and no earlier zero.
size_t my_strlen(const char* s, size_t len)
    CERASTES_REQUIRES(len < SIZE_MAX && cerastes_reads_range(s, len + 1) && s[len] == 0 && cerastes_forall(nonzero_at, s, len))
    CERASTES_ENSURES(r, cerastes_reads_range(s, len + 1) && r == len)
{
    size_t i = 0U;
    CERASTES_INVARIANT(i <= len && cerastes_forall(nonzero_at, s, i)) CERASTES_DECREASES(len - i)
    while (s[i] != '\0')
    {
        ++i;
    }
    return i;
}

char* my_memcpy(char* dest, const char* src, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(dest, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(r, cerastes_owns_range(dest, n) && cerastes_reads_range(src, n) && cerastes_forall(byte_same, dest, src, n) && r == dest)
{
    size_t i = 0U;
    CERASTES_INVARIANT(i <= n && cerastes_forall(byte_same, dest, src, i)) CERASTES_DECREASES(n - i)
    while (i < n)
    {
        dest[i] = src[i];
        ++i;
    }
    return dest;
}

int my_memcmp(const char* s1, const char* s2, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(s1, n) && cerastes_reads_range(s2, n))
    CERASTES_ENSURES(r, cerastes_reads_range(s1, n) && cerastes_reads_range(s2, n) && (r == 0) == bytes_equal(s1, s2, 0, n))
{
    size_t i = 0U;
    CERASTES_INVARIANT(i <= n && cerastes_forall(byte_same, s1, s2, i)) CERASTES_DECREASES(n - i)
    while (i < n && s1[i] == s2[i])
    {
        ++i;
    }
    int result = 0;
    if (i < n)
    {
        int a = s1[i];
        int b = s2[i];
        if (a < 0)
        {
            a += 256;
        }
        if (b < 0)
        {
            b += 256;
        }
        result = a - b;
    }
    return result;
}

int my_strcmp(const char* s1, const char* s2, size_t len1, size_t len2)
    CERASTES_REQUIRES(len1 < SIZE_MAX && len2 < SIZE_MAX && cerastes_reads_range(s1, len1 + 1) && s1[len1] == 0 && cerastes_forall(nonzero_at, s1, len1) && cerastes_reads_range(s2, len2 + 1) && s2[len2] == 0 && cerastes_forall(nonzero_at, s2, len2))
    CERASTES_ENSURES(r, cerastes_reads_range(s1, len1 + 1) && cerastes_reads_range(s2, len2 + 1) && (r == 0) == (len1 == len2 && bytes_equal(s1, s2, 0, len1)))
{
    size_t i = 0U;
    CERASTES_INVARIANT(i <= len1 && i <= len2 && cerastes_forall(byte_same, s1, s2, i) && cerastes_forall(nonzero_at, s1, i)) CERASTES_DECREASES(len1 - i)
    while (s1[i] != '\0' && s1[i] == s2[i])
    {
        ++i;
    }
    int a = s1[i];
    int b = s2[i];
    if (a < 0)
    {
        a += 256;
    }
    if (b < 0)
    {
        b += 256;
    }
    return a - b;
}

char* my_strcpy(char* dest, const char* src, size_t len)
    CERASTES_REQUIRES(len < SIZE_MAX && cerastes_reads_range(src, len + 1) && src[len] == 0 && cerastes_forall(nonzero_at, src, len) && cerastes_owns_range(dest, len + 1))
    CERASTES_ENSURES(r, cerastes_reads_range(src, len + 1) && cerastes_owns_range(dest, len + 1) && cerastes_forall(byte_same, dest, src, len + 1) && r == dest)
{
    size_t i = 0U;
    CERASTES_INVARIANT(i <= len && cerastes_forall(byte_same, dest, src, i)) CERASTES_DECREASES(len - i)
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        ++i;
    }
    dest[i] = '\0';
    return dest;
}

char* my_memset(char* s, int c, size_t n)
    CERASTES_REQUIRES(-128 <= c && c <= 255 && cerastes_owns_range(s, n))
    CERASTES_ENSURES(r, cerastes_owns_range(s, n) && cerastes_forall(byte_is, s, c, n) && r == s)
{
    int byte = c % 256;
    if (byte < 0)
    {
        byte += 256;
    }
    if (byte > 127)
    {
        byte -= 256;
    }
    const char value = (char)byte;
    size_t i = 0U;
    CERASTES_INVARIANT(i <= n && cerastes_forall(byte_is, s, c, i)) CERASTES_DECREASES(n - i)
    while (i < n)
    {
        s[i] = value;
        ++i;
    }
    return s;
}
