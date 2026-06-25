#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>

/* useful macro for handling error codes */
#define DIE(assertion, call_description)				\
	do {								\
		if (assertion) {					\
			fprintf(stderr, "(%s, %d): ",			\
					__FILE__, __LINE__);		\
			perror(call_description);			\
			exit(errno);					\
		}							\
	} while (0)

#define MAX_PRIORITY 1000

typedef struct treap_node_t treap_node_t;
struct  treap_node_t {
	/* node data */
	void *data;

	/* node priority */
	int priority;

	/* the left and right children */
	treap_node_t *left, *right;
};

typedef struct treap_tree_t treap_tree_t;
struct treap_tree_t {
	/* tree root */
	treap_node_t  *root;

	 /* size of the data stored in each node */
	size_t data_size;

	/* function that compares two nodes */
	int	(*cmp)(void *key1, void *key2);
};

/**
 * @brief Creates a treap
 * 
 * @param data_size Number of bytes used to store the value
 * @param cmp Function used to compare two nodes
 * @return treap_tree_t* 
 */
treap_tree_t* treap_create(size_t data_size, int (*cmp)(void*, void*))
{
    // generate priorities randomly
    srand(time(NULL));

    // Allocate memory for the treap structure
    treap_tree_t* treap = malloc(sizeof(treap_tree_t));

    // Initialize the treap fields
    treap->root = NULL;
    treap->data_size = data_size;
    treap->cmp = cmp;

    return treap;
}

/**
 * @brief Frees memory starting from a node
 * and recursively traversing its entire subtree
 * 
 * @param node Starting node
 */
static void __treap_node_free(treap_node_t** node, void (*free_data)(void *))
{
	if (!node || !(*node))
		return;

	// Recursively free left and right subtrees
	__treap_node_free(&((*node)->left), free_data);
	__treap_node_free(&((*node)->right), free_data);

	// Free data if function provided
	if (free_data && (*node)->data)
		free_data((*node)->data);
	else if ((*node)->data)
		free((*node)->data);

	// Free the node itself
	free(*node);
	*node = NULL;
}

/**
 * @brief Frees all memory used by the treap
 * 
 * @param tree Current tree
 */
void treap_free(treap_tree_t* treap, void (*free_data)(void *))
{
	__treap_node_free(&(treap->root), free_data);
	free(treap);
}

/**
 * @brief Creates a node
 * 
 * @param value Value to store in the node
 * @return treap_node_t
 */
static treap_node_t* __treap_node_create(void* data, size_t data_size)
{
	treap_node_t* node = malloc(sizeof(treap_node_t));
	DIE(!node, "malloc node");

	node->data = malloc(data_size);
	DIE(!node->data, "malloc node->data");

	memcpy(node->data, data, data_size);

	// Leaf nodes have height 0
	node->priority = rand() % MAX_PRIORITY;
	node->left = NULL;
	node->right = NULL;

	return node;
}

int max(int a, int b)
{
	if (a > b) {
		return a;
	}

	return b;
}

int priority(treap_node_t* node)
{
	// NULL nodes have priority -1 to preserve the max-heap property
	if (!node) {
		return -1;
	}

	return node->priority;
}

/* Right rotation
 * To avoid maintaining a pointer to the parent node,
 * use pointers to node pointers
 *
 *      node  			    lson
 *     /    \			   /    \
 *   lson    y    --->    x    node
 *   /  \     		           /   \
 *  x   lrson                lrson  y
 */
static void __rotate_right(treap_node_t** node)
{
    if (!node || !(*node) || !(*node)->left)
        return;
        
    treap_node_t* lson = (*node)->left;    // Save left son
    (*node)->left = lson->right;           // Move lson's right subtree to node's left
    lson->right = *node;                   // Make node the right child of lson
    *node = lson;                          // Update the node pointer to point to lson
}

/* Left rotation
 * To avoid maintaining a pointer to the parent node,
 * use pointers to node pointers
 *
 *     node  			    rson
 *    /    \			   /    \
 *   x     rson    --->  node    y
 *         /   \		 /   \
 *       rlson  y       x   rlson
 */
static void __rotate_left(treap_node_t** node)
{
    if (!node || !(*node) || !(*node)->right)
        return;
        
    treap_node_t* rson = (*node)->right;   // Save right son
    (*node)->right = rson->left;           // Move rson's left subtree to node's right
    rson->left = *node;                    // Make node the left child of rson
    *node = rson;                          // Update the node pointer to point to rson
}

/**
 * @brief Inserts into the treap starting from a given node
 * 
 * @param node Root of the subtree in the recursive traversal
 * @param data Value to add to the treap
 * @param data_size Number of bytes used to store the value
 * @param cmp Function used to compare treap data
 */
