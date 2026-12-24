
namespace N { int *peek(); }
extern "C" int *get() { return N::peek(); }
