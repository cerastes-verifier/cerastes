// LOOK (verify, pin vs merged): 5177d83d23: a cv-qualified explicit underlying type: base_type keeps the qualifier; cerastes must give the same verdict (encode.cpp skip_typerefs base_type).
enum E : const unsigned char { e = 5 };
int f(E x) { return x + e; }
