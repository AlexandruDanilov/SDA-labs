#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>

#define DIE(assertion, call_description)				\
    do {								\
        if (assertion) {					\
            fprintf(stderr, "(%s, %d): ",			\
            __FILE__, __LINE__);		\
            perror(call_description);			\
            exit(errno);					\
        }							\
    } while (0)


typedef struct bst_node_t bst_node_t;
struct  bst_node_t {
    void *data;        /* data contained by the node */
    bst_node_t *left;  /* left child */
    bst_node_t *right; /* right child */
};


typedef struct bst_tree_t bst_tree_t;
struct bst_tree_t {
    bst_node_t  *root; /* root of the tree */
    size_t data_size;  /* size of the data contained by the nodes */
    /* function used for sorting the keys */
    int	(*cmp)(const void *key1, const void *key2);
};

/**
 * Helper function to create a node
 * @data: the data to be added in the node
 * @data_size: data's size
 */
static bst_node_t *
__bst_node_create(void *data, size_t data_size)
{
    bst_node_t *bst_node;  

    bst_node = malloc(sizeof(*bst_node));
    DIE(bst_node == NULL, "bst_node malloc");

    bst_node->left = bst_node->right = NULL;

    bst_node->data = malloc(data_size);
    DIE(bst_node->data == NULL, "bst_node->data malloc");

    memcpy(bst_node->data, data, data_size);

    return bst_node;
}


/**
 * Alloc memory for a new BST
 * @data_size: size of the data contained by the BST's nodes
 * @cmp_f: pointer to a function used for sorting
 * @return: pointer to the newly created BST
 */
bst_tree_t *
bst_tree_create(size_t data_size, int (*cmp_f)(const void *, const void *))
{
    bst_tree_t *bst_tree;

    bst_tree = malloc(sizeof(*bst_tree));
    DIE(bst_tree == NULL, "bst_tree malloc");

    bst_tree->root  = NULL;
    bst_tree->data_size = data_size;
    bst_tree->cmp   = cmp_f;

    return bst_tree;
}


/**
 * Insert a new element in a BST
 * @bst_tree: the BST where to insert the new element
 * @data: the data to be inserted in BST
 */
void
bst_tree_insert(bst_tree_t *bst_tree, void *data)
{
    int rc;
    bst_node_t *root = bst_tree->root;
    bst_node_t *parent = NULL;
    bst_node_t *node = __bst_node_create(data, bst_tree->data_size);

    if (!root) {
        bst_tree->root = node;
        return;
    }

    while (root) {
        parent = root;
        rc = bst_tree->cmp(data, root->data);

        if (rc < 0) {
            root = root->left;
        } else {
            root = root->right;
        }
    }

    rc = bst_tree->cmp(data, parent->data);
    if (rc < 0) {
        parent->left = node;
    } else {
        parent->right = node;
    }
}


/**
 * Free the left and the right subtree of a node, its data and itself
 * @b_node: the node which has to free its children and itself
 * @free_data: function used to free the data contained by a node
 */
static void
__bst_tree_free(bst_node_t *bst_node, void (*free_data)(void *))
{
    if (!bst_node)
        return;

    /* Add free logic here */
    // NO! MI-E LENE!
    __bst_tree_free(bst_node->left, free_data);
    __bst_tree_free(bst_node->right, free_data);
    free_data(bst_node->data);
    free(bst_node);
    bst_node = NULL;
    // ok fie
}


/**
 * Free a BST
 * @bst_tree: the BST to be freed
 * @free_data: function used to free the data contained by a node
 */
void
bst_tree_free(bst_tree_t *bst_tree, void (*free_data)(void *))
{
    __bst_tree_free(bst_tree->root, free_data);
    free(bst_tree);
}

/**
 * Returns the value of the kth smallest element from bst
 * @bst_tree: the BST where to look for the element
 * @k: the index of the element in inorder traversal
 */
void*
bst_find_kth_smallest(bst_tree_t *bst_tree, int k)
{
    bst_node_t *current = bst_tree->root;
    bst_node_t *stack[1000];
    int top = -1;
    int count = 0;

    while (current || top != -1) {
        while (current) {
            stack[++top] = current;
            current = current->left;
        }

        current = stack[top--];
        count++;

        if (count == k) {
            return current->data;
        }

        current = current->right;
    }

    return NULL; // If k is out of bounds
}



/* --- TEST CODE BEGINS HERE --- */

int
bst_cmp_int(const void *key1, const void *key2)
{
    int a = *(int *)key1;
    int b = *(int *)key2;

    return (a > b) - (a < b);
}

void
print_data(void *data)
{
    printf("%d\n", *(int*)data);
}

int
main(void)
{
    bst_tree_t *bst;
    int N, k, val;

    scanf("%d %d", &N, &k);

    bst = bst_tree_create(sizeof(int), bst_cmp_int);

    for (int i = 0; i < N; ++i) {
        scanf("%d", &val);
        bst_tree_insert(bst, &val);
    }

    void* kth = bst_find_kth_smallest(bst, k);
    print_data(kth);

    bst_tree_free(bst, free);

    return 0;
}
