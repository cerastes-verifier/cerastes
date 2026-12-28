#include <cerastes.h>
unsigned long f1(int a, int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(0 && a) : p)); }
unsigned long f2(int a, int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(0 ? a : 0) : p)); }
unsigned long f3(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)((void)0, 0) : p)); }
unsigned long f4(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(int)(float)0 : p)); }
int main(void) CERASTES_ENSURES(r, r == 4)
{
    return (int)f1(1, 0);
}
