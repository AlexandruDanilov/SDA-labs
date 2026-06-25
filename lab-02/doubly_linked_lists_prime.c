#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define DIE(assertion, call_description)				\
	do {								\
		if (assertion) {					\
			fprintf(stderr, "(%s, %d): ",			\
					__FILE__, __LINE__);		\
			perror(call_description);			\
			exit(errno);				        \
		}							\
	} while (0)

typedef struct dll_node_t
{
	void* data; /* To allow stored data to have any type, use a
				   void pointer. */
	struct dll_node_t *prev, *next;
} dll_node_t;

typedef struct doubly_linked_list_t
{
	dll_node_t* head;
	unsigned int data_size;
	unsigned int size;
    dll_node_t* tail;
} doubly_linked_list_t;

/*
 * Function used to allocate and initialize a list.
 * (Set initial values for the list fields).
 */
doubly_linked_list_t*
dll_create(unsigned int data_size)
{
	doubly_linked_list_t* list = (doubly_linked_list_t*)malloc(sizeof(doubly_linked_list_t));
    if (!list) {
        printf("Alloc failed");
        return NULL;
    } 
    list->head = NULL;
    list->data_size = data_size;
    list->size = 0;
    return list;
}

void dll_free_node(dll_node_t **node) {
    free((*node)->data);
    free((*node));
    *node = NULL;
}

void
dll_free(doubly_linked_list_t** pp_list)
{
	if (!pp_list) {
		return;
	}

	doubly_linked_list_t* list = *pp_list;
	dll_node_t* current = list->head;

	while (current) {
		dll_node_t* temp = current;
		current = current->next;
	    dll_free_node(&temp);
	}

	free(list);
}


/*
 * Returns a pointer to the node at position n in the list.
 * List positions are indexed starting from 0 (i.e. the first node in the list
 * is at position n=0). If n >= node_count, return the node at the
 * position obtained by wrapping around the list, possibly multiple times, and
 * continuing from the first node after the last. How can the
 * desired position be found without simulating the entire traversal?
 * Note: n >= 0, so negative values do not need to be handled.
 */
dll_node_t*
dll_get_nth_node(doubly_linked_list_t* list, unsigned int n)
{
    dll_node_t* current = list->head;
	int i = 0;

    while (current) {
		if (n == i) {
			printf("%d ", *(int*)(current->data));
            return current;
		}
        i++; 
        current = current->next;
    }

    printf("\n");
    return NULL;
}


/*
 * Creates a node from new_data and inserts it at zero-indexed position n.
 * Positions do not wrap around; an index past the list appends the node.
 */
void 
dll_add_nth_node(doubly_linked_list_t* list, unsigned int n, const void* new_data)
{
    if (!list) {
        return;
    }

    dll_node_t* new_node = (dll_node_t*)malloc(sizeof(dll_node_t));
    if (!new_node) {
        printf("Memory allocation failed\n");
        return;
    }

    new_node->data = malloc(list->data_size);
    if (!new_node->data) {
        printf("Memory allocation failed\n");
        free(new_node);
        return;
    }

    memcpy(new_node->data, new_data, list->data_size);
    new_node->next = NULL;
    new_node->prev = NULL;

    if (n == 0 || list->size == 0) {

		new_node->next = list->head;
        if (list->head) {
            list->head->prev = new_node;
        }
        list->head = new_node;

        if (list->size == 0) {
            list->tail = new_node;
        }
    } else {
        dll_node_t* prev = list->head;
        unsigned int pos = 0;

        while (pos < n - 1 && prev->next != NULL) {
            prev = prev->next;
            pos++;
        }

        new_node->next = prev->next;
        new_node->prev = prev;
        prev->next = new_node;

        if (new_node->next) {
            new_node->next->prev = new_node;
        } else {
            list->tail = new_node;
        }
    }

    list->size++;
}
/*
 * Removes the node at position n from the list. Positions are zero-indexed.
 * If n is outside the list, the final node is removed. The function returns
 * the detached node, whose memory must be freed by the caller.
 */
dll_node_t*
dll_remove_nth_node(doubly_linked_list_t* list, unsigned int n)
{
	if (!list || !list->head) {
        return NULL;
    }

    if (n >= list->size) {
        n = list->size - 1;
    }

    dll_node_t* current = list->head;

    if (n == 0) {
        list->head = list->head->next;

        if (list->head) {
            list->head->prev = NULL;
        } else {
            list->tail = NULL;
        }

        list->size--;
        return current; 
    }

    for (unsigned int i = 0; i < n - 1; i++) {
        current = current->next;
    }

    dll_node_t* remove = current->next;
    current->next = remove->next;

    if (remove->next) {
        remove->next->prev = current;
    } else {
        list->tail = current;
    }

    list->size--;
    return remove; 
}

/*
 * Returns the number of nodes in the list passed by pointer as a
 * parameter.
 */


/*
 * Frees the memory used by all nodes in the list and then
 * frees the list structure.
 */



/*
 * Note: call this function only for lists whose nodes are known
 * to store integers. The function prints all integer values stored in the nodes
 * of the linked list, separated by spaces.
 */
void
dll_print_int(doubly_linked_list_t* list)
{

    dll_node_t* current = list->head;

    while (current) {
        printf("%d ", *(int*)(current->data)); 
        current = current->next;
    }

    printf("\n"); 

}

/* 
 * Returns 1 if the given number is prime and 0 otherwise.
 * Example: the function returns 1 for 3 and 0 for 8.
 */
int 
is_prim(unsigned int n) 
{
    if (n < 2) {
        return 0;
    }
    for (unsigned int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

/*
 * Splits a doubly linked list into prime and non-prime values.
 */

 void 
 split_prime(doubly_linked_list_t* list, doubly_linked_list_t* prime_list, doubly_linked_list_t* rest_list) 
 {
    if (!list) {
        return;
    }

    dll_node_t* current = list->head;
    while (current) {
        int value = *(int*)(current->data);
        if (is_prim(value)) {
            dll_add_nth_node(prime_list, prime_list->size, &value);
        } else {
            dll_add_nth_node(rest_list, rest_list->size, &value);
        }
        current = current->next;
    }
}


int main()
{
    doubly_linked_list_t* list, *primes_list, *non_primes_list;

    long size;

    primes_list = dll_create(sizeof(int));
    non_primes_list = dll_create(sizeof(int));

    list = dll_create(sizeof(int));
    scanf("%ld", &size);

    long int curr_nr;
    for (int i = 0; i < size; ++i) {
        scanf("%ld", &curr_nr);
        dll_add_nth_node(list, size, &curr_nr);
    }

    split_prime(list, primes_list, non_primes_list);

    dll_print_int(primes_list);

    dll_print_int(non_primes_list);

    dll_free(&list);

    return 0;
}
