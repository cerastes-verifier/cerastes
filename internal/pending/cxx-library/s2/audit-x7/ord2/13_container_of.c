#include <cerastes.h>
#include <stddef.h>
#define container_of(p, T, m) ((T*)((char*)(p) - offsetof(T, m)))
#define DECLARE_LIST(T) struct T##_list { struct T* head; size_t size; }
struct item { int v; };
DECLARE_LIST(item);
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct item_list l = { NULL, 0 };
    return l.size == 0;
}
