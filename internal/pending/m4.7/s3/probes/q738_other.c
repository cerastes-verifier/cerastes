/* The other file: two tagless types of other member names, one returned as the other through void* (no cast). */
typedef struct { int v; int x; } C1;
typedef struct { int v; int y; } C2;
C1* where(void);
C2* get(void) { void* p = where(); return p; }
