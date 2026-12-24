#include <cerastes.h>
#include <stdlib.h>
struct node { struct node *next; int v; };
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
struct node *gl;
struct holder { struct node *h; };
struct holder gh;
void walk(struct node *n) CERASTES_REQUIRES(nodes(n)) CERASTES_ENSURES(nodes(n)) { }
void deflink(int k, struct node *n = gl->next) CERASTES_REQUIRES(nodes(n)) CERASTES_ENSURES(nodes(n)) { (void)k; }
void defvar(int k, struct node *n = gl) CERASTES_REQUIRES(nodes(n)) CERASTES_ENSURES(nodes(n)) { (void)k; }
void defnull(int k, struct node *n = nullptr) CERASTES_REQUIRES(nodes(n)) CERASTES_ENSURES(nodes(n)) { (void)k; }
void defplace(int k, struct node **n = &gl) CERASTES_REQUIRES(nodes(*n)) CERASTES_ENSURES(nodes(*n)) { (void)k; }
void defplace2(int k, struct node **n = &gh.h) CERASTES_REQUIRES(nodes(*n)) CERASTES_ENSURES(nodes(*n)) { (void)k; }
void defplace3(int k, struct node **n = &gl->next) CERASTES_REQUIRES(nodes(*n)) CERASTES_ENSURES(nodes(*n)) { (void)k; }
void t1() { deflink(1); }
void t2() { defvar(1); }
void t3() { defnull(1); }
void t4() { defplace(1); }
void t5() { defplace2(1); }
void t6() { defplace3(1); }
