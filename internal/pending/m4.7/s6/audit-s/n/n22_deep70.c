#include <cerastes.h>
#include <stddef.h>
struct L0 { unsigned char c; };
struct L1 { struct L0 a; };
struct L2 { struct L1 a; };
struct L3 { struct L2 a; };
struct L4 { struct L3 a; };
struct L5 { struct L4 a; };
struct L6 { struct L5 a; };
struct L7 { struct L6 a; };
struct L8 { struct L7 a; };
struct L9 { struct L8 a; };
struct L10 { struct L9 a; };
struct L11 { struct L10 a; };
struct L12 { struct L11 a; };
struct L13 { struct L12 a; };
struct L14 { struct L13 a; };
struct L15 { struct L14 a; };
struct L16 { struct L15 a; };
struct L17 { struct L16 a; };
struct L18 { struct L17 a; };
struct L19 { struct L18 a; };
struct L20 { struct L19 a; };
struct L21 { struct L20 a; };
struct L22 { struct L21 a; };
struct L23 { struct L22 a; };
struct L24 { struct L23 a; };
struct L25 { struct L24 a; };
struct L26 { struct L25 a; };
struct L27 { struct L26 a; };
struct L28 { struct L27 a; };
struct L29 { struct L28 a; };
struct L30 { struct L29 a; };
struct L31 { struct L30 a; };
struct L32 { struct L31 a; };
struct L33 { struct L32 a; };
struct L34 { struct L33 a; };
struct L35 { struct L34 a; };
struct L36 { struct L35 a; };
struct L37 { struct L36 a; };
struct L38 { struct L37 a; };
struct L39 { struct L38 a; };
struct L40 { struct L39 a; };
struct L41 { struct L40 a; };
struct L42 { struct L41 a; };
struct L43 { struct L42 a; };
struct L44 { struct L43 a; };
struct L45 { struct L44 a; };
struct L46 { struct L45 a; };
struct L47 { struct L46 a; };
struct L48 { struct L47 a; };
struct L49 { struct L48 a; };
struct L50 { struct L49 a; };
struct L51 { struct L50 a; };
struct L52 { struct L51 a; };
struct L53 { struct L52 a; };
struct L54 { struct L53 a; };
struct L55 { struct L54 a; };
struct L56 { struct L55 a; };
struct L57 { struct L56 a; };
struct L58 { struct L57 a; };
struct L59 { struct L58 a; };
struct L60 { struct L59 a; };
struct L61 { struct L60 a; };
struct L62 { struct L61 a; };
struct L63 { struct L62 a; };
struct L64 { struct L63 a; };
struct L65 { struct L64 a; };
struct L66 { struct L65 a; };
struct L67 { struct L66 a; };
struct L68 { struct L67 a; };
struct L69 { struct L68 a; };
struct top { struct L69 a; int k; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct top *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct top s;
    return &s;
}
int use(void)
{
    int *a = get();
    struct top *q = where();
    q->k = 1;
    *a = 0;
    CERASTES_CHECK(q->k == 1 || q->k == 0);
    return 0;
}
