// candidate A header piece: a sequence type and operations with one spelling for C and C++,
// declared and never defined (like the specification functions); T may be any object type
#include <cerastes.h>
struct cerastes_seq_tag_;
#define cerastes_seq(T) __typeof__(T (*)(struct cerastes_seq_tag_ *))
#ifdef __cplusplus
extern "C" {
#endif
const void *cerastes_seq_new_(int, ...);
const void *cerastes_seq_op_(const void *, ...);
const void *cerastes_seq_at_(const void *, ...);
unsigned long cerastes_seq_len_(const void *);
#ifdef __cplusplus
}
#endif
#define cerastes_seq_empty(T) ((cerastes_seq(T))cerastes_seq_new_(0))
#define cerastes_seq_of(T, ...) ((cerastes_seq(T))cerastes_seq_new_(1, __VA_ARGS__))
#define cerastes_seq_len(s) (cerastes_seq_len_((const void *)(s)))
#define cerastes_seq_at(s, i) (*(__typeof__((s)(0)) const *)cerastes_seq_at_((const void *)(s), (i)))
#define cerastes_seq_concat(a, b) ((__typeof__(a))cerastes_seq_op_((const void *)(a), 0, (b)))
#define cerastes_seq_take(a, n) ((__typeof__(a))cerastes_seq_op_((const void *)(a), 1, (n)))
#define cerastes_seq_drop(a, n) ((__typeof__(a))cerastes_seq_op_((const void *)(a), 2, (n)))
#ifdef CERASTES_ATTRIBUTES_
#  define CERASTES_GHOST(...) [[cerastes::ghost(__VA_ARGS__)]]
#else
#  define CERASTES_GHOST(...)
#endif
