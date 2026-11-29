/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:27 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/29 17:58:08 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	loc_value(t_machine *machine, int loc)
{
	if (loc == TOP_A)
		return (machine->a->head->value);
	if (loc == BOTTOM_A)
		return (machine->a->head->prev->value);
	if (loc == TOP_B)
		return (machine->b->head->value);
	return (machine->b->head->prev->value);
}

uint8_t	is_in_a(t_loc loc)
{
	return (loc == BOTTOM_A || loc == TOP_A);
}

void	move_from_to(t_machine *machine, t_loc from, t_loc to)
{
	if (from == to)
		return ;
	if (from == BOTTOM_A)
		ft_machine_apply(machine, RRA);
	if (from == BOTTOM_B)
		ft_machine_apply(machine, RRB);
	if (is_in_a(from) && !is_in_a(to))
		ft_machine_apply(machine, PA);
	if (!is_in_a(from) && is_in_a(to))
		ft_machine_apply(machine, PB);
	if (to == BOTTOM_A)
		ft_machine_apply(machine, RA);
	if (to == BOTTOM_B)
		ft_machine_apply(machine, RB);
}

void	three_way_quicksort(t_machine *machine, t_partition *partition)
{
	t_split	sp;

	if (partition->size == 0)
		return ;
	if (partition->size == 1)
	{
		move_from_to(machine, partition->loc, TOP_A);
		return ;
	}
	split_partitions(machine, &sp);
	sort_partition(machine, &sp.max);
	sort_partition(machine, &sp.mid);
	sort_partition(machine, &sp.min);
}
