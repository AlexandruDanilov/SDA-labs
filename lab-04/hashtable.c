#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INGREDIENTS 10
#define MAX_STRING_SIZE	256
#define HMAX 10

typedef struct ll_node_t
{
    void* data;
    struct ll_node_t* next;
} ll_node_t;

typedef struct linked_list_t
{
    ll_node_t* head;
    unsigned int data_size;
    unsigned int size;
} linked_list_t;

linked_list_t *ll_create(unsigned int data_size)
{
    linked_list_t* ll;

    ll = malloc(sizeof(*ll));

    ll->head = NULL;
    ll->data_size = data_size;
    ll->size = 0;

    return ll;
}

/*
 * Creates a node from new_data and inserts it at zero-indexed position n.
 * An index past the list appends the node.
 */
void ll_add_nth_node(linked_list_t* list, unsigned int n, const void* new_data)
{
    ll_node_t *prev, *curr;
    ll_node_t* new_node;

    if (!list) {
        return;
    }

    /* n >= list->size inseamna adaugarea unui nou nod la end of the list. */
    if (n > list->size) {
        n = list->size;
    }

    curr = list->head;
    prev = NULL;
    while (n > 0) {
        prev = curr;
        curr = curr->next;
        --n;
    }

    new_node = malloc(sizeof(*new_node));
    new_node->data = malloc(list->data_size);
    memcpy(new_node->data, new_data, list->data_size);

    new_node->next = curr;
    if (prev == NULL) {
        /* In this case, n == 0. */
        list->head = new_node;
    } else {
        prev->next = new_node;
    }

    list->size++;
}

/*
 * Removes the node at zero-indexed position n. If n is outside the list,
 * removes the final node. The caller must free the detached node.
 */
ll_node_t *ll_remove_nth_node(linked_list_t* list, unsigned int n)
{
    ll_node_t *prev, *curr;

    if (!list || !list->head) {
        return NULL;
    }

    /* n >= list->size - 1 inseamna eliminarea nodului de la end of the list. */
    if (n > list->size - 1) {
        n = list->size - 1;
    }

    curr = list->head;
    prev = NULL;
    while (n > 0) {
        prev = curr;
        curr = curr->next;
        --n;
    }

    if (prev == NULL) {
        /* In this case, n == 0. */
        list->head = curr->next;
    } else {
        prev->next = curr->next;
    }

    list->size--;

    return curr;
}

/*
 * Returns the number of nodes in the list passed by pointer as a
 * parameter.
 */
unsigned int ll_get_size(linked_list_t* list)
{
     if (!list) {
        return -1;
    }

    return list->size;
}

/*
 * Frees every node and the list structure, then sets the caller's pointer
 * to NULL.
 */
void ll_free(linked_list_t** pp_list)
{
    ll_node_t* currNode;

    if (!pp_list || !*pp_list) {
        return;
    }

    while (ll_get_size(*pp_list) > 0) {
        currNode = ll_remove_nth_node(*pp_list, 0);
        free(currNode->data);
        currNode->data = NULL;
        free(currNode);
        currNode = NULL;
    }

    free(*pp_list);
    *pp_list = NULL;
}

/*
 * Note: call this function only for lists whose nodes are known
 * to store integers. The function prints all integer values stored in the nodes
 * of the linked list, separated by spaces.
 */
void ll_print_int(linked_list_t* list)
{
    ll_node_t* curr;

    if (!list) {
        return;
    }

    curr = list->head;
    while (curr != NULL) {
        printf("%d ", *((int*)curr->data));
        curr = curr->next;
    }

    printf("\n");
}

/*
 * Note: call this function only for lists whose nodes are known
 * to store strings. The function prints all strings stored in
 * the linked-list nodes, separated by spaces.
 */
void ll_print_string(linked_list_t* list)
{
    ll_node_t* curr;

    if (!list) {
        return;
    }

    curr = list->head;
    while (curr != NULL) {
        printf("%s ", (char*)curr->data);
        curr = curr->next;
    }

    printf("\n");
}

typedef struct info info;
struct info {
	void *key;
	void *value;
};

typedef struct hashtable_t hashtable_t;
struct hashtable_t {
	linked_list_t **buckets; /* Array of singly linked lists. */
	/* Total number of nodes across all buckets. */
	unsigned int size;
	unsigned int hmax; /* Number of buckets. */
	/* Function that computes the hash value for keys. */
	unsigned int (*hash_function)(void*);
	/* Function that compares two keys. */
	int (*compare_function)(void*, void*);
	/* Function that frees memory used by a key and value. */
	void (*key_val_free_function)(void*);
};

