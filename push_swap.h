/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:47:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/07 10:25:54 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stddef.h>
# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>

typedef uint64_t __attribute__((may_alias, aligned(1)))	t_u64;

# ifndef SPLIT_MAX_PCT
#  define SPLIT_MAX_PCT 63
# endif

# ifndef SPLIT_MID_PCT
#  define SPLIT_MID_PCT 25
# endif

typedef enum e_strat
{
	NONE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}					t_strat;

typedef struct s_context
{
	int32_t			*arr;
	uint32_t		*rank;
	size_t			size;
	size_t			capacity;
	t_strat			strategy;
	uint8_t			has_bench;
	uint8_t			in_tail;
}					t_context;

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	COUNT
}					t_op;

typedef struct s_stats
{
	t_op			*ops;
	size_t			size;
	size_t			capacity;
	uint32_t		count[COUNT];
	float			disorder;
}					t_stats;

typedef struct s_node
{
	int32_t			value;
	struct s_node	*next;
	struct s_node	*prev;
}					t_node;

typedef struct s_stack
{
	t_node			*head;
	size_t			size;
}					t_stack;

typedef enum e_loc
{
	TOP_A,
	BOTTOM_A,
	TOP_B,
	BOTTOM_B
}					t_loc;

typedef struct s_partition
{
	t_loc			loc;
	int32_t			lo;
	size_t			size;
}					t_partition;

typedef struct s_split
{
	t_partition		min;
	t_partition		mid;
	t_partition		max;
}					t_split;

typedef struct s_machine
{
	int32_t			*input;
	size_t			input_size;
	t_stack			*a;
	t_stack			*b;
	t_stats			stats;
}					t_machine;

typedef struct s_candidate
{
	size_t			best_b;
	ssize_t			best_da;
	ssize_t			best_db;
	int32_t			best_cost;
}					t_candidate;

// init and stack operations
void				free_all(t_stack **a, t_stack **b, t_context *ctx,
						t_machine *machine);
void				*ft_calloc(size_t nmemb, size_t size);
float				ft_compute_disorder(t_context *ctx);
uint8_t				ft_init_context(t_context *context);
uint8_t				ft_grow_context_arr(t_context *context);
uint8_t				ft_validator(t_context *args);
uint8_t				ft_parser(const char **av, int32_t ac, t_context *out);
t_stack				*stack_init(t_context *ctx);
void				push_stack(t_stack **stack, t_node *node);
t_node				*pop_stack(t_stack **stack);
void				free_stack(t_stack **t_stack);
uint8_t				ft_normalizer(const int32_t *arr, uint32_t **ranked,
						size_t size);

// swap operations
uint8_t				swap_a(t_stack **stack_a);
uint8_t				swap_b(t_stack **stack_b);
uint8_t				swap_stack(t_stack **stack_a, t_stack **t_stack_b);

// push operations;
uint8_t				push_a(t_stack **stack_a, t_stack **stack_b);
uint8_t				push_b(t_stack **stack_b, t_stack **stack_a);

// rotate operations
uint8_t				rotate_a(t_stack **stack_a);
uint8_t				rotate_b(t_stack **stack_b);
uint8_t				rotate_stack(t_stack **stack_a, t_stack **stack_b);

// reverse rotate operations
uint8_t				reverse_rotate_a(t_stack **stack_a);
uint8_t				reverse_rotate_b(t_stack **stack_b);
uint8_t				reverse_rotate_stack(t_stack **stack_a, t_stack **stack_b);

// machine functinalities
uint8_t				ft_init_machine(t_machine *machine, t_stack *a, t_stack *b,
						t_context *ctx);
t_node				*ft_stack_at(t_stack *stack, size_t index);
void				ft_machine_apply(t_machine *machine, t_op op);
void				ft_machine_undo(t_machine *machine, int32_t k);
uint8_t				ft_machine_is_sorted(t_machine *machine);

// stats functionalities
uint8_t				ft_init_stats(t_stats *stats, t_context *ctx);
uint8_t				ft_grow_stats_op_arr(t_stats *stats);
uint8_t				ft_stats_push_op(t_stats *stats, t_op op);
void				ft_print_ops(t_stats *stats);

// complex sort utils
int32_t				loc_value(t_machine *machine, t_loc loc);
void				move_from_to(t_machine *machine, t_loc from, t_loc to);

// sort utils
void				adaptive_sort(t_machine *machine, t_context *ctx);
void				complex_sort(t_machine *machine);

// sort utils
void				ft_apply_rot(t_machine *m, ssize_t da, ssize_t db);
int32_t				ft_value(int32_t value, uint8_t is_descending);
ssize_t				ft_distance(size_t i, size_t size);
size_t				ft_target(t_stack *stack, int32_t value, uint8_t desc);
void				ft_sort_three(t_machine *machine);
uint8_t				ft_push_chunk(t_machine *m, int32_t lo, int32_t hi);
void				ft_pull_back(t_machine *m);
void				ft_mutate(t_machine *machine, t_op op);
int32_t				ft_calc_cost(ssize_t da, ssize_t db);

// sort functions
void				ft_simple_sort(t_machine *machine);
void				ft_medium_sort(t_machine *machine);
void				ft_apply_simple(t_machine *machine);

// benchmarking
void				ft_bench(t_strat strat, t_stats stats);
void				ft_putnbr_fd(int n, int fd);
void				display_disorder(float disorder);
void				display_adaptive(t_stats stats);
void				display_strat(t_strat strat, t_stats stats);
void				display_op_count(t_stats stats);
void				ft_ops(t_stats stats);

#endif