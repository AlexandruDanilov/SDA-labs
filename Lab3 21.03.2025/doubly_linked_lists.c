// Mare parte din cod e reciclata din lab2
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
    void* data; /* Pentru ca datele stocate sa poata avea orice tip, folosim un
                   pointer la void. */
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
 * Functie care trebuie apelata pentru alocarea si initializarea unei liste.
 * (Setare valori initiale pentru campurile specifice structurii LinkedList).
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
 * Functia intoarce un pointer la nodul de pe pozitia n din lista.
 * Pozitiile din lista sunt indexate incepand cu 0 (i.e. primul nod din lista se
 * afla pe pozitia n=0). Daca n >= nr_noduri, atunci se intoarce nodul de pe
 * pozitia rezultata daca am "cicla" (posibil de mai multe ori) pe lista si am
 * trece de la ultimul nod, inapoi la primul si am continua de acolo. Cum putem
 * afla pozitia dorita fara sa simulam intreaga parcurgere?
 * Atentie: n>=0 (nu trebuie tratat cazul in care n este negativ).
 */
dll_node_t*
dll_get_nth_node(doubly_linked_list_t* list, unsigned int n)
{
	if (!list || !list->head) {
        printf("Lista este goală.\n");
        return NULL;
    }

    dll_node_t* current = list->head;
	int i = 0;

    while (current) {
		if (n == i) {
			printf("%d ", *(int*)(current->data));
		}
        i++; 
        current = current->next;
    }

    printf("\n");
}

/*
 * Pe baza datelor trimise prin pointerul new_data, se creeaza un nou nod care e
 * adaugat pe pozitia n a listei reprezentata de pointerul list. Pozitiile din
 * lista sunt indexate incepand cu 0 (i.e. primul nod din lista se afla pe
 * pozitia n=0). Cand indexam pozitiile nu "ciclam" pe lista circulara ca la
 * get, ci consideram nodurile in ordinea de la head la ultimul (adica acel nod
 * care pointeaza la head ca nod urmator in lista). Daca n >= nr_noduri, atunci
 * adaugam nodul nou la finalul listei.
 * Atentie: n>=0 (nu trebuie tratat cazul in care n este negativ).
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
 * Elimina nodul de pe pozitia n din lista al carei pointer este trimis ca
 * parametru. Pozitiile din lista se indexeaza de la 0 (i.e. primul nod din
 * lista se afla pe pozitia n=0). Functia intoarce un pointer spre acest nod
 * proaspat eliminat din lista. Daca n >= nr_noduri - 1, se elimina nodul de la
 * finalul listei. Este responsabilitatea apelantului sa elibereze memoria
 * acestui nod.
 * Atentie: n>=0 (nu trebuie tratat cazul in care n este negativ).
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
 * Procedura elibereaza memoria folosita de toate nodurile din lista, iar la
 * sfarsit, elibereaza memoria folosita de structura lista.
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
 * Atentie! Aceasta functie poate fi apelata doar pe liste ale caror noduri STIM
 * ca stocheaza int-uri. Functia afiseaza toate valorile int stocate in nodurile
 * din lista separate printr-un spatiu, incepand de la primul nod din lista.
 */
void
dll_print_int_list(doubly_linked_list_t* list)
{
	if (!list || !list->head) {
        printf("Lista este goală.\n");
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
 * Atentie! Aceasta functie poate fi apelata doar pe liste ale caror noduri STIM
 * ca stocheaza string-uri. Functia afiseaza toate string-urile stocate in
 * nodurile din lista separate printr-un spatiu, incepand de la primul nod din lista.
 */
void
dll_print_string_list(doubly_linked_list_t* list)
{
	if (!list || !list->head) {
        printf("Lista este goală.\n");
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
