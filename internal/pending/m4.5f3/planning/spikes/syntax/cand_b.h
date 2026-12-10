// candidate header piece, ISO-clean: only function-pointer to function-pointer conversions
#include <cerastes.h>
struct cerastes_seq_tag_;
typedef void (*cerastes_seq_any_)(void);
#define cerastes_seq(T) __typeof__(T (*)(struct cerastes_seq_tag_ *))
#ifdef __cplusplus
extern "C" {
#endif
cerastes_seq_any_ cerastes_seq_new_(int, ...);
cerastes_seq_any_ cerastes_seq_op_(int, ...);
const void *cerastes_seq_at_(cerastes_seq_any_, ...);
unsigned long cerastes_seq_len_(cerastes_seq_any_);
#ifdef __cplusplus
}
#endif
#define cerastes_seq_empty(T) ((cerastes_seq(T))cerastes_seq_new_(0))
#define cerastes_seq_of(T, ...) ((cerastes_seq(T))cerastes_seq_new_(1, __VA_ARGS__))
#define cerastes_seq_len(s) (cerastes_seq_len_((cerastes_seq_any_)(s)))
#define cerastes_seq_at(s, i) (*(__typeof__((s)(0)) const *)cerastes_seq_at_((cerastes_seq_any_)(s), (i)))
#define cerastes_seq_concat(a, b) ((__typeof__(a))cerastes_seq_op_(0, (a), (b)))
#define cerastes_seq_take(a, n) ((__typeof__(a))cerastes_seq_op_(1, (a), (n)))
#define cerastes_seq_drop(a, n) ((__typeof__(a))cerastes_seq_op_(2, (a), (n)))
#ifdef CERASTES_ATTRIBUTES_
#  define CERASTES_GHOST(...) [[cerastes::ghost(__VA_ARGS__)]]
#  define CERASTES_LEMMA [[cerastes::lemma]] inline
#else
#  define CERASTES_GHOST(...)
#  define CERASTES_LEMMA inline
#endif
