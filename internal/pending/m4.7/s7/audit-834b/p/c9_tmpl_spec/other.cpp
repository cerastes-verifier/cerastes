
template <class T> int *peek(T); extern template int *peek<int>(int);
extern "C" int *get() { return peek<int>(1); }