static void __treap_insert(treap_node_t** node,
                      void* data,
                      size_t data_size,
                      int (*cmp)(void*, void*))
{
    // Base case: if we've reached a NULL node, create a new node
    if (*node == NULL) {
        *node = __treap_node_create(data, data_size);
        return;
    }

    // Compare data with current node's data
    int comp_result = cmp(data, (*node)->data);
    
    if (comp_result < 0) {
        // Insert into left subtree if data is less than current node
        __treap_insert(&((*node)->left), data, data_size, cmp);
        
        // Rebalance if needed - check heap property
        if ((*node)->left && (*node)->left->priority > (*node)->priority) {
            __rotate_right(node);
        }
    } 
    else if (comp_result > 0) {
        // Insert into right subtree if data is greater than current node
        __treap_insert(&((*node)->right), data, data_size, cmp);
        
        // Rebalance if needed - check heap property
        if ((*node)->right && (*node)->right->priority > (*node)->priority) {
            __rotate_left(node);
        }
    }
    // If comp_result == 0, data already exists in the tree, do nothing
}

/**
 * @brief Inserts into the treap
 * 
 * @param treap Current tree
 * @param data Value to add to the treap
 */
void treap_insert(treap_tree_t* treap, void* data) {
	__treap_insert(&(treap->root), data, treap->data_size, treap->cmp);
}

/**
 * @brief Deletes from the treap starting from a given node
 * 
 * @param node Root of the subtree in the recursive traversal
 * @param data Value to delete from the treap
 */
static void __treap_delete(treap_node_t** node,
                        void* data,
                        int (*cmp)(void*, void*),
                        void (*free_data)(void *))
{
    // Base case: node is NULL (data not found)
    if (*node == NULL)
        return;

    // Compare data with current node
    int comp_result = cmp(data, (*node)->data);
    
    if (comp_result < 0) {
        // Data is in left subtree
        __treap_delete(&((*node)->left), data, cmp, free_data);
    } 
    else if (comp_result > 0) {
        // Data is in right subtree
        __treap_delete(&((*node)->right), data, cmp, free_data);
    }
    else {
        // Found the node to delete
        
        // Case 1: Leaf node (no children)
        if ((*node)->left == NULL && (*node)->right == NULL) {
            // Free the data
            if (free_data && (*node)->data)
                free_data((*node)->data);
            else if ((*node)->data)
                free((*node)->data);
            
            // Free the node
            free(*node);
            *node = NULL;
            return;
        }
        
        // Case 2: Node has children - rotate based on priorities
        if ((*node)->left != NULL && 
            ((*node)->right == NULL || priority((*node)->left) > priority((*node)->right))) {
            __rotate_right(node);
            // Continue deletion in the right subtree (where our target node moved)
            __treap_delete(&((*node)->right), data, cmp, free_data);
        }
        else {
            __rotate_left(node);
            // Continue deletion in the left subtree (where our target node moved)
            __treap_delete(&((*node)->left), data, cmp, free_data);
        }
    }
}

/**
 * @brief Deletes from the treap
 * 
 * @param treap Current tree
 * @param data Value to delete from the treap
 */
void treap_delete(treap_tree_t* treap, void* data, void (*free_data)(void *)) {
	__treap_delete(&(treap->root), data, treap->cmp, free_data);
}

/**
 * @brief Finds a value starting from a given treap node
 *
 * @param node Root of the subtree in the recursive traversal
 * @param data Value to find
 * @param cmp Function used to compare treap data
 * @return The matching value, or NULL if it does not exist
 */
static void* __get_key(treap_node_t* node, void* data, int (*cmp)(void*, void*))
{
    // Base case: node is NULL, key not found
    if (node == NULL)
        return NULL;
        
    // Compare data with current node's data
    int comp_result = cmp(data, node->data);
    
    if (comp_result == 0)
        return node->data;  // Found the key
    else if (comp_result < 0)
        return __get_key(node->left, data, cmp);  // Search in left subtree
    else
        return __get_key(node->right, data, cmp);  // Search in right subtree
}

/**
 * @brief Finds a value in the treap
 *
 * @param treap Current tree
 * @param data Value to find
 * @return The matching value, or NULL if it does not exist
 */
void* get_key(treap_tree_t* treap, void* data) {
	return __get_key(treap->root, data, treap->cmp);
}

/**
 * @brief Collects keys in ascending order, assuming integer node data
 * 
 * @param node Current node in the recursive traversal
 * @param keys Output array for keys in ascending order
 * @param num_keys Number of keys added to the array
 */
void treap_ascending_nodes(treap_node_t* node, int* keys, int* num_keys)
{
    if (node == NULL)
        return;
    
    // Traverse left subtree first
    treap_ascending_nodes(node->left, keys, num_keys);
    
    // Process current node - store the value
    keys[*num_keys] = *(int*)(node->data);
    (*num_keys)++;
    
    // Traverse right subtree last
    treap_ascending_nodes(node->right, keys, num_keys);
}

/**
 * @brief Checks whether a tree satisfies the treap properties
 * 
 * @param node Current node in the recursive traversal
 * @param compar Function used to compare node data
 * @return The node count if the tree is a valid treap, or a negative value
 * otherwise
 */
