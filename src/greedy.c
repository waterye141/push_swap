/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   greedy.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:15:04 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 16:47:22 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "push_swap.h"

// static ssize_t	ft_abs(ssize_t num)
// {
// 	return ((num ^ (num >> 63)) - (num >> 63));
// }

// ssize_t	ft_distance(size_t i, size_t size)
// {
// 	if (i > size / 2)
// 		return ((ssize_t)i - (ssize_t)size);
// 	return ((ssize_t)i);
// }

// static ssize_t	ft_max(ssize_t a, ssize_t b)
// {
// 	return (a ^ ((a ^ b) & -(a < b)));
// }

// static size_t	ft_cost(ssize_t distance_a, ssize_t distance_b)
// {
// 	if ((distance_a >= 0) == (distance_b >= 0))
// 		return (ft_max(ft_abs(distance_a), ft_abs(distance_b)));
// 	return (ft_abs(distance_a) + ft_abs(distance_b));
// }

// static int32_t	ft_value(int32_t value, uint8_t is_descending)
// {
// 	if (!is_descending)
// 		return (-value);
// 	return (value);
// }

// void	ft_apply_rot(t_machine *machine, ssize_t distance_a, ssize_t distance_b)
// {
// 	while (distance_a > 0 && distance_b > 0 && distance_a-- && distance_b--)
// 		ft_machine_apply(machine, RR);
// 	while (distance_a < 0 && distance_b < 0 && distance_a++ && distance_b++)
// 		ft_machine_apply(machine, RRR);
// 	while (distance_a > 0 && distance_a--)
// 		ft_machine_apply(machine, RA);
// 	while (distance_a < 0 && distance_a++)
// 		ft_machine_apply(machine, RRA);
// 	while (distance_b > 0 && distance_b--)
// 		ft_machine_apply(machine, RB);
// 	while (distance_b < 0 && distance_b++)
// 		ft_machine_apply(machine, RRB);
// }

// size_t	ft_target(t_stack *stack, int32_t value, uint8_t is_descending)
// {
// 	size_t	i;
// 	size_t	imax;
// 	size_t	ibest;
// 	int32_t	target;

// 	i = 0;
// 	imax = 0;
// 	ibest = stack->size;
// 	while (i < stack->size)
// 	{
// 		target = ft_value(ft_stack_at(stack, i)->value, is_descending);
// 		if (target > ft_value(ft_stack_at(stack, imax)->value, is_descending))
// 			imax = i;
// 		if ((target < ft_value(value, is_descending)) && (ibest == stack->size
// 				|| target > ft_value(ft_stack_at(stack, ibest)->value,
// 					is_descending)))
// 			ibest = i;
// 		i++;
// 	}
// 	if (ibest == stack->size)
// 		return (imax);
// 	return (ibest);
// }

// static t_move	ft_best_move(t_machine *machine, size_t i, uint8_t push_to_b)
// {
// 	t_stack	*from;
// 	t_stack	*to;
// 	t_move	best;
// 	ssize_t	dist_from;
// 	ssize_t	dist_to;

// 	from = machine->b;
// 	to = machine->a;
// 	if (push_to_b)
// 	{
// 		from = machine->a;
// 		to = machine->b;
// 	}
// 	dist_from = ft_distance(i, from->size);
// 	dist_to = ft_distance(ft_target(to, ft_stack_at(from, i)->value, push_to_b),
// 			to->size);
// 	best.distance_a = dist_to;
// 	best.distance_b = dist_from;
// 	if (push_to_b)
// 	{
// 		best.distance_a = dist_from;
// 		best.distance_b = dist_to;
// 	}
// 	best.cost = ft_cost(best.distance_a, best.distance_b);
// 	return (best);
// }

// void	ft_push_cheapest(t_machine *machine, uint8_t push_to_be)
// {
// 	size_t	size;
// 	size_t	i;
// 	t_move	best;
// 	t_move	current;

// 	size = machine->b->size;
// 	if (push_to_be)
// 		size = machine->a->size;
// 	i = 0;
// 	best.cost = 0x7FFFFFFFFFFFFFFFULL;
// 	while (i < size)
// 	{
// 		current = ft_best_move(machine, i, push_to_be);
// 		if (current.cost < best.cost)
// 			best = current;
// 		i++;
// 	}
// 	ft_apply_rot(machine, best.distance_a, best.distance_b);
// 	if (push_to_be)
// 		ft_machine_apply(machine, PB);
// 	else
// 		ft_machine_apply(machine, PA);
// }
