/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_window.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:12:16 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 18:32:33 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_in_window(t_stack *stack, size_t i, int32_t lo, int32_t hi)
{
	int32_t	v;

	v = ft_stack_at(stack, i)->value;
	return (v >= lo && v < hi);
}

static void	ft_scan_window(t_machine *machine, int32_t lo, int32_t hi,
		t_move *best)
{
	size_t	size;
	size_t	k;
	size_t	j;

	size = machine->a->size;
	k = 0;
	while (k < (size + 1) / 2 && k < best->cost)
	{
		j = size - 1 - k;
		if (ft_in_window(machine->a, k, lo, hi))
			ft_try(machine, k, 1, best);
		if (j != k && ft_in_window(machine->a, j, lo, hi))
			ft_try(machine, j, 1, best);
		k++;
	}
}

uint8_t	ft_push_window(t_machine *machine, int32_t lo, int32_t hi)
{
	t_move	best;

	best.cost = SIZE_MAX;
	ft_scan_window(machine, lo, hi, &best);
	if (best.cost == SIZE_MAX)
		return (0);
	ft_finish(machine, &best, 1);
	return (1);
}
