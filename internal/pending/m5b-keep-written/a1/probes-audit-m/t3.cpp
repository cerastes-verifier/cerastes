template<int N> struct R { };
template<class T> struct S {
    R<sizeof(T) == 1 ? 45 : 46> r;
    R<(sizeof(T), 47)> r2;
};
template<class T, int D = sizeof(T) == 1 ? 85 : 86> struct Q { };
S<char> s;
Q<char> q;
