#pragma once
template <auto F> struct Hold { decltype(F) f = F; };
template <auto F> struct Ctor { decltype(F()) p; Ctor() : p(F()) {} };
template <int *P> struct Set { int v; ~Set() { *P = 5; } };
template <int *P> struct SetT { int v = (*P = 5); };
template <auto F> struct St { static decltype(F) f; static constexpr decltype(F) g = F; enum { e = 1 }; };
template <auto F> decltype(F) St<F>::f = F;
template <auto F> inline constexpr decltype(F) var_v = F;
template <auto F> struct Conv { operator int *() const { return F(); } int *operator()() const { return F(); } static int *sf() { return F(); } int *mf() const { return F(); } };
template <int *P> struct Eq { int v; bool operator==(const Eq &) const { *P = 5; return true; } };
template <int *P> struct Cp { int v; Cp(int k) : v(k) {} Cp(const Cp &o) : v(o.v) { *P = 5; } };
template <int *P> struct As { int v; As &operator=(const As &o) { *P = 5; return *this; } };
