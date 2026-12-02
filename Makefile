NAME     := push_swap

CC       := cc
CFLAGS   := -Wall -Wextra -Werror -g -fsanitize=address,undefined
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
            src/greedy_insertion/ft_apply_simple.c \
            src/greedy_insertion/ft_sort_three.c \
            src/greedy.c
            #src/windowed-greedy-insertion/ft_apply_medium.c
            # src/simple.c \
            # src/medium.c \
            # src/complex.c \
            # src/adaptive.c \
            # src/bench.c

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
