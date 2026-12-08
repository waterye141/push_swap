/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotations_ops_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/08 16:05:56 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

uint8_t	rotate_a(t_stack **stack_a)
{
	if ((*stack_a)->size > 1)
		(*stack_a)->head = (*stack_a)->head->next;
	return (5);
}

uint8_t	rotate_b(t_stack **stack_b)
{
	if ((*stack_b)->size > 1)
		(*stack_b)->head = (*stack_b)->head->next;
	return (6);
}

uint8_t	rotate_stack(t_stack **stack_a, t_stack **stack_b)
{
	rotate_a(stack_a);
	rotate_b(stack_b);
	return (7);
}
