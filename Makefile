NAME	:=	libft_malloc_$(HOSTTYPE).so

ifeq ($(HOSTTYPE),)
HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

all:

clean:

fclean:

re:

.PHONY: all claen fclean re
