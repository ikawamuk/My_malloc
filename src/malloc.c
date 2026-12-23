#include <stddef.h>
#include <stdbool.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdalign.h>
#include <assert.h>
#include "libft/libft.h"

typedef struct s_chunk {
	size_t								chunk_size;
	bool								is_used;
	struct s_chunk						*next;
	alignas(max_align_t) unsigned char	payload[];
}	t_chunk;

# define HEADER_SIZE offsetof(t_chunk, payload)
#define ALIGNMENT_SIZE alignof(max_align_t)

typedef struct s_bin {
	t_chunk	dummy_head;
}	t_bin;

static t_bin	bin = {0};

/*
	debugging
*/

void	show_bin(void) {
	if (!bin.dummy_head.next) {
		ft_printf("No node on bin\n");
		return ;
	}
	for (t_chunk *cur = bin.dummy_head.next; cur; cur = cur->next) {
		ft_printf("[ADDRESS]%p : %u bytes : ", cur, cur->chunk_size);
		if (cur->is_used)
			ft_printf("allocated\n");
		else
			ft_printf("freed\n");
	}
}

static size_t	g_heap_size = 0;

static size_t	align_page(size_t size) {
	size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
	return ((size + page_size - 1) / page_size * page_size);
}

size_t get_ft_malloc_heap_size(void)
{
	return (g_heap_size);
}

/*
	impl
*/

static void	set_default_header(t_chunk *chunk, size_t size) {
	chunk->chunk_size = size;
	chunk->is_used = true;
	chunk->next = NULL;
}

static int	map_new_page(t_chunk **new_chunk, size_t size) {
	*new_chunk = mmap(NULL, size, PROT_READ | PROT_WRITE,
		MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (*new_chunk == MAP_FAILED) {
		g_ft_errno = FT_ENOMEM;
		return (-1);
	}
	g_heap_size += align_page(size);
	set_default_header(*new_chunk, size);
	return (0);
}


static void	adjust_size(size_t *size) {
	*size += HEADER_SIZE;
	*size = ((*size + ALIGNMENT_SIZE - 1) / ALIGNMENT_SIZE) * ALIGNMENT_SIZE;
}
void	*ft_malloc(size_t size) {
	t_chunk	*cur = &bin.dummy_head;
	while (cur->next) {
		cur = cur->next;
	}
	adjust_size(&size);
	if (map_new_page(&cur->next, size) < 0)
		return (NULL);
	return (cur->next->payload);
}

void	ft_free(void *ptr) {
	if (!ptr) return ;
	t_chunk *chunk = (t_chunk *)((char *)ptr - HEADER_SIZE);
	chunk->is_used = false;
	return ;
}
