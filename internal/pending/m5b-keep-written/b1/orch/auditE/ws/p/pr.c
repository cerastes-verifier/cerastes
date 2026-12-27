#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
#define NAME XS
#define NAME2 NAME
#define OPEN XS(
#define ID(x) x
#define OBJ NAME(a EMPTY b)
void f(void)
{
    char a1[sizeof(NAME(a EMPTY b))];
    char a2[sizeof(NAME2(a EMPTY b))];
    char a3[sizeof(OPEN a EMPTY b))];
    char a4[sizeof(ID(XS)(a EMPTY b))];
    char a5[sizeof ID(NAME)(q)];
    char a6[sizeof(OBJ)];
}
