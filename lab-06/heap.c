/**
 * SDA 2025
 * Lab 06 - BST and Heap
 * Heap implementation
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* useful macro for handling error codes */
#define DIE(assertion, call_description)                                       \
	do {                                                                       \
		if (assertion) {                                                       \
			fprintf(stderr, "(%s, %d): ", __FILE__, __LINE__);                 \
			perror(call_description);                                          \
			exit(errno);                                                       \
		}                                                                      \
	} while (0)

/* Get the index of the parent */
#define GO_UP(x) (((x) - 1) >> 1)

/* Get the index of the left child */
#define GO_LEFT(x) (((x) << 1) + 1)

/* Get the index of the right child */
#define GO_RIGHT(x) (((x) << 1) + 2)

typedef struct {
	/* heap elements */
	void *arr;

	int size;
	int capacity;
	/* The size of the data stored in the heap */
	size_t data_size;
	/* function used for sorting the keys */
	int (*cmp)(const void *key1, const void *key2);
} heap_t;

/**
 * @brief Allocates memory for a new heap
 *
 * @param cmp_f Pointer to the compare function for the type stored
 * @param data_size Size in bytes of one element
 * @return Pointer to heap struct
 */
heap_t *heap_create(int (*cmp_f)(const void *, const void *), size_t data_size)
{
	heap_t *heap;

	heap = malloc(sizeof(*heap));
	DIE(heap == NULL, "heap malloc");

	heap_t heap_struct = (heap_t){.arr = malloc(5 * data_size),
								  .capacity = 5,
								  .data_size = data_size,
								  .size = 0,
								  .cmp = cmp_f};
	DIE(heap_struct.arr == NULL, "heap->arr malloc");
	*heap = heap_struct;
	return heap;
}

/**
 * Make sure the constraints in the heap are fulfilled at all times during
 * the insertion process. (arr[GO_UP(x)] > arr[x])
 */
static void __heap_insert_fix(heap_t *heap, int pos)
{
	int p = GO_UP(pos);
	char *arr = heap->arr;
	void *child = malloc(heap->data_size);
	void *parent = malloc(heap->data_size);

	while (pos > 0) {
		memcpy(child, &arr[pos * heap->data_size], heap->data_size);
		memcpy(parent, &arr[p * heap->data_size], heap->data_size);
		if (heap->cmp(parent, child) < 0)
			break;
		memcpy(&arr[pos * heap->data_size], parent, heap->data_size);
		memcpy(&arr[p * heap->data_size], child, heap->data_size);
		pos = p;
		p = GO_UP(pos);
	}
	free(child);
	free(parent);
}

/**
 * @brief Insert a new element in a heap
 *
 * @param heap The heap where to insert the new element
 * @param data The data to be inserted in heap
 */
void heap_insert(heap_t *heap, void *data)
{
	char *arr = heap->arr;

	memcpy(&arr[heap->size * heap->data_size], data, heap->data_size);
	__heap_insert_fix(heap, heap->size);

	heap->size++;
	if (heap->size == heap->capacity) {
		heap->capacity *= 2;

		heap->arr = realloc(heap->arr, heap->capacity * heap->data_size);
		DIE(heap->arr == NULL, "heap->arr realloc");
	}
}

/**
 * @brief Get the address of the top element
 *
 * @param heap The heap where to search for the top element
 * @return The address of the top element
 */
void *heap_top(heap_t *heap)
{
	if (heap->size == 0)
		return NULL;

	return heap->arr;
}

/**
 * Rebalance and/or reorder if needed.
 */
static void __heap_pop_fix(heap_t *heap, int pos)
{
	int largest = pos;
	int l = GO_LEFT(pos);
	int r = GO_RIGHT(pos);
	char *arr = heap->arr;
	void *parent = malloc(heap->data_size);
	void *left = malloc(heap->data_size);
	void *right = malloc(heap->data_size);

	while (1) {
		largest = pos;

		if (l < heap->size) {
			memcpy(left, &arr[l * heap->data_size], heap->data_size);
			memcpy(parent, &arr[largest * heap->data_size], heap->data_size);
			if (heap->cmp(left, parent) < 0)
				largest = l;
		}

		if (r < heap->size) {
			memcpy(right, &arr[r * heap->data_size], heap->data_size);
			memcpy(parent, &arr[largest * heap->data_size], heap->data_size);
			if (heap->cmp(right, parent) < 0)
				largest = r;
		}

		if (largest == pos)
			break;

		memcpy(parent, &arr[pos * heap->data_size], heap->data_size);
		memcpy(&arr[pos * heap->data_size], &arr[largest * heap->data_size],
			   heap->data_size);
		memcpy(&arr[largest * heap->data_size], parent, heap->data_size);

		pos = largest;
		l = GO_LEFT(pos);
		r = GO_RIGHT(pos);
	}

	free(parent);
	free(left);
	free(right);
}

