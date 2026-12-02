/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_target.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:29:00 by albaz             #+#    #+#             */
/*   Updated: 2026/12/01 12:51:28 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

size_t	ft_target_desc(t_machine *machine, size_t imax, int32_t val)
{
	int32_t	size;
	int32_t	lo;
	int32_t	hi;
	int32_t	mid;

	size = (int32_t)machine->b->size;
	if (size == 0)
		return (0);
	lo = 0;
	hi = size;
	while (lo < hi)
	{
		mid = lo + (hi - lo) / 2;
		if (ft_stack_at(machine->b, (imax + mid) % size)->value < val)
			hi = mid;
		else
			lo = mid + 1;
	}
	return ((imax + lo) % size);
}

size_t	ft_target_asc(t_machine *machine, size_t imin, int32_t val)
{
	int32_t	size;
	int32_t	lo;
	int32_t	hi;
	int32_t	mid;

	size = (int32_t)machine->a->size;
	if (size == 0)
		return (0);
	lo = 0;
	hi = size;
	while (lo < hi)
	{
		mid = lo + (hi - lo) / 2;
		if (ft_stack_at(machine->a, (imin + mid) % size)->value > val)
			hi = mid;
		else
			lo = mid + 1;
	}
	return ((imin + lo) % size);
}
