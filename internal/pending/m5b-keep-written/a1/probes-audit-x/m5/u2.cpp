enum class E { a };
struct S { [[maybe_unused]] using enum E; };