/**
 * @brief Remove the top element
 *
 * @param heap The heap to remove the top element from
 */
void heap_pop(heap_t *heap)
{
	char *arr = heap->arr;

	memcpy(&arr[0], &arr[(heap->size - 1) * heap->data_size], heap->data_size);
	heap->size--;

	__heap_pop_fix(heap, 0);
}

/**
 * @brief Check if the heap is empty
 *
 * @param heap The heap to be checked
 * @return 1 if the heap is empty, 0 otherwise
 */
int heap_empty(heap_t *heap) { return heap->size <= 0; }

/**
 * @brief Free a heap
 *
 * @param heap the heap to be freed
 */
void heap_free(heap_t *heap)
{
	if (!heap)
		return;

	free(heap->arr);
	free(heap);
}

/* --- TEST CODE BEGINS HERE --- */

typedef struct {
	char name[32];
	int score;
} team_t;

char to_lower(char c)
{
	if ('A' <= c && c <= 'Z')
		return c + 0x20;
	return c;
}

int str_cmp(const void *k1, const void *k2)
{
	const char *key1 = k1;
	const char *key2 = k2;
	int rc, i, len;

	len = strlen(key1) < strlen(key2) ? strlen(key1) : strlen(key2);
	for (i = 0; i < len; ++i) {
		rc = to_lower(key1[i]) - to_lower(key2[i]);

		if (rc == 0)
			continue;
		return rc;
	}

	rc = to_lower(key1[i]) - to_lower(key2[i]);
	return rc;
}

int int_cmp(const void *k1, const void *k2)
{
	const int *key1 = k1;
	const int *key2 = k2;
	return *key1 - *key2;
}

int team_cmp(const void *k1, const void *k2)
{
	const team_t *key1 = k1;
	const team_t *key2 = k2;

	int score_diff = key2->score - key1->score;

	if (score_diff != 0)
		return score_diff;

	return str_cmp(key1->name, key2->name);
}

int main(void)
{
	heap_t *heap;
	int N = 0, task, is_team = 0;
	char buf[256];

	fgets(buf, 256, stdin);
	sscanf(buf, "%d %d\n", &N, &is_team);
	fflush(stdout);
	if (is_team)
		heap = heap_create(team_cmp, sizeof(team_t));
	else
		heap = heap_create(int_cmp, sizeof(int));

	while (N--) {
		fgets(buf, 256, stdin);
		sscanf(buf, "%d", &task);

		switch (task) {
		case 1:
			if (is_team) {
				team_t team;
				sscanf(buf + 2, "%s %d\n", team.name, &team.score);
				heap_insert(heap, &team);
			} else {
				int result;
				sscanf(buf + 2, "%d\n", &result);
				heap_insert(heap, &result);
			}
			break;
		case 2:
			if (!heap_empty(heap)) {
				if (is_team) {
					team_t *tmp_team = heap_top(heap);
					if(tmp_team)
						printf("%s %d\n", tmp_team->name, tmp_team->score);
				} else {
					int *tmp = heap_top(heap);
					if(tmp)
						printf("%d\n", *tmp);
				}
			}
			break;
		case 3:
			if (!heap_empty(heap)) {
				heap_pop(heap);
			}
			break;
		default:
			perror("Invalid task!");
		}
	}

	if (is_team) {
		/* Print teams in leaderboard order (reversed order) */
		while (!heap_empty(heap)) {
			team_t *tmp_team = heap_top(heap);
			if (tmp_team)
				printf("%s %d\n", tmp_team->name, tmp_team->score);
			heap_pop(heap);
		}
	} else {
		/* Print numbers in increasing order (reversed order) */
		while (!heap_empty(heap)) {
			int *tmp = heap_top(heap);
			if (tmp)
				printf("%d\n", *tmp);
			heap_pop(heap);
		}
	}

	heap_free(heap);

	return 0;
}
