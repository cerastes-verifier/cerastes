/* The other file: one structure without a tag whose last member is a flexible array member. */
typedef struct { int v; int a[]; } C;
C* where(void);
C* get(void) { return where(); }
