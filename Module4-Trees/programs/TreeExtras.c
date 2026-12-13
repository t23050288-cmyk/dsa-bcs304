#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *left, *right; };
struct node* newNode(int x) {
    struct node *n = (struct node*)malloc(sizeof(struct node));
    n->data = x; n->left = n->right = NULL; return n;
}

/* ---------- iterative inorder using a stack ---------- */
void iterInorder(struct node *node) {
    struct node *stack[50]; int top = -1;
    for (;;) {
        for (; node; node = node->left) stack[++top] = node;   /* push all left nodes */
        if (top == -1) break;                                   /* empty stack: done  */
        node = stack[top--];                                    /* pop                */
        printf("%d ", node->data);
        node = node->right;
    }
}

/* ---------- copy and equality ---------- */
struct node* copy(struct node *o) {
    struct node *t;
    if (!o) return NULL;
    t = newNode(o->data);
    t->left = copy(o->left); t->right = copy(o->right);
    return t;
}
int equal(struct node *a, struct node *b) {
    return (!a && !b) || (a && b && a->data == b->data && equal(a->left, b->left) && equal(a->right, b->right));
}

/* ---------- counting: nodes, leaves, height, null links ---------- */
int count(struct node *r)  { return r ? 1 + count(r->left) + count(r->right) : 0; }
int leaves(struct node *r) { return !r ? 0 : (!r->left && !r->right) ? 1 : leaves(r->left) + leaves(r->right); }
int height(struct node *r) { int l, h; if (!r) return 0; l = height(r->left); h = height(r->right); return 1 + (l > h ? l : h); }
int nulls(struct node *r)  { return !r ? 1 : nulls(r->left) + nulls(r->right); }

/* ---------- threaded binary tree (with head node) ---------- */
struct tnode { int lthread; struct tnode *left; char data; struct tnode *right; int rthread; };

struct tnode* insucc(struct tnode *t) {        /* inorder successor, no stack */
    struct tnode *temp = t->right;
    if (!t->rthread) while (!temp->lthread) temp = temp->left;
    return temp;
}
void tinorder(struct tnode *head) {
    struct tnode *temp = head;
    for (;;) {
        temp = insucc(temp);
        if (temp == head) break;
        printf("%c ", temp->data);
    }
}
struct tnode* mk(char c) {
    struct tnode *n = (struct tnode*)malloc(sizeof(struct tnode));
    n->data = c; n->lthread = n->rthread = 1; n->left = n->right = NULL; return n;
}
/* insert r as the RIGHT child of s */
void insertRight(struct tnode *s, struct tnode *r) {
    struct tnode *temp;
    r->right = s->right;  r->rthread = s->rthread;     /* r takes over s's right link   */
    r->left  = s;         r->lthread = 1;              /* r's left thread points to s   */
    s->right = r;         s->rthread = 0;              /* r is now a real child of s    */
    if (!r->rthread) {                                 /* r has a right subtree         */
        temp = insucc(r);                              /* leftmost node of that subtree */
        temp->left = r;                                /* its left thread must point to r */
    }
}

int main(void) {
    struct node *root = newNode(1), *c;
    root->left = newNode(2); root->right = newNode(3);
    root->left->left = newNode(4); root->left->right = newNode(5);
    printf("iterative inorder : "); iterInorder(root); printf("\n");
    c = copy(root);
    printf("copy equals original: %d\n", equal(root, c));
    c->left->right->data = 99;
    printf("after changing copy : %d\n", equal(root, c));
    printf("nodes=%d leaves=%d height=%d null links=%d (n+1 = %d)\n", count(root), leaves(root), height(root), nulls(root), count(root) + 1);

    /* threaded tree for  A(B,C): inorder B A C */
    {
        struct tnode *head = mk('-'), *A = mk('A'), *B = mk('B'), *C = mk('C'), *D;
        head->lthread = 0; head->left = A; head->right = head; head->rthread = 0;
        A->left = B; A->lthread = 0; A->right = C; A->rthread = 0;
        B->left = head; B->lthread = 1; B->right = A; B->rthread = 1;
        C->left = A;    C->lthread = 1; C->right = head; C->rthread = 1;
        printf("threaded inorder        : "); tinorder(head); printf("\n");
        D = mk('D'); insertRight(C, D);
        printf("after insertRight(C, D) : "); tinorder(head); printf("\n");
        D = mk('E'); insertRight(A, D);
        printf("after insertRight(A, E) : "); tinorder(head); printf("\n");
    }
    return 0;
}
