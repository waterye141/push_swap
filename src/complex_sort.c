/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:27 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/02 18:17:48 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	set_split_locs(t_loc src, t_split *sp)
{
	sp->min.loc = BOTTOM_A;
	sp->mid.loc = BOTTOM_B;
	sp->max.loc = TOP_A;
	if (src == TOP_A)
	{
		sp->min.loc = BOTTOM_B;
		sp->mid.loc = BOTTOM_A;
		sp->max.loc = TOP_B;
	}
	else if (src == BOTTOM_A)
	{
		sp->min.loc = BOTTOM_B; 
		sp->mid.loc = TOP_B;
	}
	else if (src == BOTTOM_B)
		sp->mid.loc = TOP_B;
}

static void	init_splits(t_partition *partition, t_split *sp)
{
	set_split_locs(partition->loc, sp);
	sp->min.lo = partition->lo;
	sp->mid.lo = partition->lo + partition->size * SPLIT_MID_PCT / 100;
	sp->max.lo = partition->lo + partition->size * SPLIT_MAX_PCT / 100;
	sp->max.size = 0;
	sp->mid.size = 0;
	sp->min.size = 0;
}

static void	split_partitions(t_machine *machine, t_partition *partition,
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

static void	three_way_quicksort(t_machine *machine, t_partition *partition)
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

void	complex_sort(t_machine *machine)
{
	t_partition	partition;

	partition.size = machine->a->size;
	partition.lo = 0;
	partition.loc = TOP_A;
	three_way_quicksort(machine, &partition);
}
