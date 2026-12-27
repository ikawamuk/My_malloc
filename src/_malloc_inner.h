#ifndef _MALLOC_INNER_H
# define _MALLOC_INNER_H

# include <stddef.h>
# include <stdalign.h>

# define HEADER_SIZE offsetof(t_chunk, payload)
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

#endif
