#include "ft_malloc.h"
#include "libft/libft.h"

int	print_hello(void) {

	ft_printf("BEFORE MALLOC\n");
	show_malloc_bin();
	
	char	*str = ft_malloc(sizeof(char) * 7);
	ft_printf("AFTER MALLOC\n");
	show_malloc_bin();
	if (!str) {
		int err = g_ft_errno;
		ft_write(2, "memory allocation failed\n", 25);
		ft_write(2, ft_strerror(err), ft_strlen(ft_strerror(err)));
		ft_write(2, "\n", 1);
		return (-1);
	}
	ft_strcpy(str, "hello\n");
	ft_write(1, str, 6);
	
	ft_printf("BEFORE FREE\n");
	show_malloc_bin();

	ft_free(str);

	ft_printf("AFTER FREE\n");
	show_malloc_bin();
	return (0);
}

static char	*_strdup(const char *s)
{
	t_size	len;
	char	*dest;

	len = ft_strlen(s);
	dest = ft_malloc(len + 1);
	if (!dest)
		return (FT_NULL);
	return (ft_strcpy(dest, s));
}

void	run1() {
		ft_printf("L0:\n");
	show_malloc_bin();

	ft_printf("L1:\n");
	char	*hello = _strdup("hello\n");
	show_malloc_bin();

	ft_write(1, hello, 6);

	ft_printf("L2:\n");
	ft_free(hello);
	show_malloc_bin();

	ft_printf("L3:\n");
	hello = _strdup("hello\n");
	show_malloc_bin();

	ft_write(1, hello, 6);

	ft_printf("L4:\n");
	char	*bye = _strdup("bye\n");
	show_malloc_bin();

	ft_write(1, bye, 4);

	ft_printf("L5:\n");
	ft_free(hello);
	show_malloc_bin();

	ft_printf("L6:\n");
	ft_free(bye);
	show_malloc_bin();
}

int	main(void) {
	void *p = ft_malloc(1024);
	ft_free(p);

	void *a = ft_malloc(128);
	void *b = ft_malloc(128);
	void *c = ft_malloc(128);

	ft_printf("a: %p\n", a);
	ft_printf("b: %p\n", b);
	ft_printf("c: %p\n", c);

	show_malloc_bin();
	return (0);
}
