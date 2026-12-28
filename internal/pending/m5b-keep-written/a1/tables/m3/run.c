#define N 1
#pragma push_macro("N")
#define N 2
#undef N
#pragma pop_macro("N")
int main(void) { return N; }
