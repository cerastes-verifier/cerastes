#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int sink(int x) { return x; }
#define PAIR(x) CERASTES_FOLD(cerastes_owns_block(x)); CERASTES_UNFOLD(cerastes_owns_block(x));
int w_then(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (k) { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_then(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_else(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (k) { v = 1; } else { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_else(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_elif(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (k) { v = 1; } else if (k == 3) { v = 2; } else { { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); } }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_elif(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_block(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  { { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); } }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_block(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT(0 <= i && i <= 3)
  while (i < 3) { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); i = i + 1; }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_for(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT(0 <= i && i <= 3)
  for (i = 0; i < 3; i = i + 1) { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_for(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_once(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  do { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); } while (0);
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_once(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_switch(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  switch (k) { case 1: CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); break; default: break; }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_switch(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_switch2(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  switch (k) { case 1: { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); } break; default: v = 1; }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_switch2(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_nested_switch(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  switch (k) { case 1: switch (have) { case 2: CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); break; default: break; } break; default: break; }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_nested_switch(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_after_return(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  return v;
}
int z_w_after_return(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_goto(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  if (k) { goto out; }
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
out:
  return v;
}
int z_w_goto(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_goto_dead(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  goto out;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
out:
  return v;
}
int z_w_goto_dead(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_label(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  if (k) { goto out; }
out:
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  return v;
}
int z_w_label(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_macro(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  if (n->value > 0) { PAIR(n) }
  return v;
}
int z_w_macro(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_behind(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(n));
  return v;
}
int z_w_behind(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_fold_only(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = n->value;
  CERASTES_FOLD(cerastes_owns_block(n));
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_fold_only(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_unfold_only(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n));
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_unfold_only(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_if_no_brace(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (k)
    CERASTES_UNFOLD(cerastes_owns_block(n));
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_if_no_brace(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_dead_if(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (0) { CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_dead_if(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_dead_switch(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  switch (k) { default: break; CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n)); }
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_w_dead_switch(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int n_none(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int z_n_none(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int n_none_sw(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  switch (have && n->next != NULL && n->next->value > 0) { case 1: v = 1; break; default: break; }
  return v;
}
int z_n_none_sw(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int n_none_if(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (have && n->next != NULL && n->next->value > 0) { have = 0; v = 1; }
  return v;
}
int z_n_none_if(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_sw_head(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  switch (have && n->next != NULL && n->next->value > 0) { case 1: have = 0; v = 1; break; default: break; }
  return v;
}
int z_w_sw_head(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_sw_in_sw(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  switch (k) { case 1: switch (have && n->next != NULL && n->next->value > 0) { case 1: have = 0; v = 1; break; default: break; } break; case 2: case 3: v = have && n->next != NULL && n->next->value > 0; case 4: if (have && n->next != NULL && n->next->value > 0) { have = 0; } break; default: v = have ? (n->next != NULL ? n->next->value : 0) : 0; }
  return v;
}
int z_w_sw_in_sw(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_sw_in_sw_first(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  switch (k) { case 1: case 2: case 3: switch ((have && n->next != NULL) ? n->next->value : 0) { case 1: k = 0; break; case 0: v = 1; } k = 4; }
  return v;
}
int z_w_sw_in_sw_first(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_sw_decl(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  switch (k) { int t; case 1: t = have && n->next != NULL && n->next->value > 0; v = t; v = t && n->next != NULL && n->next->value > 3; break; default: { int u = 1; int w = u && n->next != NULL && n->next->value > 0; v = w; } }
  return v;
}
int z_w_sw_decl(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_sw_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT(0 <= i && i <= 3)
  while (i < 3) { switch (k) { case 1: switch (have && n->next != NULL && n->next->value > 0) { case 1: have = 0; break; default: break; } break; case 2: i = i + 1; continue; default: v = have && n->next != NULL && n->next->value > 0; } i = i + 1; }
  return v;
}
int z_w_sw_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_sw_return(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  switch (k) { case 1: return have && n->next != NULL && n->next->value > 0; case 2: sink(have && n->next != NULL && n->next->value > 0); break; default: CERASTES_CHECK(!(have && n->next != NULL) || n->next->value > -2147483647 - 1 || true); }
  return v;
}
int z_w_sw_return(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int w_sw_goto(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
  switch (k) { case 1: if (have && n->next != NULL && n->next->value > 0) goto done; break; default: v = 3; }
done:
  v = v + (have && n->next != NULL && n->next->value > 0);
  return v;
}
int z_w_sw_goto(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
