#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* ===== Definición de nodo ===== */
typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

/* ===== Utilidades ===== */
Node* createNode(int key) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->key = key;
    n->left = n->right = NULL;
    return n;
}

/* Inserta en BST (no permite duplicados) */
Node* insertBST(Node* root, int key) {
    if (root == NULL) return createNode(key);
    if (key < root->key)       root->left  = insertBST(root->left, key);
    else if (key > root->key)  root->right = insertBST(root->right, key);
    /* si key == root->key, no inserta (evita duplicados) */
    return root;
}

/* Busca una clave en el BST */
bool searchBST(Node* root, int key) {
    if (root == NULL) return false;
    if (key == root->key) return true;
    if (key < root->key)  return searchBST(root->left, key);
    return searchBST(root->right, key);
}

/* Encuentra el nodo con el valor mínimo (para soporte de delete) */
Node* minValueNode(Node* root) {
    Node* curr = root;
    while (curr && curr->left) curr = curr->left;
    return curr;
}

/* Elimina un nodo del BST */
Node* deleteBST(Node* root, int key) {
    if (root == NULL) return NULL;

    if (key < root->key) {
        root->left = deleteBST(root->left, key);
    } else if (key > root->key) {
        root->right = deleteBST(root->right, key);
    } else {
        // Caso: encontrado
        if (root->left == NULL) {
            Node* r = root->right;
            free(root);
            return r;
        } else if (root->right == NULL) {
            Node* l = root->left;
            free(root);
            return l;
        } else {
            // Dos hijos: tomar sucesor (mínimo del subárbol derecho)
            Node* succ = minValueNode(root->right);
            root->key = succ->key;
            root->right = deleteBST(root->right, succ->key);
        }
    }
    return root;
}

/* ===== Recorridos ===== */
void inorder(Node* root) {        // L, N, R  -> orden ascendente
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void preorder(Node* root) {       // N, L, R
    if (!root) return;
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {      // L, R, N
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->key);
}

/* Liberar memoria del árbol */
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/* ===== Ejemplo de uso ===== */
int main(void) {
    Node* root = NULL;

    /* Insertar algunos valores */
    int valores[] = { 8, 3, 10, 1, 6, 14, 4, 7, 13 };
    int n = sizeof(valores)/sizeof(valores[0]);
    for (int i = 0; i < n; ++i) {
        root = insertBST(root, valores[i]);
    }

    printf("Inorden (ascendente): ");
    inorder(root); puts("");

    printf("Preorden: ");
    preorder(root); puts("");

    printf("Postorden: ");
    postorder(root); puts("");

    /* Buscar */
    int k = 7;
    printf("Buscar %d: %s\n", k, searchBST(root, k) ? "ENCONTRADO" : "NO encontrado");

    /* Eliminar */
    int del = 3;
    printf("Eliminar %d...\n", del);
    root = deleteBST(root, del);

    printf("Inorden tras eliminar %d: ", del);
    inorder(root); puts("");

    /* Limpiar memoria */
    freeTree(root);
    return 0;
}
