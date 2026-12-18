#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAP 100

typedef struct Node {
    int id;
    struct Node *next;
} Node;

/* --- Contiguous Backend --- */
static int aq[CAP], aq_head = 0, aq_tail = -1;
static int as[CAP], as_top = -1;

static void aq_push(int v) {
    if (aq_tail + 1 >= CAP) { puts("Array Queue Overflow"); return; }
    aq[++aq_tail] = v;
}
static int aq_empty(void) { return aq_head > aq_tail; }
static int aq_pop(void) {
    if (aq_empty()) { puts("Array Queue Underflow"); return -1; }
    return aq[aq_head++];
}

static void as_push(int v) {
    if (as_top + 1 >= CAP) { puts("Array Stack Overflow"); return; }
    as[++as_top] = v;
}
static int as_empty(void) { return as_top < 0; }
static int as_pop(void) {
    if (as_empty()) { puts("Array Stack Underflow"); return -1; }
    return as[as_top--];
}

/* --- Linked Backend --- */
static Node *lq_head = NULL, *lq_tail = NULL;
static Node *ls_top = NULL;

static Node *make_node(int v) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) return NULL;
    n->id = v;
    n->next = NULL;
    return n;
}

static void lq_push(int v) {
    Node *n = make_node(v);
    if (!n) { puts("Linked Queue Overflow"); return; }
    if (!lq_tail) lq_head = lq_tail = n;
    else { lq_tail->next = n; lq_tail = n; }
}
static int lq_empty(void) { return lq_head == NULL; }
static int lq_pop(void) {
    if (lq_empty()) { puts("Linked Queue Underflow"); return -1; }
    Node *cur = lq_head;
    int v = cur->id;
    lq_head = cur->next;
    if (!lq_head) lq_tail = NULL;
    free(cur);
    return v;
}

static void ls_push(int v) {
    Node *n = make_node(v);
    if (!n) { puts("Linked Stack Overflow"); return; }
    n->next = ls_top;
    ls_top = n;
}
static int ls_empty(void) { return ls_top == NULL; }
static int ls_pop(void) {
    if (ls_empty()) { puts("Linked Stack Underflow"); return -1; }
    Node *cur = ls_top;
    int v = cur->id;
    ls_top = cur->next;
    free(cur);
    return v;
}

static void dump_array(const char *label, const int *buf, int start, int end, int step) {
    printf("%s:", label);
    if ((step > 0 && start > end) || (step < 0 && start < end)) {
        puts(" Empty");
        return;
    }
    for (int i = start; step > 0 ? i <= end : i >= end; i += step) {
        printf(" %d", buf[i]);
    }
    putchar('\n');
}

static void dump_list(const char *label, const Node *head) {
    printf("%s:", label);
    if (!head) { puts(" Empty"); return; }
    for (const Node *p = head; p; p = p->next) printf(" %d", p->id);
    putchar('\n');
}

int main(void) {
    int n, q, x;
    char cmd[20];
    if (scanf("%d %d", &n, &q) != 2) return 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        aq_push(x);
        lq_push(x);
    }

    int err_serve = 0, err_reopen = 0;
    for (int i = 0; i < q; i++) {
        scanf("%19s", cmd);
        if (strcmp(cmd, "ADD") == 0) {
            scanf("%d", &x);
            aq_push(x);
            lq_push(x);
        } else if (strcmp(cmd, "SERVE") == 0) {
            if (aq_empty()) err_serve++;
            else {
                int v = aq_pop();
                lq_pop();
                as_push(v);
                ls_push(v);
            }
        } else if (strcmp(cmd, "REOPEN") == 0) {
            if (as_empty()) err_reopen++;
            else {
                int v = as_pop();
                ls_pop();
                aq_push(v);
                lq_push(v);
            }
        }
    }

    for (int i = 0; i < err_serve; i++) puts("SERVE: NOT Possible");
    for (int i = 0; i < err_reopen; i++) puts("REOPEN: NOT Possible");

    dump_array("Array Queue", aq, aq_head, aq_tail, 1);
    dump_list("Linked Queue", lq_head);
    dump_array("Array Stack", as, as_top, 0, -1);
    dump_list("Linked Stack", ls_top);
    return 0;
}
