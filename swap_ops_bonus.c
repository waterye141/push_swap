/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_ops_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:41:02 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/08 16:04:45 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

uint8_t	swap_a(t_stack **stack_a)
{
	uint32_t	value;

	if ((*stack_a)->size <= 1)
		return (0);
	value = (*stack_a)->head->value;
	(*stack_a)->head->value = (*stack_a)->head->next->value;
	(*stack_a)->head->next->value = value;
	return (0);
}

uint8_t	swap_b(t_stack **stack_b)
{
	int32_t	value;

	if ((*stack_b)->size <= 1)
		return (1);
	value = (*stack_b)->head->value;
	(*stack_b)->head->value = (*stack_b)->head->next->value;
	(*stack_b)->head->next->value = value;
	return (1);
}

uint8_t	swap_stack(t_stack **stack_a, t_stack **stack_b)
{
	swap_a(stack_a);
	swap_b(stack_b);
	return (2);
}
