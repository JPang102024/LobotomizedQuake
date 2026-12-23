/* djrun -- run a 32-bit go32 v1 (DJGPP v1) DOS program natively on x86 Linux.
 * usage: djrun PROG.EXE args...
 * The program's code runs directly on the CPU inside LDT segments. Its "int 21h" instructions
 * fault, and the SIGSEGV handler below does the DOS call. Covers what CPP, CC1, AS, LD and
 * OBJCOPY from the Cygnus SH toolchain use.
 * build: gcc -m32 -O2 -static -fno-stack-protector -o djrun djrun.c   (needs gcc-multilib) */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <ucontext.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <asm/ldt.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#define ARENA 0x20000000u
#define ARENA_SIZE 0x08000000u
static int dbg;
static struct { u32 base, limit; int code, used; } L[512];
static u32 sbrk_top;
static int nsel = 1;
static u16 saved_gs;

static void setdesc(int i)
{
    struct user_desc d; memset(&d, 0, sizeof d);
    d.entry_number = i; d.base_addr = L[i].base; d.seg_32bit = 1; d.useable = 1;
    if (L[i].limit > 0xfffff) { d.limit = L[i].limit >> 12; d.limit_in_pages = 1; } else d.limit = L[i].limit;
    d.contents = L[i].code ? 2 : 0;
    if (syscall(SYS_modify_ldt, 1, &d, sizeof d)) { perror("ldt"); _exit(99); }
}
static int newsel(u32 base, u32 limit, int code)
{
    int i = nsel++; L[i].base = base; L[i].limit = limit; L[i].code = code; L[i].used = 1; setdesc(i);
    return i * 8 + 7;
}
static char *path(u32 lin)
{
    static char b[2][512]; static int k; char *o = b[k ^= 1], *s = (char *)lin;
    if (s[0] && s[1] == ':') s += 2;
    int i; for (i = 0; s[i] && i < 510; i++) o[i] = s[i] == '\\' ? '/' : s[i];
    o[i] = 0; return o;
}
/* text mode: hand the program a copy of the file without carriage returns */
static int strip_cr(int fd, u32 size)
{
    if (!size) return fd;
    char *m = mmap(0, size, PROT_READ, MAP_PRIVATE, fd, 0), *o; u32 i, k = 0; int t;
    if (m == MAP_FAILED || !memchr(m, 13, size)) { if (m != MAP_FAILED) munmap(m, size); return fd; }
    o = mmap(0, size, 3, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    for (i = 0; i < size; i++) if (m[i] != 13) o[k++] = m[i];
    t = memfd_create("text", 0); write(t, o, k); lseek(t, 0, SEEK_SET); munmap(o, size); munmap(m, size); close(fd); return t;
}
static u32 seglin(u32 sel) { return (sel & 4) ? L[sel >> 3].base : 0; }

static void handler(int sig, siginfo_t *si, void *uc)
{
    __asm__ volatile("movw %0,%%gs" : : "r"(saved_gs));
    greg_t *g = ((ucontext_t *)uc)->uc_mcontext.gregs;
    u32 lin = seglin(g[REG_CS]) + g[REG_EIP]; u8 *ip = (u8 *)lin;
#define EAX g[REG_EAX]
#define EBX g[REG_EBX]
#define ECX g[REG_ECX]
#define EDX g[REG_EDX]
#define LO(x) ((x) & 0xffff)
#define SETLO(x, v) ((x) = ((x) & 0xffff0000) | ((v) & 0xffff))
    int cf = 0;
    if (sig != SIGSEGV || (g[REG_CS] & 4) == 0 || ip[0] != 0xcd) {
        if ((g[REG_CS] & 4) && (ip[0] == 0xfb || ip[0] == 0xfa)) { g[REG_EIP]++; return; }     /* sti, cli */
        fprintf(stderr, "djrun: signal %d at %x:%x (%02x %02x %02x) addr %p\n", sig, g[REG_CS], g[REG_EIP], ip[0], ip[1], ip[2], si->si_addr);
        fprintf(stderr, "eax %x ebx %x ecx %x edx %x esi %x edi %x ebp %x esp %x\n", EAX, EBX, ECX, EDX, g[REG_ESI], g[REG_EDI], g[REG_EBP], g[REG_ESP]);
        fprintf(stderr, "ds %x es %x fs %x gs %x ss %x\n", g[REG_DS], g[REG_ES], g[REG_FS], g[REG_GS], g[REG_SS]);
        _exit(98);
    }
    g[REG_EIP] += 2;
    u32 ax = LO(EAX), ah = ax >> 8, bx = LO(EBX), cx = ECX; char *dsdx = (char *)(ARENA + EDX); int n = 0; struct stat st;
    if (dbg) fprintf(stderr, "[int %02x eax=%x ebx=%x ecx=%x edx=%x at %x]\n", ip[1], EAX, EBX, ECX, EDX, g[REG_EIP]);
    if (ip[1] == 0x21) switch (ah) {
    case 0x4c: _exit(ax & 255);
    case 0x30: EAX = 5; break;
    case 0x19: EAX = 2; break;
    case 0x47: { char w[512]; getcwd(w, sizeof w); strcpy((char *)ARENA + g[REG_ESI], w + 1); break; }
    case 0x2a: SETLO(ECX, 1996); SETLO(EDX, 9 << 8 | 4); break;         /* fixed clock: objects are reproducible */
    case 0x2c: SETLO(ECX, 12 << 8); SETLO(EDX, 0); break;
    case 0x4a: { u32 old = sbrk_top; sbrk_top += EBX; EAX = old; break; }
    case 0x3c: n = open(path((u32)dsdx), O_RDWR | O_CREAT | O_TRUNC, 0644); EAX = n; break;
    case 0x3d: n = open(path((u32)dsdx), (ax & 3) == 0 ? O_RDONLY : (ax & 3) == 1 ? O_WRONLY : O_RDWR);
        if (n >= 0 && !fstat(n, &st) && S_ISDIR(st.st_mode)) { close(n); n = -1; errno = EACCES; } EAX = n; break;
    case 0x3e: n = bx < 3 ? 0 : close(bx); break;
    case 0x3f: n = read(bx, dsdx, cx); EAX = n; break;
    case 0x40: n = write(bx, dsdx, cx); EAX = n; break;
    case 0x41: n = unlink(path((u32)dsdx)); break;
    case 0x42: n = lseek(bx, LO(ECX) << 16 | LO(EDX), ax & 255); if (n >= 0) { EAX = n & 0xffff; EDX = (u32)n >> 16; } break;
    case 0x44: n = fstat(bx, &st); if (!n) EDX = S_ISCHR(st.st_mode) ? 0x80d3 : 0x0002; break;
    case 0xff: switch (ax & 255) {      /* go32 "turbo assist" */
        case 0x01: n = open(path(ARENA + EBX), O_RDWR | O_CREAT | O_TRUNC, 0644); EAX = n; break;
        case 0x02: { int m = ECX, fl = m & 4 ? O_RDWR : m & 2 ? O_WRONLY : O_RDONLY;
            if (m & 0x100) fl |= O_CREAT; if (m & 0x200) fl |= O_TRUNC; if (m & 0x400) fl |= O_EXCL; if (m & 0x800) fl |= O_APPEND;
            n = open(path(ARENA + EBX), fl, 0644);
            if (n >= 0 && !fstat(n, &st) && S_ISDIR(st.st_mode)) { close(n); n = -1; errno = EACCES; }
            if (n >= 0 && fl == O_RDONLY && (m & 0x4000)) n = strip_cr(n, st.st_size);
            EAX = n; break; }
        case 0x03: case 0x06: n = (ax & 255) == 3 ? fstat(bx, &st) : stat(path(ARENA + EBX), &st);
            if (n == 0) { u16 *o = (u16 *)(ARENA + ECX); memset(o, 0, 36); o[1] = st.st_ino; o[2] = st.st_mode; o[3] = 1; *(u32 *)(o + 8) = st.st_size;
                *(u32 *)(o + 10) = *(u32 *)(o + 12) = *(u32 *)(o + 14) = st.st_mtime; *(u32 *)(o + 16) = 512; EAX = 0; } break;
        default: fprintf(stderr, "djrun: assist %x ebx=%x '%.40s' ecx=%x edx=%x\n", ax, EBX, EBX < ARENA_SIZE ? (char *)ARENA + EBX : "", ECX, EDX); n = -1; errno = ENOENT;
        } break;
    default: fprintf(stderr, "djrun: int21 eax=%x ebx=%x ecx=%x edx=%x\n", EAX, EBX, ECX, EDX);
    } else fprintf(stderr, "djrun: int %02x eax=%x\n", ip[1], EAX);
    if (n < 0) { EAX = errno; cf = 1; }
    if (cf) g[REG_EFL] |= 1; else g[REG_EFL] &= ~1;
}

int main(int argc, char **argv)
{
    static u8 alt[262144]; struct sigaction sa; stack_t ss = { .ss_sp = alt, .ss_size = sizeof alt };
    dbg = getenv("DJDEBUG") != 0;
    int fd = open(argv[1], O_RDONLY); struct stat st;
    if (fd < 0) { perror(argv[1]); return 97; }
    fstat(fd, &st); u8 *f = mmap(0, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0); close(fd);
    u32 off = *(u16 *)(f + 4) * 512; if (*(u16 *)(f + 2)) off += *(u16 *)(f + 2) - 512;
    u8 *c = f + off; if (*(u16 *)c != 0x14c) { fprintf(stderr, "not DJGPP COFF\n"); return 97; }
    if (mmap((void *)ARENA, ARENA_SIZE, 7, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED | MAP_NORESERVE, -1, 0) == MAP_FAILED) { perror("arena"); return 97; }
    u32 entry = *(u32 *)(c + 20 + 16), end = 0; int ns = *(u16 *)(c + 2), i;
    for (i = 0; i < ns; i++) {
        u8 *s = c + 20 + *(u16 *)(c + 16) + i * 40; u32 va = *(u32 *)(s + 12), sz = *(u32 *)(s + 16), p = *(u32 *)(s + 20), fl = *(u32 *)(s + 36);
        if (!(fl & 0xe0)) continue;
        if (p && !(fl & 0x80)) memcpy((void *)(ARENA + va), c + p, sz);
        if (va + sz > end) end = va + sz;
    }
    sbrk_top = (end + 7) & ~7u;
    u32 lim = ARENA_SIZE - 1; int cs = newsel(ARENA, lim, 1), ds = newsel(ARENA, lim, 0);
    /* argc, argv, envp at the top of the segment */
    u32 sp = ARENA_SIZE - 0x10000, *v = (u32 *)(ARENA + sp), str = ARENA_SIZE - 0x8000; int k = 0;
    v[0] = argc - 1; v[1] = sp + 64; v[2] = sp + 0x4000;
    for (i = 1; i < argc; i++) { strcpy((char *)ARENA + str, argv[i]); v[16 + k++] = str; str += strlen(argv[i]) + 1; }
    v[16 + k] = 0; v[0x1000] = 0;
    __asm__("movw %%gs,%0" : "=r"(saved_gs));
    sigaltstack(&ss, 0); memset(&sa, 0, sizeof sa); sa.sa_sigaction = handler; sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER;
    sigaction(SIGSEGV, &sa, 0); sigaction(SIGILL, &sa, 0); sigaction(SIGBUS, &sa, 0); sigaction(SIGFPE, &sa, 0); sigaction(SIGTRAP, &sa, 0);
    static u32 far[2]; far[0] = entry; far[1] = cs;
    __asm__ volatile("movl %0,%%ecx\n\tmovw %w1,%%ss\n\tmovl %2,%%esp\n\tpushl 4(%%ecx)\n\tpushl (%%ecx)\n\t"
        "movw %w1,%%ds\n\tmovw %w1,%%es\n\tmovw %w1,%%fs\n\tmovw %w1,%%gs\n\txorl %%edx,%%edx\n\txorl %%ebx,%%ebx\n\txorl %%ebp,%%ebp\n\tlret"
        : : "S"(far), "a"(ds), "D"(sp) : "ecx", "edx", "ebx", "memory");
    return 0;
}