/*
 * Key comparison functions.
 */
int compare_function_ints(void *a, void *b)
{
	int int_a = *((int *)a);
	int int_b = *((int *)b);

	if (int_a == int_b) {
		return 0;
	} else if (int_a < int_b) {
		return -1;
	} else {
		return 1;
	}
}

int compare_function_strings(void *a, void *b)
{
	char *str_a = (char *)a;
	char *str_b = (char *)b;

	return strcmp(str_a, str_b);
}

/*
 * Functii de hashing:
 */
unsigned int hash_function_int(void *a)
{
	/*
	 * Credits: https://stackoverflow.com/a/12996028/7883884
	 */
	unsigned int uint_a = *((unsigned int *)a);

	uint_a = ((uint_a >> 16u) ^ uint_a) * 0x45d9f3b;
	uint_a = ((uint_a >> 16u) ^ uint_a) * 0x45d9f3b;
	uint_a = (uint_a >> 16u) ^ uint_a;
	return uint_a;
}

unsigned int hash_function_string(void *a)
{
	/*
	 * Credits: http://www.cse.yorku.ca/~oz/hash.html
	 */
	unsigned char *puchar_a = (unsigned char*) a;
	unsigned long hash = 5381;
	int c;

	while ((c = *puchar_a++))
		hash = ((hash << 5u) + hash) + c; /* hash * 33 + c */

	return hash;
}

/*
 * Frees the key and value owned by a hash-table entry.
 */
void key_val_free_function(void *data) {
    struct info *entry = (struct info *)data;
    free(entry->key);
    free(entry->value);
    free(entry);
}

/*
 * Initializes a hash table after allocation.
 * The linked lists must also be allocated and initialized.
 */
hashtable_t *ht_create(unsigned int hmax, unsigned int (*hash_function)(void*),
        int (*compare_function)(void*, void*),
        void (*key_val_free_function)(void*))
{
    hashtable_t *ht = malloc(sizeof(hashtable_t));
    if (!ht) {
        return NULL;
    }

    ht->buckets = malloc(hmax * sizeof(linked_list_t *));
    if (!ht->buckets) {
        free(ht);
        return NULL;
    }

    for (unsigned int i = 0; i < hmax; i++) {
        ht->buckets[i] = ll_create(sizeof(struct info));
    }

    ht->size = 0;
    ht->hmax = hmax;
    ht->hash_function = hash_function;
    ht->compare_function = compare_function;
    ht->key_val_free_function = key_val_free_function;

    return ht;
}

/*
 * Returns 1 if the key exists in the hash table, or 0 otherwise.
 */
int ht_has_key(hashtable_t *ht, void *key)
{
    if (!ht || !key) {
        return 0;
    }

    unsigned int hash = ht->hash_function(key) % ht->hmax;
    linked_list_t *bucket = ht->buckets[hash];
    ll_node_t *node = bucket->head;

    while (node) {
        struct info *entry = (struct info *)node->data;
        if (ht->compare_function(entry->key, key) == 0) {
            return 1;
        }
        node = node->next;
    }

    return 0;
}

/*
 * Returns the value associated with the key.
 * Returns `NULL` if the key does not exist.
*/
void *ht_get(hashtable_t *ht, void *key)
{
    if (!ht || !key) {
        return NULL;
    }

    unsigned int hash = ht->hash_function(key) % ht->hmax;
    linked_list_t *bucket = ht->buckets[hash];
    ll_node_t *node = bucket->head;

    while (node) {
        struct info *entry = (struct info *)node->data;
        if (ht->compare_function(entry->key, key) == 0) {
            return entry->value;
        }
        node = node->next;
    }

    return NULL;
}

/*
 * Copies each new key into storage owned by the hash table. This prevents
 * later changes to the caller's variable from silently changing an entry's
 * key. key_size specifies how many bytes to allocate and copy.
 */
void ht_put(hashtable_t *ht, void *key, unsigned int key_size,
    void *value, unsigned int value_size)
{
    if (!ht || !key || !value) {
        return;
    }

    unsigned int hash = ht->hash_function(key) % ht->hmax;
    linked_list_t *bucket = ht->buckets[hash];
    ll_node_t *node = bucket->head;

    while (node) {
        struct info *entry = (struct info *)node->data;
        if (ht->compare_function(entry->key, key) == 0) {
            /* Key already exists, update the value */
            free(entry->value);
            entry->value = malloc(value_size);
            memcpy(entry->value, value, value_size);
            return;
        }
        node = node->next;
    }

    /* Key does not exist, create a new entry */
    struct info *new_entry = malloc(sizeof(struct info));
    new_entry->key = malloc(key_size);
    memcpy(new_entry->key, key, key_size);
    new_entry->value = malloc(value_size);
    memcpy(new_entry->value, value, value_size);

    ll_add_nth_node(bucket, 0, new_entry);
    ht->size++;
}

