/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rotate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:09:46 by albaz             #+#    #+#             */
/*   Updated: 2026/12/01 13:41:23 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_rot_a(t_machine *machine, int32_t distance)
{
	while (distance > 0)
	{
		ft_machine_apply(machine, RA);
		distance--;
	}
	while (distance < 0)
	{
		ft_machine_apply(machine, RRA);
		distance++;
	}
}

void	ft_rot_b(t_machine *machine, int32_t distance)
{
	while (distance > 0)
	{
		ft_machine_apply(machine, RB);
		distance--;
	}
	while (distance < 0)
	{
		ft_machine_apply(machine, RRB);
		distance++;
	}
}

void	ft_apply_rot(t_machine *machine, int32_t distance_a, int32_t distance_b)
{
	int32_t	min;

	if (distance_a > 0 && distance_b > 0)
	{
		min = distance_a;
		if (distance_b < min)
			min = distance_b;
		distance_a -= min;
		distance_b -= min;
		while (min-- > 0)
			ft_machine_apply(machine, RR);
	}
	else if (distance_a < 0 && distance_b < 0)
	{
		min = -distance_a;
		if (-distance_b < min)
			min = -distance_b;
		distance_a += min;
		distance_b += min;
		while (min-- > 0)
			ft_machine_apply(machine, RRR);
	}
	ft_rot_a(machine, distance_a);
	ft_rot_b(machine, distance_b);
}
