#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_STRING_SIZE	256
#define MIN(x, y) ((x) < (y) ? (x) : (y))

#define DIE(assertion, call_description)				\
	do {								\
		if (assertion) {					\
			fprintf(stderr, "(%s, %d): ",			\
					__FILE__, __LINE__);		\
			perror(call_description);			\
			exit(errno);				        \
		}							\
	} while (0)


/*------------------------------ DO NOT MODIFY : LINKED LIST SUPPORT -----------------------------------*/

typedef struct ll_node_t ll_node_t;
struct ll_node_t
{
    void* data;
    ll_node_t* next;
};

typedef struct linked_list_t linked_list_t;
struct linked_list_t
{
    ll_node_t* head;
    unsigned int data_size;
    unsigned int size;
};

linked_list_t *
ll_create(unsigned int data_size)
{
    linked_list_t* ll;

    ll = malloc(sizeof(*ll));
    DIE(ll == NULL, "ll_create malloc");

    ll->head = NULL;
    ll->data_size = data_size;
    ll->size = 0;

    return ll;
}

/*
 * Returns the node at zero-indexed position n. If n is outside the list,
 * returns the final node.
 */
ll_node_t* get_nth_node(linked_list_t* list, unsigned int n)
{
    if (!list) {
        return NULL;
    }

    unsigned int len = list->size - 1;
    unsigned int i;
    ll_node_t* node = list->head;

    n = MIN(n, len);

    for (i = 0; i < n; ++i) {
        node = node->next;
    }

    return node;
}

/*
 * Creates a node from new_data and inserts it at zero-indexed position n.
 * An index past the list appends the node.
 */
void
ll_add_nth_node(linked_list_t* list, unsigned int n, const void* new_data)
{
    ll_node_t *prev, *curr;
    ll_node_t* new_node;

    if (!list) {
        return;
    }

    if (n > list->size) {
        n = list->size;
    } else if (n < 0) {
        return;
    }

    curr = list->head;
    prev = NULL;
    while (n > 0) {
        prev = curr;
        curr = curr->next;
        --n;
    }

    new_node = malloc(sizeof(*new_node));
    DIE(new_node == NULL, "new_node malloc");
    new_node->data = malloc(list->data_size);
    DIE(new_node->data == NULL, "new_node->data malloc");
    memcpy(new_node->data, new_data, list->data_size);

    new_node->next = curr;
    if (prev == NULL) {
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
ll_node_t *
ll_remove_nth_node(linked_list_t* list, unsigned int n)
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
unsigned int
ll_get_size(linked_list_t* list)
{
     if (!list) {
        return 0;
    }

    return list->size;
}

/*
 * Frees every node and the list structure, then sets the caller's pointer
 * to NULL.
 */
void
ll_free(linked_list_t** pp_list)
{
    ll_node_t* curr_node;

    if (!pp_list || !*pp_list) {
        return;
    }

    while (ll_get_size(*pp_list) > 0) {
        curr_node = ll_remove_nth_node(*pp_list, 0);
        free(curr_node->data);
        curr_node->data = NULL;
        free(curr_node);
        curr_node = NULL;
    }

    free(*pp_list);
    *pp_list = NULL;
}

/*
 * Note: call this function only for lists whose nodes are known
 * to store integers. The function prints all integer values stored in the nodes
 * of the linked list, separated by spaces.
 */
void
ll_print_int(linked_list_t* list)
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
void
ll_print_string(linked_list_t* list)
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

/*---------------------------------- TODO: Stack implementation ----------------------------------------*/

typedef struct {
    linked_list_t *list;
} Stack;

Stack *
st_create(unsigned int data_size)
{
    Stack *st = malloc(sizeof(*st));
    st->list = ll_create(data_size);
    return st;
}

/*
 * Returns the number of elements in the stack passed
 * ca parameter.
 */
unsigned int
st_get_size(Stack *st)
{
    return ll_get_size(st->list);
}

/*
 * Returns 1 if the stack is empty and 0 otherwise.
 */

unsigned int
st_is_empty(Stack *st)
{
    if (st_get_size(st) == 0)
        return 1;
    return 0;
}

/*
 * Returns the top element of the stack passed
 * as a parameter without modifying it.
 */
void *
st_peek(Stack *st)
{
    if (!st || st_is_empty(st)) {
        return NULL;
    }
    return get_nth_node(st->list, 0)->data;
}

/*
 * Removes the top stack element and frees its memory.
 */
void
st_pop(Stack *st)
{

    if (!st || st_is_empty(st)) {
        return;
    }
    
    ll_node_t *node = ll_remove_nth_node(st->list, 0);
    free(node->data);
    free(node);
}

/*
 * Adds a new element from new_data to the top of the stack.
 */
void
st_push(Stack *st, void *new_data)
{
    if (!st) {
        return;
    }
    ll_add_nth_node(st->list, 0, new_data);
}

/*
 * Removes all elements from the stack passed
 * ca parameter.
 */
void
st_clear(Stack *st)
{
    while (!st_is_empty(st)) {
        st_pop(st);
    }
}

/*
 * Frees the memory used by all elements and then
 * frees the stack structure.
 */
void
st_free(Stack *st)
{
    st_clear(st);
    ll_free(&st->list);
    free(st);
}

/*---------------------------------------- DO NOT MODIFY ----------------------------------------------*/

int main()
{
    
    Stack *stack = NULL;
    int is_int = 0;
    int is_string = 0;

    while (1) {
        char command[MAX_STRING_SIZE], added_elem[MAX_STRING_SIZE];
        long nr;

        scanf("%s", command);

        if (strncmp(command, "create_stack_str", 16) == 0) {
            stack = st_create(MAX_STRING_SIZE);
            is_string = 1;
        }

        if (strncmp(command, "create_stack_int", 16) == 0) {
            stack = st_create(sizeof(int));
            is_int = 1;
        }

        if (strncmp(command, "push", 4) == 0) {
            if(is_int) {
                scanf("%ld", &nr);
                st_push(stack, &nr);
            } else if(is_string) {
                scanf("%s", added_elem);
                st_push(stack, added_elem);
            }
        }

        if (strncmp(command, "pop", 3) == 0) {
            st_pop(stack);
        }

        if (strncmp(command, "peek", 4) == 0) {
            void *data = st_peek(stack);
            if (!data) {
                continue;
            }

            if (is_int == 1) {
                int val = *(int *) data;
                printf("%d\n", val);
            }

            if (is_string == 1) {
                char *val_str = (char *) data;
                printf("%s\n", val_str);
            }
        }

        if (strncmp(command, "empty", 5) == 0) {

            if (st_is_empty(stack)) {
                printf("empty\n");
            } else {
                printf("not empty\n");
            }
        }

        if (strncmp(command, "free", 4) == 0) {
            st_clear(stack);
            st_free(stack);
            break;
        }
    }

    return 0;
}
