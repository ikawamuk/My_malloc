NAME	:=	libft_malloc_$(HOSTTYPE).so
CC		:=	clang
CFLAGS	:=	-Wall -Wextra -Werror



SRCS	:=	main.c \
			$(addprefix $(SRCDIR),\
				malloc.c \
			)

OBJS	:=	OBJS = $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))

SRCDIR	:=	src
OBJDIR	:=	obj



ifeq ($(HOSTTYPE),)
HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

all: $(NAME)

$(NAME): $(OBJS)

$(OBJS): $(SRCS)
	$(CC) $(CFLAGS) $< -o $@

clean:

fclean:

re:

.PHONY: all claen fclean re
