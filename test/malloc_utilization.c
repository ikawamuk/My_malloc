
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void	*ft_malloc(size_t size);
void	ft_free(void *ptr);

typedef struct s_allocated_memory {
	unsigned char	*ptr;
	size_t			size;
}	t_memory;

int	alloc_memory(struct s_allocated_memory *mem, size_t size, void *(*mal)(size_t)) {
	mem->ptr = mal(size);
	if (!mem->ptr) return (-1);
	mem->size = size;
	return (0);
}

#define DURATION_NS 10000000000ULL
#define BATCH_SIZE 10000
#define MAX_SIZE 4096
#define SLOT_COUNT 1000

int test_utilization(void *(*ml)(size_t), void (*fr)(void *), size_t (*heap_size)(void)) {
	t_memory	mems[SLOT_COUNT] = {0};
	size_t		indices[BATCH_SIZE];
	size_t		sizes[BATCH_SIZE];
	uint64_t	count = 0;

	srand(42);
	for (size_t i = 0; i < BATCH_SIZE; ++i) {
		indices[i] = rand() % SLOT_COUNT;
		sizes[i] = rand() % MAX_SIZE + 1;
	}
	for (size_t i = 0; i < BATCH_SIZE; ++i) {
		size_t idx = indices[i];
		if (mems[idx].ptr) {
			fr(mems[idx].ptr);
			mems[idx].ptr = NULL;
			mems[idx].size = 0;
		} else {
			alloc_memory(&mems[idx], sizes[i], ml);
		}
		++count;
	}
	size_t	total_allocated_size = 0;
	for (size_t i = 0; i < SLOT_COUNT; ++i) {
		if (mems[i].ptr) {
			total_allocated_size += mems[i].size;
		}
	}
	size_t total_heap_size = heap_size();
	for (size_t i = 0; i < SLOT_COUNT; ++i) {
		if (mems[i].ptr) {
			fr(mems[i].ptr);
		}
	}
	printf("Requested:   %zu bytes\n", total_allocated_size);
	printf("Heap size:   %zu bytes\n", total_heap_size);
	printf("Utilization: %.2f%%\n", total_heap_size ? 100.0 * total_allocated_size / total_heap_size : 0.0);
	return (0);
}

#include <malloc.h>

size_t get_malloc_heap_size(void)
{
	struct mallinfo2 info = mallinfo2();
	return info.arena + info.hblkhd;
}

size_t get_ft_malloc_heap_size(void);

int	main(void) {
	printf("malloc and free\n");
	test_utilization(malloc, free, get_malloc_heap_size);
	printf("ft_malloc and ft_free\n");
	test_utilization(ft_malloc, ft_free, get_ft_malloc_heap_size);
	return (0);
}
