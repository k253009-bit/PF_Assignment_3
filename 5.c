#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define INITIAL_CAPACITY 4

static void memErrorExit(const char *msg) {
    fprintf(stderr, "Memory error: %s. errno=%d\n", msg, errno);
    exit(EXIT_FAILURE);
}

static void *xmalloc(size_t s) {
    void *p = malloc(s);
    if (!p && s != 0) memErrorExit("malloc failed");
    return p;
}

static void *xrealloc(void *p, size_t s) {
    void *q = realloc(p, s);
    if (!q && s != 0) memErrorExit("realloc failed");
    return q;
}

static char *readLine(FILE *f) {
    size_t cap = 128;
    size_t len = 0;
    char *buf = (char*) xmalloc(cap);
    int c;

    while (1) {
        c = fgetc(f);
        if (c == EOF) {
            if (len == 0) {
                free(buf);
                return NULL;
            }
            break;
        }
        if (c == '\r') continue;
        if (c == '\n') break;

        if (len + 1 >= cap) {
            cap *= 2;
            buf = (char*) xrealloc(buf, cap);
        }
        buf[len++] = (char)c;
    }

    buf[len] = '\0';
    buf = (char*) xrealloc(buf, len + 1);
    return buf;
}

struct Buffer {
    char **lines;
    size_t size;
    size_t capacity;
};

static void initBuffer(struct Buffer *b) {
    b->capacity = INITIAL_CAPACITY;
    b->size = 0;
    b->lines = (char**) xmalloc(sizeof(char*) * b->capacity);
}

static void freeAll(struct Buffer *b) {
    if (b->lines) {
        size_t i;
        for (i = 0; i < b->size; ++i) {
            free(b->lines[i]);
        }
        free(b->lines);
    }
    b->lines = NULL;
    b->size = 0;
    b->capacity = 0;
}

static void ensureCapacity(struct Buffer *b, size_t minCap) {
    if (b->capacity >= minCap) return;
    size_t newCap = b->capacity;
    while (newCap < minCap) newCap *= 2;
    b->lines = (char**) xrealloc(b->lines, sizeof(char*) * newCap);
    b->capacity = newCap;
}

static void shrinkToFit(struct Buffer *b) {
    if (b->size == b->capacity) return;
    if (b->size == 0) {
        free(b->lines);
        b->lines = (char**) xmalloc(sizeof(char*) * INITIAL_CAPACITY);
        b->capacity = INITIAL_CAPACITY;
        return;
    }
    b->lines = (char**) xrealloc(b->lines, sizeof(char*) * b->size);
    b->capacity = b->size;
}

static void insertLine(struct Buffer *b, size_t index, char *text) {
    if (index > b->size) index = b->size;
    ensureCapacity(b, b->size + 1);
    if (index < b->size) {
        memmove(&b->lines[index + 1], &b->lines[index], sizeof(char*) * (b->size - index));
    }
    b->lines[index] = text;
    b->size++;
}

static int deleteLine(struct Buffer *b, size_t index) {
    if (index >= b->size) return -1;
    free(b->lines[index]);
    if (index < b->size - 1) {
        memmove(&b->lines[index], &b->lines[index + 1], sizeof(char*) * (b->size - index - 1));
    }
    b->size--;
    return 0;
}

static void printAllLines(const struct Buffer *b) {
    size_t i;
    for (i = 0; i < b->size; ++i) {
        printf("%zu: %s\n", i + 1, b->lines[i]);
    }
}

static int saveToFile(const struct Buffer *b, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("fopen");
        return -1;
    }
    size_t i;
    for (i = 0; i < b->size; ++i) {
        if (fprintf(f, "%s\n", b->lines[i]) < 0) {
            perror("fprintf");
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

static int loadFromFile(struct Buffer *b, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("fopen");
        return -1;
    }
    {
        size_t i;
        for (i = 0; i < b->size; ++i) free(b->lines[i]);
        b->size = 0;
    }
    char *ln;
    while ((ln = readLine(f)) != NULL) {
        ensureCapacity(b, b->size + 1);
        b->lines[b->size++] = ln;
    }
    fclose(f);
    return 0;
}

static char *strdup_exact(const char *s) {
    size_t len = strlen(s);
    char *p = (char*) xmalloc(len + 1);
    memcpy(p, s, len + 1);
    return p;
}

static void interactiveLoop(struct Buffer *b) {
    for (;;) {
        printf("\nCommands:\n");
        printf("  i <pos>\n");
        printf("  d <pos>\n");
        printf("  p\n");
        printf("  s <filename>\n");
        printf("  l <filename>\n");
        printf("  r\n");
        printf("  q\n");
        printf("Enter command: ");

        char cmd;
        if (scanf(" %c", &cmd) != 1) break;

        if (cmd == 'i') {
            int pos;
            if (scanf("%d", &pos) != 1) continue;
            int c = getchar();
            (void)c;
            printf("Enter text line:\n");
            char *line = readLine(stdin);
            if (!line) line = strdup_exact("");
            size_t idx = (pos <= 0) ? 0 : (size_t)(pos - 1);
            if (idx > b->size) idx = b->size;
            insertLine(b, idx, line);
            printf("Inserted at %zu\n", idx + 1);
        }
        else if (cmd == 'd') {
            int pos;
            if (scanf("%d", &pos) != 1) continue;
            size_t idx = (pos <= 0) ? 0 : (size_t)(pos - 1);
            if (deleteLine(b, idx) == 0) printf("Deleted %d\n", pos);
            else printf("Invalid %d\n", pos);
        }
        else if (cmd == 'p') {
            printAllLines(b);
        }
        else if (cmd == 's') {
            char fname[512];
            if (scanf("%511s", fname) != 1) continue;
            if (saveToFile(b, fname) == 0) printf("Saved\n");
        }
        else if (cmd == 'l') {
            char fname[512];
            if (scanf("%511s", fname) != 1) continue;
            if (loadFromFile(b, fname) == 0) printf("Loaded\n");
        }
        else if (cmd == 'r') {
            shrinkToFit(b);
            printf("Shrink done: capacity=%zu size=%zu\n", b->capacity, b->size);
        }
        else if (cmd == 'q') {
            int c2 = getchar();
            (void)c2;
            break;
        }
        else {
            int c2 = getchar();
            (void)c2;
        }
    }
}

int main(void) {
    struct Buffer buf;
    initBuffer(&buf);

    printf("Minimal Line-Based Text Editor\n");

    interactiveLoop(&buf);

    freeAll(&buf);
    return 0;
}

