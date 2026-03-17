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
	void* data; /* Pentru ca datele stocate sa poata avea orice tip, folosim un
				   pointer la void. */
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
 * Functie care trebuie apelata pentru alocarea si initializarea unei liste.
 * (Setare valori initiale pentru campurile specifice structurii list).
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
 * Functia intoarce numarul de noduri din lista al carei pointer este trimis ca
 * parametru.
 */


/*
 * Procedura elibereaza memoria folosita de toate nodurile din lista, iar la
 * sfarsit, elibereaza memoria folosita de structura lista.
 */



/*
 * Atentie! Aceasta functie poate fi apelata doar pe liste ale caror noduri STIM
 * ca stocheaza int-uri. Functia afiseaza toate valorile int stocate in nodurile
 * din lista inlantuita separate printr-un spatiu.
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
 * Procedura returneaza 1 daca numarul primit este prim, respectiv 0, altfel.
 * Exemplu: pentru 3, functia va returna 1, iar pentru 8, va returna 0.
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
 * Procedura primește ca parametru un pointer la începutul unei liste dublu
 * înlănțuite și construiește două liste în care se vor afla toate elementele
 * prime, respectiv neprime.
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
