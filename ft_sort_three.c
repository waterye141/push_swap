/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort_three.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:28:23 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 18:34:59 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_sort_two(t_machine *machine)
{
	if (ft_stack_at(machine->a, 0)->value > ft_stack_at(machine->a, 1)->value)
		ft_machine_apply(machine, SA);
}

void	ft_sort_three(t_machine *machine)
{
	const int32_t	x = ft_stack_at(machine->a, 0)->value;
	const int32_t	y = ft_stack_at(machine->a, 1)->value;
	const int32_t	z = ft_stack_at(machine->a, 2)->value;

	if (machine->a->size < 2)
		return ;
	if (machine->a->size == 2)
		return (ft_sort_two(machine));
	if (x < y && y < z)
		return ;
	if (x > y && y > z)
	{
		ft_machine_apply(machine, SA);
		return (ft_machine_apply(machine, RRA));
	}
	if (x > y && x < z)
		return (ft_machine_apply(machine, SA));
	if (x > y)
		return (ft_machine_apply(machine, RA));
	if (x < z)
	{
		ft_machine_apply(machine, SA);
		return (ft_machine_apply(machine, RA));
	}
	return (ft_machine_apply(machine, RRA));
}