/*
 * Removes the entry associated with key and frees all memory owned by it.
 */
void ht_remove_entry(hashtable_t *ht, void *key)
{
    if (!ht || !key) {
        return;
    }

    unsigned int hash = ht->hash_function(key) % ht->hmax;
    linked_list_t *bucket = ht->buckets[hash];
    ll_node_t *node = bucket->head;
    unsigned int index = 0;

    while (node) {
        struct info *entry = (struct info *)node->data;
        if (ht->compare_function(entry->key, key) == 0) {
            ll_node_t *removed_node = ll_remove_nth_node(bucket, index);
            ht->key_val_free_function(removed_node->data);
            free(removed_node);
            ht->size--;
            return;
        }
        node = node->next;
        index++;
    }
}

/*
 * Frees the memory used by every hash-table entry,
 * then frees the hash-table structure.
 */
void ht_free(hashtable_t *ht)
{
    if (!ht) {
        return;
    }

    for (unsigned int i = 0; i < ht->hmax; i++) {
        linked_list_t *bucket = ht->buckets[i];
        while (bucket->size > 0) {
            ll_node_t *node = ll_remove_nth_node(bucket, 0);
            ht->key_val_free_function(node->data);
            free(node);
        }
        ll_free(&bucket);
    }

    free(ht->buckets);
    free(ht);
}

unsigned int ht_get_size(hashtable_t *ht)
{
	if (ht == NULL)
		return 0;

	return ht->size;
}

unsigned int ht_get_hmax(hashtable_t *ht)
{
	if (ht == NULL)
		return 0;

	return ht->hmax;
}

struct RecipeInfo {
	char name[MAX_STRING_SIZE];
	char difficulty[MAX_STRING_SIZE];
	char type[MAX_STRING_SIZE];
	int time;
};

static void print_recipe(struct RecipeInfo *r_info)
{
	if (r_info == NULL) {
		printf("Recipe doesn't exist!\n");
		return;
	}
	printf("Name: %s | ", r_info->name);
	printf("Difficulty: %s | ", r_info->difficulty);
	printf("Type: %s | ", r_info->type);
	printf("Cooking time: %d\n", r_info->time);
}

int main()
{
	hashtable_t *ht_recipes = NULL;
	struct RecipeInfo info_r;
	struct RecipeInfo *p_infoRecipe;

	while (1) {
		char command[MAX_STRING_SIZE];

		scanf("%s", command);
		if (strncmp(command, "create_ht", 9) == 0) {
			ht_recipes = ht_create(HMAX, hash_function_string,
				compare_function_strings, key_val_free_function);

		} else if (strncmp(command, "add_recipe", 10) == 0) {
			scanf("%s %s %s %d", info_r.name, info_r.difficulty, info_r.type, &info_r.time);

			if (!ht_recipes) {
				printf("Create hashtable first.\n");
			} else {
				ht_put(ht_recipes, info_r.name, strlen(info_r.name) + 1,
					&info_r, sizeof(info_r));
			}
			
		} else if (strncmp(command, "print_recipe", 12) == 0) {
			char name[MAX_STRING_SIZE];

			scanf("%s", name);

			if (!ht_recipes) {
				printf("Create hashtable first.\n");
			} else {
				p_infoRecipe = ht_get(ht_recipes, name);
				print_recipe(p_infoRecipe);
			}

		} else if (strncmp(command, "check_recipe", 12) == 0) {
			char name[MAX_STRING_SIZE];

			scanf("%s", name);
			if (!ht_recipes) {
				printf("Create hashtable first.\n");
			} else if(ht_has_key(ht_recipes, name)) {
				printf("Recipe %s exists.\n", name);
			} else {
				printf("Recipe %s doesn't exist.\n", name);
			}

		} else if (strncmp(command, "remove_recipe", 13) == 0) {
			char name[MAX_STRING_SIZE];

			scanf("%s", name);
			if (!ht_recipes) {
				printf("Create hashtable first.\n");
			} else {
				ht_remove_entry(ht_recipes, name);
			}

		} else if (strncmp(command, "free", 4) == 0) {
			if (!ht_recipes) {
				printf("Create hashtable first.\n");
			} else {
				ht_free(ht_recipes);
			}
			break;
		}
	}

	return 0;
}
