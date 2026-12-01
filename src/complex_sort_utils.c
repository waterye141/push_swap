/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:34:50 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/01 17:08:20 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int32_t	loc_value(t_machine *machine, t_loc loc)
{
	if (loc == TOP_A)
		return (machine->a->head->value);
	if (loc == TOP_B)
		return (machine->b->head->value);
	if (loc == BOTTOM_A)
		return (machine->a->head->prev->value);
	return (machine->b->head->prev->value);
}

static int8_t	is_in_a(t_loc loc)
{
	return (loc == TOP_A || loc == BOTTOM_A);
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
