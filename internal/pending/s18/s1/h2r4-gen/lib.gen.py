import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'g'); os.system(f'rm -rf {P}/lb; mkdir -p {P}/lb')
L=[('stdlib.h','int abs(int x);'),('stdlib.h','void *malloc(size_t n);'),('stdlib.h','void free(void *p);'),('stdlib.h','void exit(int c);'),('stdlib.h','_Noreturn void exit(int c);'),('stdlib.h','_Noreturn void abort(void);'),('stdlib.h','int atoi(const char *s);'),('stdlib.h','void *calloc(size_t n, size_t m);'),('stdlib.h','void *realloc(void *p, size_t n);'),('stdlib.h','void qsort(void *b, size_t n, size_t s, int (*c)(const void *, const void *));'),('stdlib.h','char *getenv(const char *n);'),('stdlib.h','long strtol(const char *s, char **e, int b);'),('stdlib.h','int rand(void);'),
('string.h','size_t strlen(const char *s);'),('string.h','void *memcpy(void *d, const void *s, size_t n);'),('string.h','void *memcpy(void *restrict d, const void *restrict s, size_t n);'),('string.h','int strcmp(const char *a, const char *b);'),('string.h','char *strcpy(char *d, const char *s);'),('string.h','void *memset(void *d, int c, size_t n);'),('string.h','char *strchr(const char *s, int c);'),('string.h','char *strdup(const char *s);'),('string.h','void *memmove(void *d, const void *s, size_t n);'),
('stdio.h','int puts(const char *s);'),('stdio.h','int printf(const char *f, ...);'),('stdio.h','int fclose(FILE *f);'),('stdio.h','extern FILE *stderr;'),('stdio.h','int putchar(int c);'),('stdio.h','int vprintf(const char *f, va_list a);'),
('ctype.h','int isdigit(int c);'),('ctype.h','int toupper(int c);'),('math.h','double sqrt(double x);'),('math.h','double fabs(double x);'),('time.h','time_t time(time_t *t);'),('time.h','clock_t clock(void);'),('time.h','struct tm *localtime(const time_t *t);'),
('errno.h','extern int errno;'),('signal.h','void (*signal(int s, void (*h)(int)))(int);'),('unistd.h','int close(int fd);'),('unistd.h','unsigned int sleep(unsigned int s);'),('unistd.h','ssize_t read(int fd, void *b, size_t n);'),('unistd.h','pid_t getpid(void);'),('unistd.h','extern char **environ;'),('unistd.h','void _exit(int s);'),
('sys/resource.h','int getrlimit(int r, struct rlimit *l);'),('sys/resource.h','int getrusage(int w, struct rusage *u);'),('sys/resource.h','int setpriority(int w, id_t i, int p);'),('sys/socket.h','int socket(int d, int t, int p);'),('sys/socket.h','int bind(int f, const struct sockaddr *a, socklen_t l);'),('sys/socket.h','int accept(int f, struct sockaddr *a, socklen_t *l);'),('sys/stat.h','int stat(const char *p, struct stat *b);'),('sys/wait.h','pid_t wait(int *s);'),('sys/wait.h','int waitid(int t, id_t i, siginfo_t *s, int o);'),('pthread.h','int pthread_mutex_lock(pthread_mutex_t *m);'),('pthread.h','int pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*f)(void *), void *x);'),('setjmp.h','int setjmp(jmp_buf e);'),('sys/ptrace.h','long ptrace(int r, ...);'),('sys/time.h','int gettimeofday(struct timeval *t, void *z);'),('sys/time.h','int setitimer(int w, const struct itimerval *n, struct itimerval *o);'),('wchar.h','size_t wcslen(const wchar_t *s);'),('locale.h','char *setlocale(int c, const char *l);'),('getopt.h','extern int optind;'),('unistd.h','extern char *optarg;'),('fcntl.h','int open(const char *p, int f, ...);'),('netdb.h','extern int h_errno;'),('inttypes.h','intmax_t imaxabs(intmax_t v);'),('poll.h','int poll(struct pollfd *f, nfds_t n, int t);'),('dirent.h','struct dirent *readdir(DIR *d);'),('search.h','void *tsearch(const void *k, void **r, int (*c)(const void *, const void *));')]
n=0
for i,(h,d) in enumerate(L):
    nm=d.split('(')[0].split()[-1].strip('*;') if '(*' not in d else f'x'
    for form in ('hdr','hdr0','src','nohdr'):
        for g in ('','G'):
            if g and form in('nohdr',): continue
            p=f'{P}/lb/{i:02d}-{nm}-{form}{g}'; os.makedirs(p)
            gs='#define _GNU_SOURCE 1\n' if g else ''
            if form=='hdr': H=gs+f'#include <{h}>\n{d}\nint use(int k);\n'; C='#include "h.h"\nint use(int k) { return k; }\n'
            elif form=='hdr0':
                if any(t in d for t in ('size_t','_t ','FILE','va_list','DIR','jmp_buf','_t)','_t *')): os.rmdir(p); continue
                H=gs+f'{d}\nint use(int k);\n'; C=f'#include "h.h"\n#include <{h}>\nint use(int k) {{ return k; }}\n'
            elif form=='src': H='int use(int k);\n'; C=f'#include "h.h"\n{gs}#include <{h}>\n{d}\nint use(int k) {{ return k; }}\n'
            else: H='int use(int k);\n'; C=f'{gs}#include <{h}>\n{d}\nint use(int k) {{ return k; }}\n'
            open(p+'/h.h','w').write(H); open(p+'/a.c','w').write(C); n+=1
print(n)
