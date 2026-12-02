NAME     := push_swap

CC       := cc
CFLAGS   := -Wall -Wextra -Werror -g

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
            src/greedy_utils/ft_apply_rot.c \
            src/greedy_utils/ft_cost.c \
            src/greedy_utils/ft_push_cheapest.c \
            src/greedy_utils/ft_push_window.c \
            src/greedy_utils/ft_sort_three.c \
            src/greedy_utils/ft_target.c \
            src/sort/ft_simple_sort.c \
            src/sort/ft_medium_sort.c

OBJS     := $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: clean 
