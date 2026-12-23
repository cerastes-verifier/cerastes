// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1: a `read` that calls `f->sops->size(f)`: `size_fn` gives the file and nothing behind its operation tables
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct size_ops;
struct file_operations;

struct file {
  const struct size_ops *sops;
  const struct file_operations *fops;
  long pos;
};

typedef long size_fn(struct file *f)
    CERASTES_REQUIRES(cerastes_reads(*f))
    CERASTES_ENSURES(cerastes_reads(*f));

struct size_ops {
  size_fn *size;
};

typedef long read_fn(struct file *f, long n)
    CERASTES_REQUIRES(cerastes_owns(*f) && n >= 0 && f->sops != NULL && cerastes_reads(*f->sops))
    CERASTES_ENSURES(cerastes_owns(*f) && f->sops == cerastes_old(f->sops) && cerastes_reads(*f->sops));

struct file_operations {
  read_fn *read;
};

static long my_size(struct file *f)
    CERASTES_REQUIRES(cerastes_reads(*f))
    CERASTES_ENSURES(cerastes_reads(*f))
{
  return f->pos;
}

static long my_read(struct file *f, long n)
    CERASTES_REQUIRES(cerastes_owns(*f) && n >= 0 && f->sops != NULL && cerastes_reads(*f->sops))
    CERASTES_ENSURES(cerastes_owns(*f) && f->sops == cerastes_old(f->sops) && cerastes_reads(*f->sops))
{
  if (f->sops->size != NULL) {
    return f->sops->size(f);
  }
  return n;
}

int main(void)
{
  struct size_ops so = {my_size};
  struct file_operations fo = {my_read};
  struct file f = {&so, &fo, 0};
  return fo.read(&f, 1) == 7 ? 1 : 0;
}
