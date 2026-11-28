/* Linux counterpart of runtime/pvf.c for the fixed original i386 game.
   All addresses were checked against that ELF's instructions and original
   functions. This changes execution memory only; remove LD_PRELOAD to revert. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#if !defined(__linux__) || !defined(__i386__)
#error This module requires Linux i386
#endif

static const char game_hash[] = "da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979";
static unsigned absent, creatures;
static const char *selected_encoding;

static void fail(const char *reason) {
    fprintf(stderr, "pvf script compatibility failed: %s\n", reason);
    fflush(stderr);
    _exit(126);
}

/* SHA-256 (FIPS 180-4), so the old game libc needs no additional library. */
static uint32_t rotate(uint32_t value, unsigned bits) {
    return (value >> bits) | (value << (32 - bits));
}

static void sha_block(uint32_t *state, const unsigned char *block) {
    static const uint32_t constants[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
    };
    uint32_t words[64];
    for (unsigned i = 0; i < 16; ++i)
        words[i] = (uint32_t)block[4*i] << 24 | (uint32_t)block[4*i+1] << 16 |
                   (uint32_t)block[4*i+2] << 8 | block[4*i+3];
    for (unsigned i = 16; i < 64; ++i) {
        uint32_t a = words[i-15], b = words[i-2];
        words[i] = words[i-16] + (rotate(a,7) ^ rotate(a,18) ^ (a >> 3)) + words[i-7] +
                   (rotate(b,17) ^ rotate(b,19) ^ (b >> 10));
    }
    uint32_t a=state[0], b=state[1], c=state[2], d=state[3];
    uint32_t e=state[4], f=state[5], g=state[6], h=state[7];
    for (unsigned i = 0; i < 64; ++i) {
        uint32_t first = h + (rotate(e,6) ^ rotate(e,11) ^ rotate(e,25)) +
                         ((e & f) ^ (~e & g)) + constants[i] + words[i];
        uint32_t second = (rotate(a,2) ^ rotate(a,13) ^ rotate(a,22)) +
                          ((a & b) ^ (a & c) ^ (b & c));
        h=g; g=f; f=e; e=d+first; d=c; c=b; b=a; a=first+second;
    }
    state[0]+=a; state[1]+=b; state[2]+=c; state[3]+=d;
    state[4]+=e; state[5]+=f; state[6]+=g; state[7]+=h;
}

