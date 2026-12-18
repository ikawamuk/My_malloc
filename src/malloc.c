#include <stddef.h>
#include <stdbool.h>
#include <sys/mman.h>
#include "libft/libft.h"

typedef struct s_chunk {
	size_t			chunk_size;
	struct s_chunk	*next;
	unsigned char	payload[];
}	t_chunk;

# define HEADER_SIZE offsetof(t_chunk, payload)

typedef struct s_bin {
	t_chunk	*list_head;
}	t_bin;

static t_bin	bin = {0};

void	show_bin(void) {
	if (!bin.list_head) {
		ft_printf("No node on bin\n");
		return ;
	}
	for (t_chunk *cur = bin.list_head; cur; cur = cur->next) {
		ft_printf("[ADDRESS]%p : %u bytes\n", cur, cur->chunk_size);
	}
}

#include <unistd.h>
static size_t align_page(size_t size)
{
	size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
	return ((size + page_size - 1) / page_size * page_size);
}

size_t get_ft_malloc_heap_size(void)
{
	size_t total = 0;
	for (t_chunk *cur = bin.list_head; cur; cur = cur->next) {
		total += align_page(cur->chunk_size);
	}
	return (total);
}

void	*ft_malloc(size_t size) {
	if (!bin.list_head) {
		bin.list_head = mmap(NULL, size + HEADER_SIZE, PROT_READ | PROT_WRITE,
			MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
		if (bin.list_head == MAP_FAILED) {
			g_ft_errno = FT_ENOMEM;
			return (NULL);
		}
		// ft_printf("MAPPED: %p : %u bytes\n", bin.list_head, size + HEADER_SIZE);
		bin.list_head->chunk_size = size + HEADER_SIZE;
		bin.list_head->next = NULL;
		return (bin.list_head->payload);
	}
	t_chunk	*cur = bin.list_head;
	while (cur->next) {
		cur = cur->next;
	}
	cur->next = mmap(NULL, size + HEADER_SIZE, PROT_READ | PROT_WRITE,
		MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (cur->next == MAP_FAILED) {
		g_ft_errno = FT_ENOMEM;
		return (NULL);
	}
	// ft_printf("MAPPED: %p : %u bytes\n", cur->next, size + HEADER_SIZE);
	cur->next->chunk_size = size + HEADER_SIZE;
	cur->next->next = NULL;
	return (cur->next->payload);
}

void	ft_free(void *ptr) {
	if (!ptr) return ;
	t_chunk	*prev = bin.list_head;
	if ((char *)prev == (char *)ptr - HEADER_SIZE) {
		bin.list_head = prev->next;
		// ft_printf("UNMAPPED: %p : %u bytes\n", prev, prev->chunk_size);
		munmap(prev, prev->chunk_size);
		return ;
	}
	t_chunk	*cur = prev->next;
	while ((char *)ptr - HEADER_SIZE != (char *)cur) {
		prev = cur;
		cur = cur->next;
	}
	prev->next = cur->next;
	// ft_printf("UNMAPPED: %p : %u bytes\n", cur, cur->chunk_size);
	munmap(cur, cur->chunk_size);
	return ;
}
