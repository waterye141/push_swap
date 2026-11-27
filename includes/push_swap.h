/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:47:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 14:28:34 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>
# include <stddef.h>

typedef enum e_strat
{
	NONE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_strat;

typedef struct s_context
{
	int32_t	*arr;
	size_t	size;
	size_t	capacity;
	t_strat strategy;
	uint8_t has_bench;
	uint8_t in_tail;
}	t_context;

typedef struct s_node
{
	int32_t			value;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*head;
	size_t	size;
}	t_stack;

uint8_t ft_init_context(t_context* context);
uint8_t ft_grow_context_arr(t_context *context);
uint8_t	ft_validator(t_context *args);
uint8_t	ft_parser(const char **av, int32_t ac, t_context *out);
t_stack	*stack_init(t_context *ctx);
void	stack_push(t_stack **stack_a, int value);

#endif
