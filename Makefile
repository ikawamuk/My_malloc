ifeq ($(HOSTTYPE),)
HOSTTYPE	:=	$(shell uname -m)_$(shell uname -s)
endif

NAME		:=	libft_malloc_$(HOSTTYPE).so
CC			:=	clang
CFLAGS		:=	-Wall -Wextra -Werror -fPIC -O2 -g
BENCHFLAGS	:=	-fno-lto -fno-builtin

SRCDIR		:=	src
OBJDIR		:=	obj
TESTDIR		:=	test
BINDIR		:=	bin
LIBFTDIR	:=	libft/libft
LIBFT		:=	$(LIBFTDIR)/libft.a

CPPFLAGS	:=	-Iinclude -I$(LIBFTDIR)/include
LDFLAGS		:=	-shared -L$(LIBFTDIR)
LDLIBS		:=	-lft

SRCS	:=	$(addprefix $(SRCDIR)/,\
			malloc.c \
		)

OBJS	:=	$(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))


TEST_LDFLAGS	:=	-L. -lft_malloc_$(HOSTTYPE) \
				-Wl,-rpath,'$$ORIGIN/..' \
				-L$(LIBFTDIR) -lft

BENCH_LOGDIR	:= benchmarks
BENCH_LOG		:= $(BENCH_LOGDIR)/$(shell date +%Y%m%d_%H%M%S)_$(shell git rev-parse --short HEAD).log

SHELL := /bin/bash

all: $(NAME)

run: $(BINDIR)/main
	./$(BINDIR)/main

throughput: $(BINDIR)/malloc_throughput
	@echo "[throughput]"
	@./$(BINDIR)/malloc_throughput

utilization: $(BINDIR)/malloc_utilization
	@echo "[utilization]"
	@./$(BINDIR)/malloc_utilization

bench: re
	@mkdir -p $(BENCH_LOGDIR)
	@set -o pipefail; { \
		echo "Date: $$(date -Iseconds)"; \
		echo "Commit: $$(git rev-parse HEAD)"; \
		echo "Compiler: $(CC)"; \
		echo "Flags: $(CFLAGS) $(BENCHFLAGS)"; \
		echo ""; \
		$(MAKE) --no-print-directory throughput utilization; \
	} 2>&1 | tee $(BENCH_LOG)

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFTDIR)

# Main
$(BINDIR)/main: main.c $(NAME)
	@mkdir -p $(BINDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(TEST_LDFLAGS) -o $@

# Benchmarks
$(BINDIR)/malloc_%: $(TESTDIR)/malloc_%.c $(NAME)
	@mkdir -p $(BINDIR)
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(BENCHFLAGS) \
		$< $(TEST_LDFLAGS) -o $@



.PHONY: all run throughput utilization bench clean fclean re
