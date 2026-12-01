/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_best_move.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:53:15 by albaz             #+#    #+#             */
/*   Updated: 2026/12/01 20:21:21 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static ssize_t	ft_max(ssize_t a, ssize_t b)
{
	if (a < b)
		return (b);
	return (a);
}

static void	ft_try(t_move *move, ssize_t cost, ssize_t da, ssize_t db)
{
	if (cost < move->cost)
	{
		move->cost = cost;
		move->distance_a = da;
		move->distance_b = db;
	}
}

static t_move	ft_eval_cost(t_machine *machine, size_t index, size_t target)
{
	ssize_t	ia;
	ssize_t	tb;
	ssize_t	ra;
	ssize_t	rb;
	t_move	move;

	ia = (ssize_t)index;
	tb = (ssize_t)target;
	ra = ((ssize_t)machine->a->size - ia) % (ssize_t)machine->a->size;
	rb = 0;
	if (machine->b->size > 0)
		rb = ((ssize_t)machine->b->size - tb) % (ssize_t)machine->b->size;
	move.cost = ft_max(ia, tb);
	move.distance_a = ia;
	move.distance_b = tb;
	ft_try(&move, ft_max(ra, rb), -ra, -rb);
	ft_try(&move, ia + rb, ia, -rb);
	ft_try(&move, ra + tb, -ra, tb);
	return (move);
}

t_move	ft_best_move(t_machine *machine, size_t imax)
{
	t_move	best;
	t_move	current;
	size_t	i;
	size_t	target;

	best.cost = 0x7FFFFFFF;
	best.distance_a = 0;
	best.distance_b = 0;
	i = 0;
	while (i < machine->a->size)
	{
		target = ft_target_desc(machine, imax,
				ft_stack_at(machine->a, i)->value);
		current = ft_eval_cost(machine, i, target);
		if (current.cost < best.cost)
			best = current;
		i++;
	}
	return (best);
}
