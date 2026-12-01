/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:27 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/01 11:56:18 by aboughad         ###   ########.fr       */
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
		ft_machine_apply(machine, PB);
	if (!is_in_a(from) && is_in_a(to))
		ft_machine_apply(machine, PA);
	if (to == BOTTOM_A)
		ft_machine_apply(machine, RA);
	if (to == BOTTOM_B)
		ft_machine_apply(machine, RB);
}

void	set_split_locs(t_loc src, t_split *sp)
{
	sp->max.loc = TOP_A;
	sp->mid.loc = BOTTOM_A;
	sp->min.loc = BOTTOM_B;
	if (src == TOP_A)
	{
		sp->max.loc = BOTTOM_A;
		sp->mid.loc = TOP_B;
	}
	if (src == BOTTOM_A)
		sp->mid.loc = TOP_B;
	if (src == BOTTOM_B)
		sp->min.loc = TOP_B;
}

void	init_splits(t_partition *partition, t_split *sp)
{
	set_split_locs(partition->loc, sp);
	sp->min.lo = partition->lo;
	sp->mid.lo = partition->lo + partition->size / 3;
	sp->max.lo = partition->lo + 2 * partition->size / 3;
	sp->max.size = 0;
	sp->mid.size = 0;
	sp->min.size = 0;
}

void	split_partitions(t_machine *machine, t_partition *partition,
		t_split *sp)
{
	int32_t	value;

	init_splits(partition, sp);
	while (partition->size)
	{
		value = loc_value(machine, partition->loc);
		if (value >= sp->max.lo)
		{
			move_from_to(machine, partition->loc, sp->max.loc);
			sp->max.size++;
		}
		else if (value >= sp->mid.lo)
		{
			move_from_to(machine, partition->loc, sp->mid.loc);
			sp->mid.size++;
		}
		else
		{
			move_from_to(machine, partition->loc, sp->min.loc);
			sp->min.size++;
		}
		partition->size--;
	}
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
	split_partitions(machine, partition, &sp);
	three_way_quicksort(machine, &sp.max);
	three_way_quicksort(machine, &sp.mid);
	three_way_quicksort(machine, &sp.min);
}
