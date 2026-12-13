#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *left, *right; };

struct node* newNode(int x) {
    struct node *n = (struct node*)malloc(sizeof(struct node));
    n->data = x; n->left = n->right = NULL;
    return n;
}

void inorder(struct node *r)   { if (r) { inorder(r->left);  printf("%d ", r->data); inorder(r->right); } }
void preorder(struct node *r)  { if (r) { printf("%d ", r->data); preorder(r->left);  preorder(r->right); } }
void postorder(struct node *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->data); } }

/* level order using a simple array queue */
void levelorder(struct node *r) {
    struct node *q[100]; int f = 0, b = 0;
    if (!r) return;
    q[b++] = r;
    while (f < b) {
        struct node *t = q[f++];
        printf("%d ", t->data);
        if (t->left)  q[b++] = t->left;
        if (t->right) q[b++] = t->right;
    }
}

int main(void) {
    /*        1
            /   \
           2     3
          / \
         4   5        */
    struct node *root = newNode(1);
    root->left = newNode(2); root->right = newNode(3);
    root->left->left = newNode(4); root->left->right = newNode(5);
    printf("Inorder   : "); inorder(root);    printf("\n");
    printf("Preorder  : "); preorder(root);   printf("\n");
    printf("Postorder : "); postorder(root);  printf("\n");
    printf("Levelorder: "); levelorder(root); printf("\n");
    return 0;
}