int check_treap(treap_node_t* node, int (*compar)(void*, void*))
{
	if (node == NULL) {
		return 0;
	} else if (node->left == NULL && node->right == NULL) {
		return 1;
	} else if (node->left == NULL) {
		if (priority(node) >= priority(node->right) &&
			compar(node->data, node->right->data) <= 0) {
			return 1 + check_treap(node->right, compar);
		}

		return INT_MIN;
	} else if (node->right == NULL) {
		if (priority(node) >= priority(node->left) &&
			compar(node->data, node->left->data) >= 0) {
			return 1 + check_treap(node->left, compar);
		}

		printf("%d %d %d\n",
			   priority(node),
			   priority(node->left),
			   priority(node->right));

		return INT_MIN;
	} else {
		if (priority(node) >= priority(node->left) &&
			priority(node) >= priority(node->right) &&
			compar(node->data, node->left->data) >= 0 &&
			compar(node->data, node->right->data) <= 0) {
			
			return 1 + check_treap(node->left, compar) +
				   check_treap(node->right, compar);
		}

		printf("%d %d %d\n",
			   priority(node),
			   priority(node->left),
			   priority(node->right));

		return INT_MIN;
	}
}

/* --- TEST CODE BEGINS HERE --- */

/* don't change this */
#define MAX_NODES 1000

int treap_cmp_int(void* value1, void* value2)
{
	int* a = (int*)value1;
	int* b = (int*)value2;

	if ((*a) > (*b)) {
		return 1;
	} else if ((*a) < (*b)) {
		return -1;
	}

	return 0;
}

int main()
{
	setvbuf(stdout, NULL, _IONBF, 0);
	treap_tree_t* treap = treap_create(sizeof(int), (int (*)(void*, void*))(treap_cmp_int));

	int task, no_inserts, no_deletes, no_finds;
	int value, no_nodes;
	char buf[256];
	char *ptr = NULL;
	
	fgets(buf, 256, stdin);
	sscanf(buf, "%d\n", &task);
	fgets(buf, 256, stdin);
	sscanf(buf, "%d\n", &no_inserts);
	fgets(buf, 256, stdin);
	
	if (task == 1) {
		printf("%s\n", "------------- TASK 1 -------------");
	} else if (task == 2) {
		printf("%s\n", "------------- TASK 2 -------------");
	} else if (task == 3) {
		printf("%s\n", "------------- TASK 3 -------------");
	} else {
		printf("%s\n", "------------- TASK 4 -------------");
	}

	// ------------- TASK 1 -------------
	ptr = buf;
	for (int i = 1; i <= no_inserts; ++i) {
		sscanf(ptr, "%d", &value);
		ptr = strchr(ptr + 1, ' ') + 1;
		treap_insert(treap, &value);

		// Used for checker.
		if (task == 1) {
			if (check_treap(treap->root, treap->cmp) == i) {
				printf("Correct insertion. Treap has %d nodes.\n",
					check_treap(treap->root, treap->cmp));
			} else {
				printf("%s\n", "Wrong insertion.");
			}
		}
	}

	// ------------- TASK 2 ------------
	if (task >= 2) {
		fgets(buf, 256, stdin);
		sscanf(buf, "%d", &no_finds);
		fgets(buf, 256, stdin);
		ptr = buf;

		for (int i = 1; i <= no_finds; ++i) {
			sscanf(ptr, "%d", &value);
			ptr = strchr(ptr + 1, ' ') + 1;

			if (task == 2) {
				if (get_key(treap, &value)) {
					printf("%d %s\n", value, "is in Treap.");
				} else {
					printf("%d %s\n", value, "is NOT in Treap.");
				}
			}
		}
	}

	// ------------- TASK 3 -------------
	if (task >= 3) {
		fgets(buf, 256, stdin);
		sscanf(buf, "%d", &no_deletes);
		fgets(buf, 256, stdin);
		ptr = buf;
		no_nodes = check_treap(treap->root, treap->cmp);

		for (int i = 1; i <= no_deletes; ++i) {
			sscanf(ptr, "%d", &value);
			ptr = strchr(ptr + 1, ' ') + 1;

			if (task == 3) {
				treap_delete(treap, &value, free);
				
				// Used for checker.
				if (check_treap(treap->root, treap->cmp) == no_nodes - i) {
					printf("Correct deletion. Treap has %d nodes.\n",
						   check_treap(treap->root, treap->cmp));
				} else {
					printf("%s\n", "Wrong deletion.");
				}
			}
		}
	}

	// ------------- TASK 4 -------------
	if (task == 4) {
		int keys[MAX_NODES] = { 0 };
		int num_keys = 0;

		treap_ascending_nodes(treap->root, keys, &num_keys);

		printf("Ascending keys: ");
		for (int i = 0; i < num_keys; ++i) {
			printf("%d ", keys[i]);
		}
		printf("\n");
	}

	treap_free(treap, free);
	return 0;
}
