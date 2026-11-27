/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotations_ops.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 17:06:04 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 17:27:12 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

uint8_t	rotate_a(t_stack **stack_a)
{
	(*stack_a)->head = (*stack_a)->head->next;
	return (5);
}

uint8_t	rotate_b(t_stack **stack_b)
{
	(*stack_b)->head = (*stack_b)->head->next;
	return (6);
}

uint8_t rotate_stack(t_stack **stack_a, t_stack **stack_b)
{
	rotate_a(stack_a);
	rotate_b(stack_b);
	return (7);
}
