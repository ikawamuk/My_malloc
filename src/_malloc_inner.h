#ifndef _MALLOC_INNER_H
# define _MALLOC_INNER_H

# include <stddef.h>
# include <stdalign.h>

# define HEADER_SIZE offsetof(t_chunk, payload)
# define FOOTER_SIZE sizeof(size_t)
# define ALIGNMENT_SIZE alignof(max_align_t)
# define PAGE_SIZE (size_t)sysconf(_SC_PAGESIZE)

typedef struct s_chunk {
	size_t								chunk_size;
	bool								is_used;
	struct s_chunk						*next;
	alignas(max_align_t) unsigned char	payload[];
}	t_chunk;

typedef struct s_bin {
	t_chunk	*head;
}	t_bin;

typedef struct s_malloc_stats {
	size_t	heap_size;
	size_t	malloc_calls;
	size_t	mmap_calls;
	size_t	chunk_count;
	size_t	split_count;
	size_t	search_steps;
	size_t	max_search_steps;
} t_malloc_stats;

#endif
