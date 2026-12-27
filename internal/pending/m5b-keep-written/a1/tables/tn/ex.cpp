struct S
{
    explicit(sizeof(int) == 4) S(int) {}
};
void f() noexcept(1 + 1 == 2) {}
