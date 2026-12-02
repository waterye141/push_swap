/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_cheapest.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:41:51 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 16:47:58 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_move	ft_eval(t_machine *machine, size_t i, uint8_t to_b)
{
	t_stack	*from;
	t_stack	*to;
	t_move	move;

	from = machine->b;
	to = machine->a;
	if (to_b)
	{
		from = machine->a;
		to = machine->b;
	}
	move.from = ft_distance(i, from->size);
	move.to = ft_target(to, ft_stack_at(from, i)->value, to_b);
	move.to = ft_distance(move.to, to->size);
	move.cost = ft_cost(move.from, move.to);
	return (move);
}

static void	ft_try(t_machine *machine, size_t i, uint8_t to_b, t_move *best)
{
	t_move	cur;

	cur = ft_eval(machine, i, to_b);
	if (cur.cost < best->cost)
		*best = cur;
}

static void	ft_finish(t_machine *machine, t_move *best, uint8_t to_b)
{
	if (to_b)
	{
		ft_apply_rot(machine, best->from, best->to);
		ft_machine_apply(machine, PB);
	}
	else
	{
		ft_apply_rot(machine, best->to, best->from);
		ft_machine_apply(machine, PA);
	}
}

void	ft_push_cheapest(t_machine *machine, uint8_t to_b)
{
	t_move	best;
	size_t	size;
	size_t	k;

	size = machine->b->size;
	if (to_b)
		size = machine->a->size;
	best.cost = SIZE_MAX;
	k = 0;
	while (k < (size + 1) / 2 && k < best.cost)
	{
		ft_try(machine, k, to_b, &best);
		if (size - 1 - k != k)
			ft_try(machine, size - 1 - k, to_b, &best);
		k++;
	}
	ft_finish(machine, &best, to_b);
}