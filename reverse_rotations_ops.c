/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotations_ops.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 17:06:04 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/08 16:17:57 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

uint8_t	reverse_rotate_a(t_stack **stack_a)
{
	if ((*stack_a)->size > 0)
		(*stack_a)->head = (*stack_a)->head->prev;
	return (8);
}

uint8_t	reverse_rotate_b(t_stack **stack_b)
{
	if ((*stack_b)->size > 0)
		(*stack_b)->head = (*stack_b)->head->prev;
	return (9);
}

uint8_t	reverse_rotate_stack(t_stack **stack_a, t_stack **stack_b)
{
	reverse_rotate_a(stack_a);
	reverse_rotate_b(stack_b);
	return (10);
}
