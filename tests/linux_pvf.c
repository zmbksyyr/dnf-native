/* Original-ELF semantic fixture for the Linux PVF module, never shipped. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <elf.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#define CHECK(v) do { if (!(v)) { fprintf(stderr,"PVF_LINUX_FIXTURE failed line=%d\n",__LINE__); exit(112); } } while(0)
static uintptr_t address(uintptr_t value) { __asm__("" : "+r"(value)); return value; }

int mprotect(void *start, size_t size, int protection) {
    static unsigned calls;
    int (*original)(void *,size_t,int) = dlsym(RTLD_NEXT, "mprotect");
    CHECK(original);
    const char *denied = getenv("DNF_NATIVE_PVF_TEST_DENY_PROTECT");
    if (denied && ++calls == strtoul(denied, NULL, 10)) {
        fputs("PVF_LINUX_FIXTURE denied mprotect\n", stderr);
        errno = EACCES;
        return -1;
    }
    return original(start, size, protection);
}

__attribute__((constructor)) static void poison_instruction(void) {
    if (getenv("DNF_NATIVE_PVF_TEST_BAD_BYTES")) {
        CHECK(!mprotect((void *)0x089c1000, 4096, PROT_READ|PROT_WRITE|PROT_EXEC));
        *(volatile unsigned char *)0x089c1d31 = 0x90;
        CHECK(!mprotect((void *)0x089c1000, 4096, PROT_READ|PROT_EXEC));
        fputs("PVF_LINUX_FIXTURE changed execution-memory instruction\n", stderr);
    }
}
static uintptr_t symbol(const char *name) {
    static unsigned char *image;
    if(!image) {
        FILE *f=fopen("/proc/self/exe","rb"); CHECK(f);
        CHECK(!fseek(f,0,SEEK_END)); long n=ftell(f); CHECK(n>0);
        CHECK(!fseek(f,0,SEEK_SET)); image=malloc((size_t)n); CHECK(image);
        CHECK(fread(image,1,(size_t)n,f)==(size_t)n); fclose(f);
    }
    const Elf32_Ehdr *e=(const Elf32_Ehdr *)image;
    const Elf32_Shdr *sections=(const Elf32_Shdr *)(image+e->e_shoff);
    for(unsigned i=0;i<e->e_shnum;i++) if(sections[i].sh_type==SHT_SYMTAB) {
        const Elf32_Sym *symbols=(const Elf32_Sym *)(image+sections[i].sh_offset);
        const char *names=(const char *)(image+sections[sections[i].sh_link].sh_offset);
        for(unsigned j=0;j<sections[i].sh_size/sizeof(*symbols);j++)
            if(!strcmp(names+symbols[j].st_name,name)) return symbols[j].st_value;
    }
    fprintf(stderr,"PVF_LINUX_FIXTURE missing symbol=%s\n",name); exit(112);
}
static void string_init(uint32_t *value, const char *text) {
    unsigned char allocator = 0;
    ((void (*)(void *, const char *, void *))symbol("_ZNSsC1EPKcRKSaIcE"))(value, text, &allocator);
}

static void string_set(uint32_t *value, const char *text) {
    ((void (*)(void *, const char *))address(0x08708720))(value, text);
}

static void string_free(uint32_t *value) {
    ((void (*)(void *))symbol("_ZNSsD1Ev"))(value);
}

static unsigned actions(const unsigned char *entry) {
    unsigned count = 0;
    for (unsigned offset = 4; offset < 0x60; offset += 4)
        if (**(char *const *)(entry + offset)) ++count;
    return count;
}

static void check_entry(const unsigned char *entry, int layer, const char *path, int visual) {
    CHECK(*(const int *)entry == layer);
    CHECK(!strcmp(*(char *const *)(entry + 0x60), path));
    CHECK((actions(entry) != 0) == visual);
    if (!visual) {
        CHECK(*(const uint32_t *)(entry + 0x64) == *(const uint32_t *)(entry + 0x68));
        CHECK(*(const uint32_t *)(entry + 0x70) == *(const uint32_t *)(entry + 0x74));
    }
}

static void set_layout(void *map, void *ani, uint32_t *key, int layer, uint32_t *path,
                       void *equipment, unsigned job, unsigned type) {
    ((void (*)(void *, void *, void *, int, void *, void *, unsigned, unsigned))address(0x089c1cb9))
        (map, ani, key, layer, path, equipment, job, type);
}

static const unsigned char *find_template(void *map, const char *key) {
    /* Read the original libstdc++ tree, independently of the adapted setter. */
    uintptr_t node = *(uint32_t *)((unsigned char *)map + 8);
    while (node) {
        int comparison = strcmp(key, *(char **)(node + 16));
        if (!comparison) return (const unsigned char *)(node + 20);
        node = *(uint32_t *)(node + (comparison < 0 ? 8 : 12));
    }
    CHECK(0);
    return NULL;
}

