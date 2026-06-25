/*
    SD 2025 - Trie
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ALPHABET_SIZE 26
#define ALPHABET "abcdefghijklmnopqrstuvwxyz"

typedef struct trie_node_t trie_node_t;
struct trie_node_t {
    /* Value associated with key (set if end_of_word = 1) */
    void* value;

    /* 1 if current node marks the end of a word, 0 otherwise */
    int end_of_word;

    trie_node_t** children;
    int n_children;
};

typedef struct trie_t trie_t;
struct trie_t {
    trie_node_t* root;
    
    /* Number of keys */
    int size;

    /* Generic Data Structure */
    int data_size;

    /* Trie-Specific, alphabet properties */
    int alphabet_size;
    char* alphabet;

    /* Callback to free value associated with key, should be called when freeing */
    void (*free_value_cb)(void*);

    /* Optional - number of nodes, useful to test correctness */
    int nNodes;
};

trie_node_t* trie_create_node(trie_t * trie) {
    trie_node_t* node = (trie_node_t*) malloc(sizeof(trie_node_t));
    if (node == NULL) {
        return NULL;
    }
    
    node->value = NULL;
    node->end_of_word = 0;
    node->n_children = 0;
    
    // Allocate memory for the children array based on the alphabet size
    node->children = (trie_node_t**) calloc(trie->alphabet_size, sizeof(trie_node_t*));
    if (node->children == NULL) {
        free(node);
        return NULL;
    }
    
    // Increment the node count in the trie
    trie->nNodes++;
    
    return node;
}

trie_t* trie_create(int data_size, int alphabet_size, char* alphabet, void (*free_value_cb)(void*)) {
    trie_t* trie = (trie_t*) malloc(sizeof(trie_t));
    if (trie == NULL) {
        return NULL;
    }
    
    // Initialize the trie structure
    trie->size = 0;
    trie->data_size = data_size;
    trie->alphabet_size = alphabet_size;
    trie->free_value_cb = free_value_cb;
    trie->nNodes = 0;
    
    // Copy the alphabet
    trie->alphabet = (char*) malloc(alphabet_size + 1);
    if (trie->alphabet == NULL) {
        free(trie);
        return NULL;
    }
    
    strncpy(trie->alphabet, alphabet, alphabet_size);
    trie->alphabet[alphabet_size] = '\0';
    
    // Create the root node
    trie->root = trie_create_node(trie);
    if (trie->root == NULL) {
        free(trie->alphabet);
        free(trie);
        return NULL;
    }
    
    return trie;
}

void trie_insert_helper(trie_t* trie, trie_node_t* curr, char* key, void* value) {
    // Maybe TODO
}

void trie_insert(trie_t* trie, char* key, void* value) {
    if (!trie || !key) {
        return;
    }
    
    trie_node_t* curr = trie->root;
    int key_len = strlen(key);
    
    for (int i = 0; i < key_len; i++) {
        int idx = -1;
        // Find the index of the current character in the alphabet
        for (int j = 0; j < trie->alphabet_size; j++) {
            if (trie->alphabet[j] == key[i]) {
                idx = j;
                break;
            }
        }
        
        if (idx == -1) {
            // Character not in alphabet, invalid key
            return;
        }
        
        // If the child node doesn't exist, create it
        if (curr->children[idx] == NULL) {
            curr->children[idx] = trie_create_node(trie);
            if (curr->children[idx] == NULL) {
                return; // Memory allocation failed
            }
            curr->n_children++;
        }
        
        curr = curr->children[idx];
    }
    
    // We've reached the end of the key, store the value
    if (curr->end_of_word == 0) {
        // Only increment size if this is a new word
        trie->size++;
    } else if (curr->value != NULL && trie->free_value_cb != NULL) {
        // Free old value if it exists
        trie->free_value_cb(curr->value);
    }
    
    // Allocate memory for the value and copy it
    curr->value = malloc(trie->data_size);
    if (curr->value != NULL) {
        memcpy(curr->value, value, trie->data_size);
        curr->end_of_word = 1;
    }
}

void* trie_search_helper(trie_t* trie, trie_node_t* curr, char* key) {
    // Base case: if we've reached the end of the key
    if (*key == '\0') {
        return curr->end_of_word ? curr->value : NULL;
    }
    
    // Find index of current character in alphabet
    int idx = -1;
    for (int j = 0; j < trie->alphabet_size; j++) {
        if (trie->alphabet[j] == *key) {
            idx = j;
            break;
        }
    }
    
    // Character not in alphabet or no child node
    if (idx == -1 || curr->children[idx] == NULL) {
        return NULL;
    }
    
    // Continue with next character
    return trie_search_helper(trie, curr->children[idx], key + 1);
}

