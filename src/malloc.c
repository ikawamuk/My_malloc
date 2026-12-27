#include <stdbool.h>
#include <sys/mman.h>
#include <unistd.h>
#include <assert.h>
#include "libft/libft.h"
#include "_malloc_inner.h"

static t_bin			bin = {0};
static t_malloc_stats	g_stats = {0};

static void	adjust_size(size_t *size);
static int	new_chunk(t_chunk **new_chunk, size_t size);
static int	map_new_page(void **area, size_t size);
static void	set_default_header(t_chunk *chunk, size_t size);
static void	split_chunk(t_chunk *chunk, size_t size);

void	*ft_malloc(size_t size) {
	++g_stats.malloc_calls;
	t_chunk	**cur = &bin.head;
	adjust_size(&size);
	size_t	steps = 0;
	while (*cur) {
		++steps;
		if ((*cur)->is_used == false && (*cur)->chunk_size >= size) {
			split_chunk(*cur, size);
			(*cur)->is_used = true;
			break ;
		}
		cur = &(*cur)->next;
	}
	g_stats.search_steps += steps;
	if (steps > g_stats.max_search_steps)
		g_stats.max_search_steps = steps;
	if (!*cur && new_chunk(cur, size) < 0)
		return (NULL);
	return ((*cur)->payload);
}

static void coalesce_next(t_chunk *chunk) {
	if (chunk->next == NULL
		|| chunk->next->is_used == true
		|| (char *)chunk + chunk->chunk_size != (char *)chunk->next)
		return ;
	chunk->chunk_size += chunk->next->chunk_size;
	chunk->next = chunk->next->next;
	g_stats.chunk_count--;
}

void	ft_free(void *ptr) {
	if (!ptr) return ;
	t_chunk *chunk = (t_chunk *)((char *)ptr - HEADER_SIZE);
	chunk->is_used = false;
	coalesce_next(chunk);
	return ;
}

static void	set_default_header(t_chunk *chunk, size_t size) {
	chunk->chunk_size = size;
	chunk->is_used = true;
	chunk->next = NULL;
}

static int	map_new_page(void **new_page_area, size_t page_aligned_size) {
	void	*mapped = mmap(NULL, page_aligned_size, PROT_READ | PROT_WRITE,
		MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (mapped == MAP_FAILED) {
		g_ft_errno = FT_ENOMEM;
		return (-1);
	}
	*new_page_area = mapped;
	g_stats.heap_size += page_aligned_size;
	g_stats.mmap_calls++;
	g_stats.chunk_count++;
	return (0);
}

static void	split_chunk(t_chunk *chunk, size_t size) {
	if (chunk->chunk_size < size
	|| chunk->chunk_size - size < HEADER_SIZE + ALIGNMENT_SIZE)
		return;
	g_stats.split_count++;
	g_stats.chunk_count++;
	t_chunk *remainder = (t_chunk *)((char *)chunk + size);

	remainder->chunk_size = chunk->chunk_size - size;
	remainder->is_used = false;
	remainder->next = chunk->next;

	chunk->chunk_size = size;
	chunk->next = remainder;
	return ;
}

static int	new_chunk(t_chunk **new_chunk, size_t size) {
	void	*mapped_area;
	size_t	page_aligned_size = (size + PAGE_SIZE - 1) / PAGE_SIZE * PAGE_SIZE;
	if (map_new_page(&mapped_area, page_aligned_size) < 0)
		return (-1);
	*new_chunk = mapped_area;
	set_default_header(*new_chunk, page_aligned_size);
	split_chunk(*new_chunk, size);
	return (0);
}

static void	adjust_size(size_t *size) {
	*size += HEADER_SIZE + FOOTER_SIZE;
	*size = ((*size + ALIGNMENT_SIZE - 1) / ALIGNMENT_SIZE) * ALIGNMENT_SIZE;
}

// static size_t *get_footer(t_chunk *chunk) {
// 	return ((size_t *)((char *)chunk
// 		+ chunk->chunk_size - FOOTER_SIZE));
// }

// static void set_footer(t_chunk *chunk) {
// 	*get_footer(chunk) = chunk->chunk_size;
// }

/*
	debugging
*/

void	show_malloc_bin(void) {
	if (!bin.head) {
		ft_printf("No node on bin\n");
		return ;
	}
	for (t_chunk *cur = bin.head; cur; cur = cur->next) {
		ft_printf("[ADDRESS]%p : %u bytes : ", cur, cur->chunk_size);
		if (cur->is_used)
			ft_printf("allocated\n");
		else
			ft_printf("freed\n");
	}
}

size_t get_ft_malloc_heap_size(void)
{
	return (g_stats.heap_size);
}

void reset_malloc_stats(void) {
	g_stats.malloc_calls = 0;
	g_stats.mmap_calls = 0;
	g_stats.split_count = 0;
	g_stats.search_steps = 0;
	g_stats.max_search_steps = 0;
}

#include <stdio.h>
void show_malloc_stats(void) {
	printf("Heap size:         %zu bytes\n", g_stats.heap_size);
	printf("Malloc calls:      %zu\n", g_stats.malloc_calls);
	printf("Mmap calls:        %zu\n", g_stats.mmap_calls);
	printf("Chunk count:       %zu\n", g_stats.chunk_count);
	printf("Split count:       %zu\n", g_stats.split_count);
	printf("Search steps:      %zu\n", g_stats.search_steps);
	printf("Max search steps:  %zu\n", g_stats.max_search_steps);
	printf("Avg search steps:  %.2f\n",
		g_stats.malloc_calls
		? (double)g_stats.search_steps / g_stats.malloc_calls
		: 0.0);
}

