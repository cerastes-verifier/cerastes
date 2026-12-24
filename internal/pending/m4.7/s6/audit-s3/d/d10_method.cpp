#include <cerastes.h>
struct pair { int a; int b; };
struct src {
    int id;
    int *get() [[cerastes::requires(cerastes::owns(*this))]] [[cerastes::ensures(r: cerastes::owns(*this) && r != nullptr && cerastes::owns(*r))]];
};