static void executable_hash(char output[65]) {
    FILE *file = fopen("/proc/self/exe", "rb");
    if (!file) fail("cannot open running ELF");
    uint32_t state[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                         0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    unsigned char block[64];
    uint64_t length = 0;
    size_t count;
    while ((count = fread(block, 1, sizeof(block), file)) == sizeof(block)) {
        sha_block(state, block);
        length += count;
    }
    if (ferror(file)) fail("cannot read running ELF");
    if (fclose(file)) fail("cannot close running ELF");
    length = (length + count) * 8;
    block[count++] = 0x80;
    if (count > 56) {
        memset(block + count, 0, sizeof(block) - count);
        sha_block(state, block);
        count = 0;
    }
    memset(block + count, 0, 56 - count);
    for (unsigned i = 0; i < 8; ++i) block[63-i] = (unsigned char)(length >> (8*i));
    sha_block(state, block);
    for (unsigned i = 0; i < 8; ++i) snprintf(output + 8*i, 9, "%08x", state[i]);
}

__attribute__((used,noinline,force_align_arg_pointer)) static void missing(uint32_t *frame) {
    int layer = (int)frame[5];
    unsigned job = frame[8], type = frame[9];
    const char *key = *(const char **)(uintptr_t)frame[4];
    fprintf(stderr, "pvf visual layout absent key=%.256s layer=%d job=%u type=%u\n", key, layer, job, type);
    if (layer <= 0 || job > 11 || type > 2)
        fail("missing layout required to supply layer or unsupported animation mode");
    ++absent;
}

__attribute__((used,noinline,force_align_arg_pointer)) static void creature(uint32_t *frame) {
    uint32_t *node = (uint32_t *)(uintptr_t)*(uint32_t *)((char *)frame - 0x64);
    int *parsed = (int *)((char *)frame - 0x6b8);
    if ((int)node[4] <= 0 || node[5] != *(uint32_t *)((char *)frame - 0x20))
        fail("creature list ID/path mismatch");
    if (*parsed != (int)node[4]) {
        fprintf(stderr, "pvf creature shared script list_id=%u reverse_lookup_id=%d; preserving authoritative list ID\n", node[4], *parsed);
        *parsed = (int)node[4];
        ++creatures;
    }
}

__attribute__((used,noinline,force_align_arg_pointer)) static void encoding(void) {
    uintptr_t assign = 0x08708720;
    __asm__("" : "+r"(assign)); /* A fixed guest CALL must stay absolute in a DSO. */
    ((void (*)(void *,const char *))assign)((void *)0x093febf8, selected_encoding);
    fprintf(stderr, "pvf script encoding source=explicit encoding=%s; original string assignment and conversion retained\n", selected_encoding);
}

__attribute__((naked)) static void result_thunk(void) {
    __asm__(
        "pushfl\n push %edx\n mov 8(%ebp),%edx\n add $4,%edx\n"
        "cmp %edx,-0x44(%ebp)\n jne 1f\n"
        "pushal\n push %ebp\n call missing\n add $4,%esp\n popal\n xor %eax,%eax\n"
        "1: pop %edx\n popfl\n mov %eax,-0x20(%ebp)\n lea -0x40(%ebp),%eax\n"
        "push $0x089c1d37\n ret\n");
}

__attribute__((naked)) static void actions_thunk(void) {
    __asm__(
        "pushfl\n cmpl $0,-0x20(%ebp)\n je 1f\n popfl\n"
        "mov 0x18(%ebp),%eax\n mov %eax,(%esp)\n push $0x089c1e86\n ret\n"
        "1: popfl\n mov 0xc(%ebp),%eax\n add $0x5c,%eax\n mov %eax,(%esp)\n"
        "movl $0x08e15e80,4(%esp)\n mov $0x08708720,%eax\n call *%eax\n"
        "push $0x089c2826\n ret\n");
}

__attribute__((naked)) static void creature_thunk(void) {
    __asm__(
        "pushfl\n pushal\n push %ebp\n call creature\n add $4,%esp\n popal\n popfl\n"
        "push $0x0861cbb4\n ret\n");
}

__attribute__((naked)) static void encoding_thunk(void) {
    __asm__(
        "pushfl\n pushal\n call encoding\n popal\n popfl\n"
        "mov -0x10(%ebp),%eax\n mov %eax,%edx\n push $0x088bb556\n ret\n");
}

struct site {
    uintptr_t address;
    const unsigned char *before;
    unsigned count;
    void (*thunk)(void);
    unsigned char opcode;
};

__attribute__((constructor)) static void install(void) {
    char actual[65];
    executable_hash(actual);
    if (strcmp(actual, game_hash)) {
        fprintf(stderr, "pvf running ELF sha256=%s expected=%s\n", actual, game_hash);
        fail("unsupported running ELF SHA-256");
    }
    selected_encoding = getenv("DNF_NATIVE_SCRIPT_ENCODING");
    if (!selected_encoding || (strcmp(selected_encoding, "GBK") && strcmp(selected_encoding, "BIG5")))
        fail("DNF_NATIVE_SCRIPT_ENCODING must explicitly select GBK or BIG5");
    struct site sites[] = {
        {0x089c1d31,(const unsigned char *)"\x89\x45\xe0\x8d\x45\xc0",6,result_thunk,0xe9},
        {0x089c1e80,(const unsigned char *)"\x8b\x45\x18\x89\x04\x24",6,actions_thunk,0xe9},
        {0x0833ccdf,(const unsigned char *)"\xe8\xd0\xfe\x2d\x00",5,creature_thunk,0xe8},
        {0x088bb551,(const unsigned char *)"\x8b\x45\xf0\x89\xc2",5,encoding_thunk,0xe9}
    };
    for (unsigned i = 0; i < sizeof(sites)/sizeof(*sites); ++i) {
        if (memcmp((void *)sites[i].address, sites[i].before, sites[i].count)) {
            fprintf(stderr, "pvf original instruction mismatch pc=%08lx\n", (unsigned long)sites[i].address);
            fail("PVF correction original addresses/bytes differ");
        }
    }
    if (memcmp((void *)0x089c2826,"\x8d\x65\xf4\x83\xc4\x00\x5b\x5e\x5f\x5d\xc3",11) ||
        memcmp((void *)0x08708720,"\x55\x89\xe5\x53\x83\xec\x14",7) || *(char *)0x08e15e80)
        fail("PVF correction cleanup/assignment original bytes differ");
    long page_size = sysconf(_SC_PAGESIZE);
    if (page_size <= 0) fail("cannot determine page size");
    /* The fixed ELF has RX text segments. Acquire all pages before writing;
       failure exits before original main and discards all private changes. */
    for (unsigned i = 0; i < sizeof(sites)/sizeof(*sites); ++i) {
        uintptr_t page = sites[i].address / (uintptr_t)page_size * (uintptr_t)page_size;
        if (mprotect((void *)page, (size_t)page_size, PROT_READ|PROT_WRITE|PROT_EXEC)) {
            fprintf(stderr, "pvf text protection failed errno=%d\n", errno);
            fail("cannot make PVF correction writable");
        }
    }
    for (unsigned i = 0; i < sizeof(sites)/sizeof(*sites); ++i) {
        struct site *s = sites + i;
        unsigned char replacement[6] = {s->opcode,0,0,0,0,0x90};
        uint32_t distance = (uintptr_t)s->thunk - s->address - 5;
        memcpy(replacement + 1, &distance, 4);
        memcpy((void *)s->address, replacement, s->count);
        fprintf(stderr, "pvf script correction sha256=%s pc=0x%lx original=", game_hash, (unsigned long)s->address);
        for (unsigned j = 0; j < s->count; ++j) fprintf(stderr, "%02x", s->before[j]);
        fputs(" replacement=", stderr);
        for (unsigned j = 0; j < s->count; ++j) fprintf(stderr, "%02x", replacement[j]);
        fputs(" scope=execution-memory restore=process-exit-or-remove-preload\n", stderr);
    }
    for (unsigned i = 0; i < sizeof(sites)/sizeof(*sites); ++i) {
        uintptr_t page = sites[i].address / (uintptr_t)page_size * (uintptr_t)page_size;
        if (mprotect((void *)page, (size_t)page_size, PROT_READ|PROT_EXEC))
            fail("cannot restore PVF correction text protection");
    }
}

__attribute__((destructor)) static void finish(void) {
    fprintf(stderr, "pvf script correction summary absent=%u creature=%u\n", absent, creatures);
}
