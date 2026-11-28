/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:24:35 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/28 11:08:40 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

uint8_t	push_a(t_stack **stack_a, t_stack **stack_b)
{
	t_node	*node;

	if ((*stack_b)->size == 0)
		return (3);
	node = (*stack_b)->head;
	pop_stack(stack_b);
	push_stack(stack_a, node);
	return (3);
}

uint8_t	push_b(t_stack **stack_b, t_stack **stack_a)
{
	t_node	*node;

	if ((*stack_a)->size == 0)
		return (4);
	node = (*stack_a)->head;
	pop_stack(stack_a);
	push_stack(stack_b, node);
	return (4);
}