void* trie_search(trie_t* trie, char* key) {
    if (!trie || !key) {
        return NULL;
    }
    
    trie_node_t* curr = trie->root;
    
    // If key is empty string, check if current node marks end of word
    if (*key == '\0') {
        return curr->end_of_word ? curr->value : NULL;
    }
    
    // Find index of the first character in the alphabet
    int idx = -1;
    for (int j = 0; j < trie->alphabet_size; j++) {
        if (trie->alphabet[j] == key[0]) {
            idx = j;
            break;
        }
    }
    
    // If character not in alphabet or child doesn't exist
    if (idx == -1 || curr->children[idx] == NULL) {
        return NULL;
    }
    
    // Recursive call with the rest of the key
    return trie_search_helper(trie, curr->children[idx], key + 1);
}

int trie_remove_helper(trie_t* trie, trie_node_t* curr, char* key) {
    // Maybe TODO
    return 0;
}

// Helper function for recursive removal
static int remove_recursive(trie_t* trie, trie_node_t* node, char* k) {
    // Base case: end of key reached
    if (*k == '\0') {
        // If this node marks the end of a word, handle the removal
        if (node->end_of_word) {
            // Free the associated value
            if (node->value && trie->free_value_cb) {
                trie->free_value_cb(node->value);
                node->value = NULL;
            }
            
            node->end_of_word = 0;
            trie->size--; // Decrement the key count
            
            // Return true if this node has no children and can be removed
            return (node->n_children == 0);
        }
        
        // Key doesn't exist in the trie
        return 0;
    }
    
    // Find index of current character in alphabet
    int idx = -1;
    for (int j = 0; j < trie->alphabet_size; j++) {
        if (trie->alphabet[j] == *k) {
            idx = j;
            break;
        }
    }
    
    // Character not in alphabet or no child node exists
    if (idx == -1 || node->children[idx] == NULL) {
        return 0;
    }
    
    // Recursive call to process the rest of the key
    if (remove_recursive(trie, node->children[idx], k + 1)) {
        // Child node should be deleted
        free(node->children[idx]->children);
        free(node->children[idx]);
        node->children[idx] = NULL;
        node->n_children--;
        trie->nNodes--;
        
        // Current node can be deleted if it has no children and doesn't mark the end of a word
        return (node->n_children == 0 && !node->end_of_word);
    }
    
    return 0;
}

void trie_remove(trie_t* trie, char* key) {
    if (!trie || !key || !trie->root) {
        return;
    }
    
    // Start the recursive removal process from the root
    remove_recursive(trie, trie->root, key);
}

void trie_free_helper(trie_t* trie, trie_node_t* curr) {
    // Maybe TODO
}

void trie_free(trie_t** pTrie) {
    // TODO
}   

/* Needed for Lambda tests, ignore :) */
void cleanup_example_string(char* str) {
    int len = strlen(str);
    
    if(str[len-2] == '\\') {
        str[len-2] = '\0';
    }
}

int main() {
    int n, value;
    char alphabet[] = ALPHABET;
    char buf[256], key[256], op;
    
    trie_t* trie = trie_create(sizeof(int), ALPHABET_SIZE, alphabet, free);
    
    fgets(buf, 256, stdin);
	sscanf(buf, "%d\n", &n);

    for(int i = 0; i < n; ++i) {
        fgets(buf, 256, stdin);
	    sscanf(buf, "%c", &op);

        if(op == 'i') {
	        sscanf(buf, "%c %s %d\n", &op, key, &value);
            trie_insert(trie, key, &value);
        } else if(op == 'r') {
	        sscanf(buf, "%c %s\n", &op, key);
            cleanup_example_string(key);
            printf("nNodes before removing %s: %d\n", key, trie->nNodes);
            trie_remove(trie, key);
            printf("nNodes after removing %s: %d\n", key, trie->nNodes);
        } else if(op == 's') {
            sscanf(buf, "%c %s\n", &op, key);
            cleanup_example_string(key);

            if(key[0] == '_') {
                key[0] = '\0';
            }

            int* found = trie_search(trie, key);
            printf("%s: ", key[0] == '\0' ? "_" : key);

            if(found) {
                printf("%d\n", *found);
            } else {
                printf("not found\n");
            }
        }
    }

    trie_free(&trie);

    return 0;
}
