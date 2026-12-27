#include <stdbool.h>
#include <sys/mman.h>
#include <unistd.h>
#include <assert.h>
#include "libft/libft.h"
#include "_malloc_inner.h"

static t_bin	bin = {0};
static size_t	g_heap_size = 0;

static void	adjust_size(size_t *size);
static int	new_chunk(t_chunk **new_chunk, size_t size);
static int	map_new_page(void **area, size_t size);
static void	set_default_header(t_chunk *chunk, size_t size);

void	*ft_malloc(size_t size) {
	t_chunk	**cur = &bin.head;
	adjust_size(&size);
	while (*cur) {
		if ((*cur)->is_used == false && (*cur)->chunk_size >= size) {
			(*cur)->is_used = true;
			return ((*cur)->payload);
		}
		cur = &(*cur)->next;
	}
	if (new_chunk(cur, size) < 0)
		return (NULL);
	return ((*cur)->payload);
}

void	ft_free(void *ptr) {
	if (!ptr) return ;
	t_chunk *chunk = (t_chunk *)((char *)ptr - HEADER_SIZE);
	chunk->is_used = false;
	return ;
}

static void	set_default_header(t_chunk *chunk, size_t size) {
	chunk->chunk_size = size;
	chunk->is_used = true;
	chunk->next = NULL;
}

static int	map_new_page(void **new_page_area, size_t page_aligned_size) {
	assert(page_aligned_size % PAGE_SIZE == 0);
	void	*mapped = mmap(NULL, page_aligned_size, PROT_READ | PROT_WRITE,
		MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (mapped == MAP_FAILED) {
		g_ft_errno = FT_ENOMEM;
		return (-1);
	}
	*new_page_area = mapped;
	g_heap_size += page_aligned_size;
	assert(g_heap_size % PAGE_SIZE == 0);
	return (0);
}

static int	new_chunk(t_chunk **new_chunk, size_t size) {
	void	*mapped_area;
	size_t	page_aligned_size = (size + PAGE_SIZE - 1) / PAGE_SIZE * PAGE_SIZE;
	if (map_new_page(&mapped_area, page_aligned_size) < 0)
		return (-1);
	*new_chunk = mapped_area;
	set_default_header(*new_chunk, page_aligned_size);

	if (page_aligned_size - size < HEADER_SIZE + ALIGNMENT_SIZE)
		return (0);
	
	t_chunk *chunk = *new_chunk;
	t_chunk *remainder = (t_chunk *)((char *)chunk + size);

	remainder->chunk_size = page_aligned_size - size;
	remainder->is_used = false;
	remainder->next = NULL;

	chunk->chunk_size = size;
	chunk->next = remainder;
	return (0);
}

static void	adjust_size(size_t *size) {
	*size += HEADER_SIZE;
	*size = ((*size + ALIGNMENT_SIZE - 1) / ALIGNMENT_SIZE) * ALIGNMENT_SIZE;
}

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
	return (g_heap_size);
}
