
unsigned long f()
    
{
    char b[sizeof(__FILE__)] = {};
    return sizeof(b);
}
#include <cstdio>
int main(){printf("%lu\n",f());}
