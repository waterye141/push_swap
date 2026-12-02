NAME     := push_swap

CC       := cc
CFLAGS   := -Wall -Wextra -Werror -g #-fsanitize=address,undefined
INCLUDES := -I includes

SRCS     := src/push_swap.c \
            src/ft_parser.c \
            src/ft_validator.c \
            src/ft_compute_disorder.c \
            src/ft_context_utils.c \
			src/stack_utils.c \
			src/swap_ops.c \
			src/push_ops.c \
            src/rotations_ops.c \
            src/reverse_rotations_ops.c \
            src/ft_machine_utils.c \
            src/ft_normalize.c \
            src/ft_stats_utils.c \
			src/complex_sort.c \
			src/complex_sort_utils.c \
			src/adaptive_sort.c \
			src/ft_calloc.c \
			src/bench.c \
            src/greedy_insertion/ft_best_move.c \
            src/greedy_insertion/ft_apply_simple.c \
            src/greedy_insertion/ft_sort_three.c \
            src/greedy_insertion/ft_rotate.c \
            src/greedy_insertion/ft_target.c \

OBJS     := $(SRCS:.c=.o)

all: $(NAME)

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: clean 
