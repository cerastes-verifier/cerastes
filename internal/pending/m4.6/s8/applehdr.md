# Apple Libc headers read in session 8 (2026-12-20), not copied

Fetched from https://raw.githubusercontent.com/apple-oss-distributions/Libc/main/include/secure/_common.h and
.../include/secure/_string.h (Libc main on GitHub; the SDK on GitHub's macos-27 runner may differ). The lines record 0075
item 14 relies on:

```
40:#define __darwin_obsz0(object) __builtin_object_size (object, 0)
41:#define __darwin_obsz(object) __builtin_object_size (object, _USE_FORTIFY_LEVEL > 1 ? 1 : 0)
42:#define __darwin_pass_obsz0 __attribute__((__pass_object_size__(0)))
43:#define __darwin_pass_obsz __attribute__((__pass_object_size__(_USE_FORTIFY_LEVEL > 1 ? 1 : 0)))
44:#define __memcpy_chk_func __memcpy_ptrchk
45-#endif
--
60:#define __memset_chk_func __memset_ptrchk
61-#endif
--
126:#define __memcpy_chk_func(dest, ...) \
127-		__builtin___memcpy_chk (dest, __VA_ARGS__, __darwin_obsz0 (dest))
--
136:#define __memset_chk_func(dest, ...) \
137-		__builtin___memset_chk (dest, __VA_ARGS__, __darwin_obsz0 (dest))
--
172:#define __strcpy_chk_func(dest, ...) \
173-		__builtin___strcpy_chk (dest, __VA_ARGS__, __darwin_obsz (dest))
```
