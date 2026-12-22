/* The other file: one structure without a tag; C (6.2.7p1) calls it compatible with both A and B of this_tagless.c. */
typedef struct { int v; } C;
C* where(void);
C* get(void) { return where(); }
