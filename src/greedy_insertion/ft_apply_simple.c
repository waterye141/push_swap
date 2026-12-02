/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_apply_simple.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 23:25:20 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 15:45:11 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void ft_apply_simple(t_machine* machine)
{
	if (machine->a->size <= 1)
		return;
	if (machine->a->size <= 3)
	{
		ft_sort_three(machine);
		return;
	}
	ft_machine_apply(machine, PB);
	while (machine->a->size > 3)
		ft_push_cheapest(machine, 1);
	ft_sort_three(machine);
	while (machine->b->size > 0)
		ft_push_cheapest(machine, 0);
	ft_apply_rot(machine, ft_distance(ft_target(machine->a, -1, 0), machine->a->size), 0);
}
