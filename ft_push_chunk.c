/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_chunk.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:12:16 by albaz             #+#    #+#             */
/*   Updated: 2026/12/05 12:25:52 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int32_t	ft_rotation_cost(ssize_t da, ssize_t db)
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

static void	ft_evaluate_candidate(t_machine *machine, size_t i,
		t_candidate *best)
{
	size_t	target_a;
	ssize_t	da;
	ssize_t	db;
	int32_t	cost;

	target_a = ft_target(machine->a, ft_stack_at(machine->b, i)->value, 0);
	da = ft_distance(target_a, machine->a->size);
	db = ft_distance(i, machine->b->size);
	cost = ft_rotation_cost(da, db);
	if (cost < best->best_cost)
	{
		best->best_cost = cost;
		best->best_b = i;
		best->best_da = da;
		best->best_db = db;
	}
}

static void	ft_find_cheapest(t_machine *machine, t_candidate *best)
{
	size_t	i;

	best->best_cost = INT32_MAX;
	i = 0;
	while (i < machine->b->size)
	{
		ft_evaluate_candidate(machine, i, best);
		i++;
	}
}

void	ft_pull_back(t_machine *machine)
{
	t_candidate	best;

	while (machine->b->size > 0)
	{
		ft_find_cheapest(machine, &best);
		ft_apply_rot(machine, best.best_da, best.best_db);
		ft_machine_apply(machine, PA);
	}
}

uint8_t	ft_push_chunk(t_machine *machine, int32_t lo, int32_t hi)
{
	size_t	scan;
	int32_t	value;
	int32_t	mid;

	scan = machine->a->size;
	mid = lo + (hi - lo) / 2;
	while (scan--)
	{
		value = machine->a->head->value;
		if (value >= lo && value < hi)
		{
			ft_machine_apply(machine, PB);
			if (value < mid)
				ft_machine_apply(machine, RB);
		}
		else
			ft_machine_apply(machine, RA);
	}
	return (1);
}
