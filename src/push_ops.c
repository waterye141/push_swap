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
	if ((*stack_b)->size == 0)
		return (4);
	push_stack(stack_a, pop_stack(stack_b));
	return (4);
}

uint8_t	push_b(t_stack **stack_b, t_stack **stack_a)
{
	if ((*stack_a)->size == 0)
		return (4);
	push_stack(stack_b, pop_stack(stack_a));
	return (4);
}
