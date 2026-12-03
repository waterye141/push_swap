/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_target.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:42:38 by albaz             #+#    #+#             */
/*   Updated: 2026/12/03 18:07:37 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	ft_find_max(t_stack *stack, uint8_t desc)
{
	size_t	i;
	size_t	max_i;
	int32_t	max_key;

	max_i = 0;
	max_key = INT32_MIN;
	i = 0;
	while (i < stack->size)
	{
		if (ft_value(ft_stack_at(stack, i)->value, desc) > max_key)
		{
			max_key = ft_value(ft_stack_at(stack, i)->value, desc);
			max_i = i;
		}
		i++;
	}
	return (max_i);
}

int32_t	ft_value(int32_t value, uint8_t is_descending)
{
	if (!is_descending)
		return (-value);
	return (value);
}

int32_t	ft_calc_cost(ssize_t da, ssize_t db)
{
	int32_t	abs_a;
	int32_t	abs_b;

	abs_a = da;
	abs_b = db;
	if (abs_a < 0)
		abs_a = -abs_a;
	if (abs_b < 0)
		abs_b = -abs_b;
	if ((da > 0 && db > 0) || (da < 0 && db < 0))
	{
		if (abs_a > abs_b)
			return (abs_a);
		return (abs_b);
	}
	return (abs_a + abs_b);
}

ssize_t	ft_distance(size_t i, size_t size)
{
	if (i > size / 2)
		return ((ssize_t)i - (ssize_t)size);
	return ((ssize_t)i);
}

size_t	ft_target(t_stack *stack, int32_t value, uint8_t desc)
{
	size_t	i;
	size_t	best_i;
	int32_t	key;
	int32_t	best_key;

	best_i = SIZE_MAX;
	best_key = INT32_MIN;
	i = 0;
	while (i < stack->size)
	{
		key = ft_value(ft_stack_at(stack, i)->value, desc);
		if (key < ft_value(value, desc) && key > best_key)
		{
			best_key = key;
			best_i = i;
		}
		i++;
	}
	if (best_i == SIZE_MAX)
		return (ft_find_max(stack, desc));
	return (best_i);
}