static void layout_case(void *map, unsigned job, unsigned type) {
    unsigned char equipment[4096], ani[0x7c];
    uint32_t key, path;
    ((void (*)(void *))symbol("_ZN17STEquipmentScriptC1Ev"))(equipment);
    ((void (*)(void *))symbol("_ZN20STEquipmentAniScriptC1Ev"))(ani);
    string_init(&key, "equipment/character/swordman.lay");
    string_init(&path, "original_layer");
    unsigned char *info = ((void *(*)(void *, unsigned))address(0x0898efa8))(equipment, job);
    *(int *)(info + 0x0c) = 12; *(int *)(info + 0x10) = 3;
    *(int *)(info + 0x30) = 68; *(int *)(info + 0x34) = 1;
    if (type == 2) {
        uint32_t empty_group[3] = {0};
        ((void (*)(void *, void *))symbol("_ZNSt6vectorIS_I20STEquipmentAniScriptSaIS0_EESaIS2_EE9push_backEOS2_"))
            (info + 0x5c, empty_group);
    }
    set_layout(map, ani, &key, 101, &path, equipment, job, type);
    check_entry(ani, 101, "original_layer", 1);
    /* Unrelated names and case: no known PVF or character-name allowlist. */
    string_set(&key, "equipment/character/future_class.lay");
    string_set(&path, "future_a");
    set_layout(map, ani, &key, 202, &path, equipment, job, type);
    check_entry(ani, 202, "future_a", 0);
    string_set(&key, "Custom/Unrelated/SecondLayout.lay");
    string_set(&path, "future_b");
    set_layout(map, ani, &key, 303, &path, equipment, job, type);
    check_entry(ani, 303, "future_b", 0);
    string_set(&key, "equipment/character/swordman.lay");
    string_set(&path, "restored_layer");
    set_layout(map, ani, &key, 404, &path, equipment, job, type);
    check_entry(ani, 404, "restored_layer", 1);

    const uint32_t *vector = (const uint32_t *)(info + (type == 0 ? 0 : type == 1 ? 0x18 : 0x5c));
    if (type == 2) { CHECK(vector[1] - vector[0] == 12); vector = (const uint32_t *)(uintptr_t)vector[0]; }
    CHECK(vector[1] - vector[0] == 3 * 0x7c);
    const unsigned char *entries = (const unsigned char *)(uintptr_t)vector[0];
    check_entry(entries, 101, "original_layer", 1);
    check_entry(entries + 0x7c, 202, "future_a", 0);
    check_entry(entries + 2 * 0x7c, 303, "future_b", 0);
    CHECK(*(int *)(info + 0x0c) == 12 && *(int *)(info + 0x10) == 3);
    CHECK(*(int *)(info + 0x30) == 68 && *(int *)(info + 0x34) == 1);
    string_free(&key); string_free(&path);
    ((void (*)(void *))symbol("_ZN20STEquipmentAniScriptD1Ev"))(ani);
    ((void (*)(void *))symbol("_ZN17STEquipmentScriptD1Ev"))(equipment);
    printf("PVF_TEMPLATE mixed job=%u type=%u layers=3 metadata=preserved\n", job, type);
}

static int fixture_main(int argc, char **argv, char **environment) {
    (void)environment;
    CHECK(argc == 3);
    ((void (*)(void))symbol("_ZN8CodePage12initCodePageEv"))();
    int error = -1;
    CHECK(((int (*)(const char *, int, const char *, int *))symbol("_Z14InitRDARScriptPKcbS0_Pi"))
          (".", 1, argv[1], &error) && !error);
    if (!strncmp(argv[2], "encoding-", 9)) {
        const char *encoding = ((const char *(*)(void))symbol("_ZN8CodePage6scriptEv"))();
        CHECK(!strcmp(encoding, argv[2] + 9));
        printf("PVF_ENCODING original-loader script=%s\n", encoding);
        return 42;
    }
    ((void (*)(void))symbol("_Z25InitMapEquipmentAniScriptv"))();
    void *map = *(void **)symbol("g_mapEquipmentAniScript");
    if (!strcmp(argv[2], "mixed")) {
        for (unsigned job = 0; job <= 11; ++job)
            for (unsigned type = 0; type <= 2; ++type) layout_case(map, job, type);
        return 42;
    }
    unsigned char equipment[4096], ani[0x7c]; uint32_t key, path;
    ((void (*)(void *))symbol("_ZN17STEquipmentScriptC1Ev"))(equipment);
    ((void (*)(void *))symbol("_ZN20STEquipmentAniScriptC1Ev"))(ani);
    int present = !strcmp(argv[2], "present-default");
    string_init(&key, present ? "equipment/character/swordman.lay" : "equipment/unknown/missing.lay");
    string_init(&path, "test_layer");
    int layer = !strcmp(argv[2], "negative-layer") ? -1 : 0;
    unsigned job = !strcmp(argv[2], "invalid-job") ? 12 : 11;
    unsigned type = !strcmp(argv[2], "invalid-type") ? 3 : 0;
    if (job == 12 || type == 3) layer = 1;
    set_layout(map, ani, &key, layer, &path, equipment, job, type);
    CHECK(present); /* Missing required layer and unsupported modes must fail. */
    const unsigned char *definition = find_template(map, "equipment/character/swordman.lay");
    CHECK(*(int *)ani == *(const int *)definition && actions(ani));
    printf("PVF_TEMPLATE present-default layer=%d\n", *(int *)ani);
    string_free(&key); string_free(&path);
    ((void (*)(void *))symbol("_ZN20STEquipmentAniScriptD1Ev"))(ani);
    ((void (*)(void *))symbol("_ZN17STEquipmentScriptD1Ev"))(equipment);
    return 42;
}


typedef int (*start_fn)(int (*)(int,char **,char **),int,char **,void (*)(void),void (*)(void),void (*)(void),void *);
int __libc_start_main(int (*main_fn)(int,char **,char **),int argc,char **argv,
                     void (*init)(void),void (*fini)(void),void (*rtld_fini)(void),void *stack_end) {
    (void)main_fn;
    start_fn original=(start_fn)dlsym(RTLD_NEXT,"__libc_start_main");
    CHECK(original && getenv("DNF_PVF_PROBE_FIXTURE"));
    return original(fixture_main,argc,argv,init,fini,rtld_fini,stack_end);
}
