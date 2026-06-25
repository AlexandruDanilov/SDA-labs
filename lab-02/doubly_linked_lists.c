// Most of the code is reused from lab 01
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

#define MAX_STRING_SIZE 64

typedef struct dll_node_t dll_node_t;
struct dll_node_t
{
    void* data; /* To allow stored data to have any type, use a
                   void pointer. */
    dll_node_t *prev, *next;
};

typedef struct doubly_linked_list_t doubly_linked_list_t;
struct doubly_linked_list_t
{
    dll_node_t* head;
    unsigned int data_size;
    unsigned int size;
	dll_node_t* tail;
};  

/*
 * Function used to allocate and initialize a list.
 * (Set initial values for the LinkedList fields).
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
	if (!list || !list->head) {
        printf("The list is empty.\n");
        return NULL;
    }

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
 * Frees the memory used by all nodes in the list and then
 * frees the list structure.
 */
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
 * Note: call this function only for lists whose nodes are known
 * to store integers. The function prints all integer values stored in the nodes
 * of the list, separated by spaces, starting with the first node.
 */
void
dll_print_int_list(doubly_linked_list_t* list)
{
	if (!list || !list->head) {
        printf("The list is empty.\n");
        return;
    }

    dll_node_t* current = list->head;

    while (current) {
        printf("%d ", *(int*)(current->data)); 
        current = current->next;
    }

    printf("\n"); 

}

/*
 * Note: call this function only for lists whose nodes are known
 * to store strings. The function prints all strings stored in
 * nodurile of the list, separated by spaces, starting with the first node.
 */
void
dll_print_string_list(doubly_linked_list_t* list)
{
	if (!list || !list->head) {
        printf("The list is empty.\n");
        return;
    }

    dll_node_t* current = list->head;

    while (current) {
        printf("%s ", (char*)(current->data)); 
        current = current->next;
    }

    printf("\n"); 

}

int main() {
	doubly_linked_list_t *doublyLinkedList;
	int is_int = 0;
	int is_string = 0;
	while(1) {
		char command[16], added_elem[MAX_STRING_SIZE];
		long nr, pos;
		scanf("%s", command);
		if(strncmp(command, "create_str", 10) == 0){
			doublyLinkedList = dll_create(MAX_STRING_SIZE);
			is_string = 1;
		}
		if(strncmp(command, "create_int", 10) == 0){
			doublyLinkedList = dll_create(sizeof(int));
			is_int = 1;
		}
		if(strncmp(command, "add", 3) == 0){
			scanf("%ld", &pos);

			if(is_int) {
				scanf("%ld", &nr);
				dll_add_nth_node(doublyLinkedList, pos, &nr);
			} else if(is_string) {
				scanf("%s", added_elem);
				dll_add_nth_node(doublyLinkedList, pos, added_elem);
			} else {
				printf("Create a list before adding elements!\n");
				exit(0);
			}
		}
		if(strncmp(command, "remove", 6) == 0){
			if(!is_int && !is_string) {
				printf("Create a list before removing elements!\n");
				exit(0);
			}

			scanf("%ld", &pos);
			dll_node_t* removed = dll_remove_nth_node(doublyLinkedList, pos);
			free(removed->data);
			free(removed);
		}
		if(strncmp(command, "print", 5) == 0){
			if(!is_int && !is_string) {
				printf("Create a list before printing!\n");
				exit(0);
			}

			if(is_int == 1){
				dll_print_int_list(doublyLinkedList);
			}
			if(is_string == 1){
				dll_print_string_list(doublyLinkedList);
			}
		}
		if(strncmp(command, "free", 4) == 0){
			if(!is_int && !is_string) {
				printf("Create a list before freeing!\n");
				exit(0);
			}
			dll_free(&doublyLinkedList);
			break;
		}
	}
	return 0;
}
