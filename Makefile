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
			src/ft_machine_func.c \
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
            src/bench_utils.c \
            src/ft_medium_sort.c \
            src/ft_simple_sort.c \
            src/ft_apply_rot.c \
            src/ft_push_chunk.c \
            src/ft_sort_three.c \
            src/ft_target.c

BONUS_SRCS :=	src/checker/checker_bonus.c \
				src/checker/ft_calloc_bonus.c \
				src/checker/ft_context_utils_bonus.c \
				src/checker/ft_machine_utils_bonus.c \
				src/checker/ft_parser_bonus.c \
				src/checker/ft_stack_utils_bonus.c \
				src/checker/ft_validator_bonus.c \
				src/checker/get_next_line_bonus.c \
				src/checker/get_next_line_utils_bonus.c \
				src/checker/swap_ops_bonus.c \
				src/checker/push_ops_bonus.c \
				src/checker/reverse_rotations_ops_bonus.c \
				src/checker/rotations_ops_bonus.c

OBJS     := $(SRCS:.c=.o)
BONUS_OBJS := $(BONUS_SRCS:.c=.o)

all: $(NAME)

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)
	rm -f $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME)
	rm -f checker

re: fclean all

bonus: $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o checker

.PHONY: clean 
