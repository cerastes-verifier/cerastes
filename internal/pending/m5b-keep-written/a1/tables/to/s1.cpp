unsigned long f1() { char a[sizeof "ab"] = {}; return sizeof(a); }
unsigned long f2() { char a[sizeof __PRETTY_FUNCTION__] = {}; return sizeof(a); }
unsigned long f3() { char a[sizeof(__typeof__(__PRETTY_FUNCTION__))] = {}; return sizeof(a); }
unsigned long f4() { return sizeof(__typeof__(__PRETTY_FUNCTION__)); }
unsigned long f5() { return sizeof(__typeof__("abc")); }
unsigned long f6() { return sizeof "abc"; }
