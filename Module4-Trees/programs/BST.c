#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *left, *right; };

struct node* newNode(int x) {
    struct node *n = (struct node*)malloc(sizeof(struct node));
    n->data = x; n->left = n->right = NULL;
    return n;
}

/* insert (recursive) */
struct node* insert(struct node *r, int x) {
    if (r == NULL) return newNode(x);
    if (x < r->data)      r->left  = insert(r->left, x);
    else if (x > r->data) r->right = insert(r->right, x);
    return r;                               /* duplicates are ignored */
}

/* recursive search */
struct node* search(struct node *r, int key) {
    if (r == NULL || r->data == key) return r;
    if (key < r->data) return search(r->left, key);
    return search(r->right, key);
}

/* iterative search and insert */
struct node* isearch(struct node *r, int key) {
    while (r) {
        if (key == r->data) return r;
        r = (key < r->data) ? r->left : r->right;
    }
    return NULL;
}
struct node* iinsert(struct node *root, int x) {
    struct node *n = newNode(x), *p = NULL, *t = root;
    while (t) {
        p = t;
        if (x == t->data) { free(n); return root; }
        t = (x < t->data) ? t->left : t->right;
    }
    if (!p) return n;
    if (x < p->data) p->left = n; else p->right = n;
    return root;
}

struct node* minNode(struct node *r) { while (r->left) r = r->left; return r; }

/* delete */
struct node* delete(struct node *r, int key) {
    struct node *t;
    if (r == NULL) return NULL;
    if (key < r->data)      r->left  = delete(r->left, key);
    else if (key > r->data) r->right = delete(r->right, key);
    else {
        if (r->left == NULL)  { t = r->right; free(r); return t; }   /* 0 or 1 child */
        if (r->right == NULL) { t = r->left;  free(r); return t; }
        t = minNode(r->right);                                       /* 2 children   */
        r->data  = t->data;
        r->right = delete(r->right, t->data);
    }
    return r;
}

void inorder(struct node *r)   { if (r) { inorder(r->left);  printf("%d ", r->data); inorder(r->right); } }
void preorder(struct node *r)  { if (r) { printf("%d ", r->data); preorder(r->left);  preorder(r->right); } }
void postorder(struct node *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->data); } }

int main(void) {
    int keys[] = {100, 85, 45, 55, 120, 20, 70, 90, 115, 65, 130, 145}, i;
    struct node *root = NULL;
    for (i = 0; i < 12; i++) root = insert(root, keys[i]);
    printf("Inorder   : "); inorder(root);   printf("\n");
    printf("Preorder  : "); preorder(root);  printf("\n");
    printf("Postorder : "); postorder(root); printf("\n");
    printf("search 70 : %s\n", search(root, 70) ? "found" : "not found");
    printf("search 99 : %s\n", search(root, 99) ? "found" : "not found");
    printf("isearch 145: %s\n", isearch(root, 145) ? "found" : "not found");
    root = iinsert(root, 60);
    printf("after iinsert(60), inorder: "); inorder(root); printf("\n");
    root = delete(root, 20);  printf("delete leaf 20   : "); inorder(root); printf("\n");
    root = delete(root, 55);  printf("delete 55 (1 child): "); inorder(root); printf("\n");
    root = delete(root, 100); printf("delete root 100  : "); inorder(root); printf("\n");
    printf("new root = %d\n", root->data);
    return 0;
}
