#include <stdio.h>
#include <stdlib.h>

struct node { int key, s; struct node *left, *right; };   /* s = shortest path to a NULL (external) node */

int sval(struct node *t) { return t ? t->s : 0; }

struct node* newNode(int k) {
    struct node *n = (struct node*)malloc(sizeof(struct node));
    n->key = k; n->s = 1; n->left = n->right = NULL;
    return n;
}

struct node* meld(struct node *a, struct node *b) {       /* min leftist tree */
    struct node *t;
    if (!a) return b;
    if (!b) return a;
    if (b->key < a->key) { t = a; a = b; b = t; }          /* a has the smaller root */
    a->right = meld(a->right, b);
    if (sval(a->left) < sval(a->right)) { t = a->left; a->left = a->right; a->right = t; }  /* keep it leftist */
    a->s = sval(a->right) + 1;
    return a;
}

void inorder(struct node *t) { if (t) { inorder(t->left); printf("%d(s=%d) ", t->key, t->s); inorder(t->right); } }

int main(void) {
    struct node *t = NULL; int a[] = {10, 5, 20, 3, 8, 15}, i;
    for (i = 0; i < 6; i++) t = meld(t, newNode(a[i]));
    printf("root (minimum) = %d\n", t->key);
    printf("inorder with s values: "); inorder(t); printf("\n");
    t = meld(t->left, t->right);                           /* delete min */
    printf("after delete-min, new root = %d\n", t->key);
    return 0;
}
