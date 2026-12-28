struct S { int a; int b; int c = 4; };
int f()
{
    S s {1};
    return s.b;
}
