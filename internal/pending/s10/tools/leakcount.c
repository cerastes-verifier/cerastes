/* Part of the S10 bench (attack.py): an exact count of the heap blocks that the program's own code allocated and that are
 * still allocated at exit.  Loaded with DYLD_INSERT_LIBRARIES into a build WITHOUT sanitizers; on this Mac no sanitizer
 * reports a leak, and leaks(1) misses a single lost block.  Unlike a reachability checker it also counts a block that a
 * global still points to.  Blocks of libraries (stdio buffers, the C++ runtime, vlibc_malloc's arenas) are not counted.
 * The report is one line on the file that LEAKCOUNT_OUT names; no line means the program did not reach exit. */
#include <dlfcn.h>
#include <mach-o/loader.h>
#include <mach-o/dyld.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLOTS 65536

static struct { void *p; size_t n; const char *in; } slot[SLOTS];
static int overflowed;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

/* The program's image: not image 0, which is another one when a library is inserted. */
static const void *program(void)
{
    static const void *header;
    for (uint32_t i = 0; header == NULL && i < _dyld_image_count(); i++)
        if (_dyld_get_image_header(i)->filetype == MH_EXECUTE)
            header = _dyld_get_image_header(i);
    return header;
}

static void add(void *p, size_t n, void *caller)
{
    Dl_info info;
    if (p == NULL || dladdr(caller, &info) == 0 || info.dli_fbase != program())
        return;
    pthread_mutex_lock(&lock);
    int i = 0;
    while (i < SLOTS && slot[i].p != NULL)
        i++;
    if (i == SLOTS)
        overflowed = 1;
    else {
        slot[i].p = p;
        slot[i].n = n;
        slot[i].in = info.dli_sname ? info.dli_sname : "?";
    }
    pthread_mutex_unlock(&lock);
}

static void drop(void *p)
{
    if (p == NULL)
        return;
    pthread_mutex_lock(&lock);
    for (int i = 0; i < SLOTS; i++)
        if (slot[i].p == p) {
            slot[i].p = NULL;
            break;
        }
    pthread_mutex_unlock(&lock);
}

static void *my_malloc(size_t n)
{
    void *p = malloc(n);
    add(p, n, __builtin_return_address(0));
    return p;
}

static void *my_calloc(size_t a, size_t b)
{
    void *p = calloc(a, b);
    add(p, a * b, __builtin_return_address(0));
    return p;
}

static void *my_realloc(void *q, size_t n)
{
    void *p = realloc(q, n);
    if (p != NULL || n == 0) {
        drop(q);
        add(p, n, __builtin_return_address(0));
    }
    return p;
}

static void *my_aligned_alloc(size_t a, size_t n)
{
    void *p = aligned_alloc(a, n);
    add(p, n, __builtin_return_address(0));
    return p;
}

static int my_posix_memalign(void **p, size_t a, size_t n)
{
    int r = posix_memalign(p, a, n);
    if (r == 0)
        add(*p, n, __builtin_return_address(0));
    return r;
}

static char *my_strdup(const char *s)
{
    char *p = strdup(s);
    add(p, p ? strlen(p) + 1 : 0, __builtin_return_address(0));
    return p;
}

static char *my_strndup(const char *s, size_t n)
{
    char *p = strndup(s, n);
    add(p, p ? strlen(p) + 1 : 0, __builtin_return_address(0));
    return p;
}

static void my_free(void *p)
{
    drop(p);
    free(p);
}

static void report(void)
{
    const char *path = getenv("LEAKCOUNT_OUT");
    FILE *f = path ? fopen(path, "w") : NULL;
    if (f == NULL)
        return;
    size_t blocks = 0, bytes = 0;
    const char *in = "";
    for (int i = 0; i < SLOTS; i++)
        if (slot[i].p != NULL) {
            blocks++;
            bytes += slot[i].n;
            in = slot[i].in;
        }
    if (overflowed)
        fputs("leakcount: overflow\n", f);
    else
        fprintf(f, "leakcount: %zu block(s), %zu byte(s)%s%s\n", blocks, bytes, blocks ? ", one allocated in " : "", in);
    fclose(f);
}

__attribute__((constructor)) static void start(void)
{
    atexit(report);
}

#define INTERPOSE(mine, theirs)                                                                                        \
    __attribute__((used, section("__DATA,__interpose"))) static struct { const void *m; const void *t; }               \
        interpose_##theirs = {(const void *)&mine, (const void *)&theirs}

INTERPOSE(my_malloc, malloc);
INTERPOSE(my_calloc, calloc);
INTERPOSE(my_realloc, realloc);
INTERPOSE(my_aligned_alloc, aligned_alloc);
INTERPOSE(my_posix_memalign, posix_memalign);
INTERPOSE(my_strdup, strdup);
INTERPOSE(my_strndup, strndup);
INTERPOSE(my_free, free);
