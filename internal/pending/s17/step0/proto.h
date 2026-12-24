#pragma once
namespace cerastes::detail_ {
inline constinit thread_local bool active_ = false;
inline constinit thread_local bool touched_ = false;
constexpr bool nested_() noexcept { if consteval { return true; } else { return active_; } }
struct clause_
{
    clause_() noexcept { active_ = true; touched_ = false; }
    clause_(const clause_&) = delete;
    ~clause_() { active_ = false; }
    bool operator()(bool b) const noexcept { return b || touched_; }
};
inline bool place_(const void* p) noexcept { return p != nullptr; }
}
#define CLAUSE_(...) cerastes::detail_::nested_() || cerastes::detail_::clause_{}(static_cast<bool>(__VA_ARGS__))
#define REQUIRES(...) pre(CLAUSE_(__VA_ARGS__))
#define owns_(x) (cerastes::detail_::place_(__builtin_addressof(x)))
