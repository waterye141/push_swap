/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:47:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/07 14:34:41 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_BONUS_H
# define PUSH_SWAP_BONUS_H

# include <stddef.h>
# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_context
{
	int32_t			*arr;
	uint32_t		*rank;
	size_t			size;
	size_t			capacity;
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

typedef struct s_machine
{
	int32_t			*input;
	size_t			input_size;
	t_stack			*a;
	t_stack			*b;
}					t_machine;

// init and stack operations
void				*ft_calloc(size_t nmemb, size_t size);
uint8_t				init_context(t_context *context);
uint8_t				ft_grow_context_arr(t_context *context);
uint8_t				ft_validator(t_context *args);
uint8_t				ft_parser(const char **av, int32_t ac, t_context *out);
t_stack				*stack_init(t_context *ctx);
void				push_stack(t_stack **stack, t_node *node);
t_node				*pop_stack(t_stack **stack);
void				free_stack(t_stack **t_stack);
void				free_all(t_stack **a, t_stack **b, t_context *ctx,
						t_machine *machine);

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
uint8_t				ft_machine_apply(t_machine *machine, t_op op);
uint8_t				ft_machine_is_sorted(t_machine *machine);

// get_next_line for reading instructions

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char				*get_next_line(int fd);
size_t				ft_strlen(const char *s);
int					find_newline(char *s);
char				*ft_strjoin(char *s1, char *s2);
char				*extract_line(char *s, int end);
char				*ft_substr(char *str, unsigned int start);
void				ft_memcpy(void *dst, void *src, size_t len);

#endif
