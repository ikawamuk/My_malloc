#ifndef MALLOC_H
# define MALLOC_H

# include <stddef.h>

void	*ft_malloc(size_t size);
void	ft_free(void *ptr);

size_t	get_ft_malloc_heap_size(void);
void	show_malloc_bin(void);
void	show_malloc_stats(void);
void	reset_malloc_stats(void);

#endif
