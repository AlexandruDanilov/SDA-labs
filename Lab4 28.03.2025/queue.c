#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#define DIE(assertion, call_description)				\
	do {												\
		if (assertion) {								\
			fprintf(stderr, "(%s, %d): ",				\
					__FILE__, __LINE__);				\
			perror(call_description);					\
			exit(errno);								\
		}												\
	} while (0)

#define MAX_STRING_SIZE 64


/* ---------------------------------------- TODO: QUEUE IMPLEMENTATION ----------------------------------------------*/


typedef struct queue_t queue_t;
struct queue_t {
	/* Dimensiunea maxima a cozii */
	unsigned int max_size;
	/* Dimensiunea cozii */
	unsigned int size;
	/* Dimensiunea in octeti a tipului de date stocat in coada */
	unsigned int data_size;
	/* Indexul de la care se vor efectua operatiile de front si dequeue */
	unsigned int read_idx;
	/* Indexul de la care se vor efectua operatiile de enqueue */
	unsigned int write_idx;
	/* Bufferul ce stocheaza elementele cozii: array de void* */
	void **buff;
};

/*
 * Aloca memorie pentru o noua coada si o initializeaza
 */
queue_t *
q_create(unsigned int data_size, unsigned int max_size)
{
    queue_t *q = (queue_t *)malloc(sizeof(queue_t));
    if (!q) {
        return NULL;
    }

    q->max_size = max_size;
    q->size = 0;
    q->data_size = data_size;
    q->read_idx = 0;
    q->write_idx = 0;
    q->buff = (void **)malloc(max_size * sizeof(void *));
    if (!q->buff) {
        free(q);
        return NULL;
    }

    return q;
}

/*
 * Functia intoarce numarul de elemente din coada al carei pointer este trimis
 * ca parametru.
 */
unsigned int 
q_get_size(queue_t *q)
{
    return q->size;
}

unsigned int 
q_is_empty(queue_t *q)
{
    return q->size == 0;
}

/*
 * Functia intoarce primul element din coada, fara sa il elimine.
 */
void *
q_front(queue_t *q)
{
    if (q_is_empty(q))
        return NULL;
    return q->buff[q->read_idx];
}

int 
q_dequeue(queue_t *q)
{
    if (q_is_empty(q))
        return 0;
    
    free(q->buff[q->read_idx]);
    q->read_idx = (q->read_idx + 1) % q->max_size;
    q->size--;
    return 1;
}

/*
 * Functia introduce un nou element in coada. Se va intoarce 1 daca
 * operatia s-a efectuat cu succes (nu s-a atins dimensiunea maxima)
 * si 0 in caz contrar.
 */
int 
q_enqueue(queue_t *q, void *new_data)
{
    if (q->size == q->max_size)
        return 0;
    
    q->buff[q->write_idx] = malloc(q->data_size);
    if (!q->buff[q->write_idx]) {
        return 0;
    }
    memcpy(q->buff[q->write_idx], new_data, q->data_size);

    q->write_idx = (q->write_idx + 1) % q->max_size;
    q->size++;
    return 1;
}

/*
 * Functia elimina toate elementele din coada primita ca parametru.
 */

 void 
q_clear(queue_t *q)
{
    while (!q_is_empty(q)) {
        q_dequeue(q);
    }
}

/*
 * Functia elibereaza toata memoria ocupata de coada.
 */
void 
q_free(queue_t *q)
{
    q_clear(q);
    free(q->buff);
    free(q);
}



/*---------------------------------------- DO NOT MODIFY ----------------------------------------------*/

void safe_print(void *int_ptr)
{
	if (!int_ptr) {
		printf("NULL ");
	} else {
		int val = *(int *)int_ptr;
		printf("%d ", val);
	}
}

int main()
{
	int numbers[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	int test_number;

	queue_t *q = q_create(sizeof(int), 5); // Create a queue with max size 5

	scanf("%d", &test_number);

	switch (test_number) {
	case 0:
		printf("%d\n", q_is_empty(q)); // Expected: 1
		printf("%d\n", q_get_size(q)); // Expected: 0
		break;

	case 1:
		for (int i = 0; i < 5; i++) {
			printf("%d ", q_enqueue(q, &numbers[i])); // Expected: 1 1 1 1 1
		}
		printf("\n%d\n", q_get_size(q)); // Expected: 5
		break;

	case 2:
		for (int i = 0; i < 7; i++) {
			printf("%d ", q_enqueue(q, &numbers[i])); // Expected: 1 1 1 1 1 0 0
		}
		printf("\n");
		break;

	case 3:
		q_enqueue(q, &numbers[0]);
		safe_print(q_front(q));
		printf("\n"); // Expected: 0
		break;

	case 4:
		for (int i = 0; i < 5; i++) {
			q_enqueue(q, &numbers[i]);
		}

		for (int i = 0; i < 3; i++) {
			safe_print(q_front(q));
			printf("%d\n", q_dequeue(q));
		}
		// Expected: 0 1
		// 			 1 1
		// 			 2 1

		printf("%d\n", q_get_size(q)); // Expected: 2
		break;

	case 5:
		q_enqueue(q, &numbers[1]);
		printf("%d\n", q_is_empty(q)); // Expected: 0
		printf("%d\n", q_get_size(q)); // Expected: 1
		break;

	case 6:
		q_enqueue(q, &numbers[5]);
		q_enqueue(q, &numbers[6]);
		printf("%d\n", q_get_size(q)); // Expected: 2
		break;

	case 7:
		for (int i = 0; i < 4; i++) {
			q_enqueue(q, &numbers[i]);
		}
		printf("%d\n", q_enqueue(q, &numbers[4])); // Expected: 1

		q_clear(q);
		printf("%d\n", q_get_size(q)); // Expected: 0
		printf("%d\n", q_is_empty(q)); // Expected: 1
		break;

	case 8:
		printf("%d\n", q_enqueue(q, &numbers[5])); // Expected: 1
		q_enqueue(q, &numbers[6]);
		q_dequeue(q);
		q_dequeue(q);

		printf("%d\n", q_dequeue(q));  // Expected: 0
		printf("%d\n", q_is_empty(q)); // Expected: 1
		break;

	case 9:
		printf("%d\n", q_enqueue(q, &numbers[5])); // Expected: 1
		q_enqueue(q, &numbers[6]);
		q_clear(q);

		safe_print(q_front(q));
		printf("\n"); // Expected: NULL

		printf("%d\n", q_enqueue(q, &numbers[5])); // Expected: 1
		q_enqueue(q, &numbers[6]);
		q_dequeue(q);
		q_dequeue(q);

		safe_print(q_front(q));
		printf("\n"); // Expected: NULL
		break;

	default:
		break;
	}

	q_free(q);
	return 0;
}
