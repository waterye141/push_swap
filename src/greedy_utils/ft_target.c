/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_target.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:42:38 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 18:32:53 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	ft_find_max(t_stack *stack, uint8_t desc)
{
	t_node	*node;
	size_t	i;
	size_t	imax;
	int32_t	max_key;
	int32_t	key;

	node = ft_stack_at(stack, 0);
	imax = 0;
	max_key = ft_value(node->value, desc);
	i = 0;
	while (i < stack->size)
	{
		key = ft_value(node->value, desc);
		if (key > max_key)
		{
			max_key = key;
			imax = i;
		}
		node = node->next;
		i++;
	}
	return (imax);
}

static size_t	ft_find_best(t_stack *stack, int32_t want, uint8_t desc)
{
	t_node	*node;
	size_t	i;
	size_t	best;
	int32_t	best_key;
	int32_t	key;

	node = ft_stack_at(stack, 0);
	best = SIZE_MAX;
	best_key = 0;
	i = 0;
	while (i < stack->size)
	{
		key = ft_value(node->value, desc);
		if (key < want && (best == SIZE_MAX || key > best_key))
		{
			best = i;
			best_key = key;
		}
		node = node->next;
		i++;
	}
	return (best);
}

size_t	ft_target(t_stack *stack, int32_t value, uint8_t desc)
{
	size_t	best;

	if (stack->size == 0)
		return (0);
	best = ft_find_best(stack, ft_value(value, desc), desc);
	if (best == SIZE_MAX)
		return (ft_find_max(stack, desc));
	return (best);
}
