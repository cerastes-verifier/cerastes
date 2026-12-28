enum EI : int { IM = -2, IP = 3, IQ, IR = 7 };
enum { AA = 1, BB };
int f(void) { return IM + IP + IQ + IR + AA + BB; }
