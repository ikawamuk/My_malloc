#include <time.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "ft_malloc.h"

#define DURATION_NS 10000000000ULL
#define MALLOC_SIZE 64

uint64_t	now_ns(void) {
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ((uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec);
}

int	test_fixed_size_throughput10(void *(*ml)(size_t), void (*fr)(void *)) {
	uint64_t	start = now_ns();
	uint64_t count = 0;

	while (now_ns() - start < DURATION_NS) {
		for (size_t i = 0; i < 1000; ++i) {
			void *ptr = ml(MALLOC_SIZE);
			fr(ptr);
		}
		count += 1000;
	}
	uint64_t elapsed = now_ns() - start;
	printf("fixed size throughput ");
	printf("Throughput:\t\t%.2f ops/sec\n", (double)count * 2 * 1e9 / elapsed);
	return (0);
}

#define BATCH_SIZE 1000
#define MAX_SIZE 100000

int	test_random_size_throughput10(void *(*ml)(size_t), void (*fr)(void *)) {
	size_t sizes[BATCH_SIZE];
	srand(42);
	for (size_t i = 0; i < BATCH_SIZE; ++i)
		sizes[i] = rand() % MAX_SIZE + 1;
	uint64_t	start = now_ns();
	uint64_t count = 0;

	while (now_ns() - start < DURATION_NS) {
		for (size_t i = 0; i < BATCH_SIZE; ++i) {
			void *ptr = ml(sizes[i]);
			if (!ptr)
				return (-1);
			fr(ptr);
		}
		count += BATCH_SIZE;
	}
	uint64_t elapsed = now_ns() - start;
	printf("random size throughput ");
	printf("Throughput:\t\t%.2f ops/sec\n", (double)count * 2 * 1e9 / elapsed);
	return (0);
}

#define SLOT_COUNT 1000

int test_random_lifetime_throughput10(void *(*ml)(size_t), void (*fr)(void *))
{
	void		*ptrs[SLOT_COUNT] = {0};
	size_t		indices[BATCH_SIZE];
	size_t		sizes[BATCH_SIZE];
	uint64_t	count = 0;

	srand(42);
	for (size_t i = 0; i < BATCH_SIZE; ++i) {
		indices[i] = rand() % SLOT_COUNT;
		sizes[i] = rand() % MAX_SIZE + 1;
	}
	uint64_t start = now_ns();
	while (now_ns() - start < DURATION_NS) {
		for (size_t i = 0; i < BATCH_SIZE; ++i) {
			size_t idx = indices[i];
			if (ptrs[idx]) {
				fr(ptrs[idx]);
				ptrs[idx] = NULL;
			} else {
				ptrs[idx] = ml(sizes[i]);
			}
			++count;
		}
	}
	uint64_t elapsed = now_ns() - start;
	for (size_t i = 0; i < SLOT_COUNT; ++i) {
		if (ptrs[i])
			fr(ptrs[i]);
	}
	printf("random lifetime throughput ");
	printf("Throughput:\t\t%.2f ops/sec\n", (double)count * 1e9 / elapsed);
	return (0);
}

int	main(void) {
	printf("malloc and free\n");
	reset_malloc_stats();
	test_fixed_size_throughput10(malloc, free);
	test_random_size_throughput10(malloc, free);
	test_random_lifetime_throughput10(malloc, free);

	printf("ft_malloc and ft_free\n");

	// reset_malloc_stats();
	test_fixed_size_throughput10(ft_malloc, ft_free);
	// show_malloc_stats();

	// reset_malloc_stats();
	test_random_size_throughput10(ft_malloc, ft_free);
	// show_malloc_stats();

	// reset_malloc_stats();
	test_random_lifetime_throughput10(ft_malloc, ft_free);
	// show_malloc_stats();
	return (0);
}
