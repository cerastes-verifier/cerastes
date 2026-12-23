template<class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };
