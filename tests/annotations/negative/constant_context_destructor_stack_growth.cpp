// expect: rejected expr_not_constant @ L30
// mode: c++20
// twin: tests/annotations/spec_functions/constexpr_spec_functions.cpp
// Mutation of the twin: a temporary with a marked destructor is made before many others, in a constant evaluation whose stack grows.
// Pins: owed by the pin move 9 (commit P's gap that the merge closes, upstream GH #656): the destructor call of a temporary made before the constexpr stack grew was dropped, so the mark was never asked and the assertion held. Only `Marked`'s destructor is marked, and 512 temporaries follow it
// At the old pin this program gives no front-end error (only cerastes's two refusals of the mark on a destructor)
#include <cerastes.h>

template <unsigned... I> struct Indices {};
template <unsigned... I> auto twice(Indices<I...>) -> Indices<I..., (sizeof...(I) + I)...>;
template <unsigned N> struct MakeIndices { using type = decltype(twice(typename MakeIndices<N - 1>::type{})); };
template <> struct MakeIndices<0> { using type = Indices<0>; };

struct Marked {
  CERASTES_PURE constexpr ~Marked() {}
};

struct Big {
  unsigned id;
  char padding[4096]{};
  constexpr ~Big() {}
};

template <unsigned... I> constexpr bool all(Indices<I...>)
{
  (void)Marked{}, ((void)Big{I}, ...);
  return true;
}

static_assert(all(MakeIndices<9>::type{}));  // <- here
