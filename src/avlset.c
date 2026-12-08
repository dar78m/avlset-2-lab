#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    struct Node *right;
    struct Node *left;
    int32_t key;
    int height;
    size_t size;
} Node;

struct AvlSet { 
    Node *root;
};


// БАЛАНСИРОВКА НАЧАЛО --------------------------------------------------------------------------
static int height_of(Node *n) {
    if (n == NULL) return 0;
    return n->height;
}
static size_t size_of(Node *n) {
    if (n == NULL) return 0;
    return n->size;
}
static void update_node(Node *node) {
    int hl = height_of(node->left);
    int hr = height_of(node->right);
    int maxh = hl;
    if (hr > maxh) maxh = hr;
    node->height = 1 + maxh;
    size_t sl = size_of(node->left);
    size_t sr = size_of(node->right);
    node->size = 1 + sl + sr;
}
//правый поворот вокруг y, возвращает новый корень x 
static Node *rotate_right(Node *y) {
    Node *x = y->left;
    Node *B = x->right;

    x->right = y;
    y->left  = B;

    update_node(y);
    update_node(x);

    return x;
}
//левый поворот вокруг x, новый корень y 
static Node *rotate_left(Node *x) {
    Node *y = x->right;
    Node *B = y->left;

    y->left  = x;
    x->right = B;        

    update_node(x);
    update_node(y);

    return y;
}
Node *rebalance(Node *root) {
    if (root == NULL) {
        return NULL;
    }
    update_node(root);
    int bf = height_of(root->left) - height_of(root->right);
    // перевес влево
    if (bf > 1) {
        int bf_left = height_of(root->left->left) - height_of(root->left->right);
        if (bf_left < 0) {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }
    // перевес вправо 
    if (bf < -1) {
        int bf_right = height_of(root->right->left) - height_of(root->right->right);
        if (bf_right > 0) {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }
    return root;
}
// БАЛАНСИРОВКА КОНЕЦ ---------------------------------------------------------------------------





AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void nodes_clear(Node *node) {
    if (node == NULL) return;
    nodes_clear(node->right);
    nodes_clear(node->left);
    free(node);
}

void avlset_clear(AvlSet *set) {
    if (set == NULL) return;
    nodes_clear(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

Node *insert_recursive(Node *node, int32_t key) {
    if (node == NULL) {
        Node *new_node = malloc(sizeof(Node));
        new_node->key = key;
        new_node->left = new_node->right = NULL;
        new_node->height = 1;
        new_node->size = 1;
        return new_node;
    }
    if (key < node->key) {
        node->left = insert_recursive(node->left, key);
    }
    else if (key > node->key) {
        node->right = insert_recursive(node->right, key);
    }
    else {
        return node;
    }
    return rebalance(node);
}

void avlset_insert(AvlSet *set, int32_t key) {
    set->root = insert_recursive(set->root, key);
}

Node *delete_recursive(Node *node, int32_t key) {
    if (node == NULL) return NULL;
    if (key < node->key) {
        node ->left = delete_recursive(node->left, key);
    }
    else if (key > node->key) {
        node ->right = delete_recursive(node->right, key);
    }
    else { //нашли удаляемый узел
        if (node->left == NULL || node->right == NULL) {
            Node *temp;
        if (node->left != NULL) {
            temp = node->left; //есть левый ребенок
        }
        else {
            temp = node->right; //есть правый ребенок 
        }

        if (temp == NULL) { //детей нет вообще
            temp = node;
            node = NULL;
        }
        else {  //один ребенок
            node->key = temp->key;
            node->left = temp->left;
            node->right = temp->right;
            node->height = temp->height;
            node->size = temp->size;
        }
        free(temp);
    }
    else { //два ребенка
        Node *temp = node->right;
        while (temp->left != NULL) {
            temp = temp->left;
        }
        node->key = temp->key;
        node->right = delete_recursive(node->right, temp->key);
    }
}
if (node == NULL) {
    return NULL;
}

return rebalance(node);
}

void avlset_delete(AvlSet *set, int32_t key) {
    set->root = delete_recursive(set->root, key);
}

// set множество
// AvlSet множество на AVL дереве

bool avlset_exists(const AvlSet *set, int32_t key) {
    Node *current = set->root;
    while (current != NULL) {
        if (current->key == key) return true;
        else if (current->key > key) {
            current = current->left;
        }
        else current = current->right;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
        Node *candidate = NULL;
        Node *current = set->root;
        while (current) {
            if (current->key > key) {
                candidate = current;
                current = current->left;
            }
            else {
                current = current->right;
            }
        }
        if (candidate) {
            *result = candidate->key;
            return true;
        }
        else return false;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
        Node *candidate = NULL;
        Node *current = set->root;
        while (current) {
            if (current->key < key) {
                candidate = current;
                current = current->right;
            }
            else {
                current = current->left;
            }
        }
        if (candidate) {
            *result = candidate->key;
            return true;
        }
        else return false;
}

///////////////////////////////////////////////////

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false; /* TODO */
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0; /* TODO */
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}