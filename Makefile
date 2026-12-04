NAME     := push_swap

CC       := cc
CFLAGS   := -Wall -Wextra -Werror -g

SRCS     := push_swap.c \
            ft_parser.c \
            ft_validator.c \
            ft_compute_disorder.c \
            ft_context_utils.c \
			stack_utils.c \
			swap_ops.c \
			push_ops.c \
			ft_machine_func.c \
            rotations_ops.c \
            reverse_rotations_ops.c \
            ft_machine_utils.c \
            ft_normalize.c \
            ft_stats_utils.c \
			complex_sort.c \
			complex_sort_utils.c \
			adaptive_sort.c \
			ft_calloc.c \
			bench.c \
            bench_utils.c \
            ft_medium_sort.c \
            ft_simple_sort.c \
            ft_apply_rot.c \
            ft_push_chunk.c \
            ft_sort_three.c \
            ft_target.c

BONUS_SRCS := checker_bonus.c \
			  ft_calloc_bonus.c \
			  ft_context_utils_bonus.c \
			  ft_machine_utils_bonus.c \
			  ft_parser_bonus.c \
			  ft_stack_utils_bonus.c \
			  ft_validator_bonus.c \
			  get_next_line_bonus.c \
			  get_next_line_utils_bonus.c \
			  swap_ops_bonus.c \
			  push_ops_bonus.c \
			  reverse_rotations_ops_bonus.c \
			  rotations_ops_bonus.c \
			  ft_machine_func_bonus.c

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
