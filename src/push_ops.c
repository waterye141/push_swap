/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:24:35 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 17:28:24 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

uint8_t	push_a(t_stack **stack_a, t_stack **stack_b)
{
	if ((*stack_b)->size == 0)
		return (3);
	(*stack_b)->head->prev->next = (*stack_b)->head->next;
	(*stack_b)->head->next->prev = (*stack_b)->head->prev;
	push_stack(stack_a, (*stack_b)->head);
	return (3);
}

uint8_t	push_b(t_stack **stack_b, t_stack **stack_a)
{
	if ((*stack_a)->size == 0)
		return (4);
	(*stack_a)->head->prev->next = (*stack_a)->head->next;
	(*stack_a)->head->next->prev = (*stack_a)->head->prev;
	push_stack(stack_b, (*stack_a)->head);
	return (4);
}
