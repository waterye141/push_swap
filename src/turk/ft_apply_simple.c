/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_apply_simple.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 23:25:20 by albaz             #+#    #+#             */
/*   Updated: 2026/12/01 13:47:44 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	ft_index_of_max(t_stack *stack)
{
	size_t	i;
	size_t	best;

	best = 0;
	i = 1;
	while (i < stack->size)
	{
		if (ft_stack_at(stack, i)->value > ft_stack_at(stack, best)->value)
			best = i;
		i++;
	}
	return (best);
}

static ssize_t	ft_mod(ssize_t a, ssize_t b)
{
	return (((a % b) + b) % b);
}

static ssize_t	ft_shortest(ssize_t pos, ssize_t size)
{
	if (pos > size - pos)
		return (pos - size);
	return (pos);
}

static void	ft_push_phase(t_machine *machine)
{
	ssize_t	imax;
	int32_t	old_max;
	int32_t	top;
	t_move	best;

	imax = 0;
	while (machine->a->size > 3)
	{
		if (machine->b->size < 2)
		{
			ft_machine_apply(machine, PB);
			imax = (ssize_t)ft_index_of_max(machine->b);
			continue ;
		}
		old_max = ft_stack_at(machine->b, imax)->value;
		best = ft_best_move(machine, imax);
		ft_apply_rot(machine, best.distance_a, best.distance_b);
		imax = ft_mod(imax - best.distance_b, (ssize_t)machine->b->size);
		top = ft_stack_at(machine->a, 0)->value;
		ft_machine_apply(machine, PB);
		if (top > old_max)
			imax = 0;
		else
			imax++;
	}
}

static void	ft_push_back_phase(t_machine *machine)
{
	ssize_t	imin;
	ssize_t	size;
	ssize_t	distance;
	int32_t	top;
	int32_t	min_val;

	imin = 0;
	while (machine->b->size > 0)
	{
		size = (ssize_t)machine->a->size;
		top = ft_stack_at(machine->b, 0)->value;
		distance = ft_shortest((ssize_t)ft_target_asc(machine, imin, top),
				size);
		ft_apply_rot(machine, distance, 0);
		imin = ft_mod(imin - distance, size);
		min_val = ft_stack_at(machine->a, imin)->value;
		ft_machine_apply(machine, PA);
		if (top < min_val)
			imin = 0;
		else
			imin++;
	}
	ft_apply_rot(machine, ft_shortest(imin, (ssize_t)machine->a->size), 0);
}

void	ft_apply_simple(t_machine *machine)
{
	if (machine->a->size <= 3)
		return (ft_sort_three(machine));
	ft_push_phase(machine);
	ft_sort_three(machine);
	ft_push_back_phase(machine);
}
