struct S { int a; }; enum E { E0, E1 };
extern int (**where(void))();
int (**get(void))(int *, ...) { return where(); }
