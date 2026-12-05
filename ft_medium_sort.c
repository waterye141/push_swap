/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medium_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>                +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:01:33 by albaz             #+#    #+#             */
/*   Updated: 2026/12/04 15:00:00 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static uint64_t	ft_isqrt_up(uint64_t num)
{
	uint64_t	ret;

	ret = 0;
	while (ret * ret < num)
		ret++;
	return (ret);
}

static void	ft_align_min(t_machine *machine)
{
	size_t	min_i;

	min_i = ft_target(machine->a, INT32_MAX, 0);
	ft_apply_rot(machine, ft_distance(min_i, machine->a->size), 0);
}

static void	ft_chunk_sort(t_machine *machine)
{
	int32_t	num;
	int32_t	div;
	int32_t	chunk_size;
	int32_t	i;

	num = (int32_t)machine->input_size;
	div = (int32_t)ft_isqrt_up(num) / 2;
	chunk_size = (num + div - 1) / div;
	i = 0;
	while (i < div)
	{
		ft_push_chunk(machine, i * chunk_size, (i + 1) * chunk_size);
		i++;
	}
	ft_pull_back(machine);
	ft_align_min(machine);
}

void	ft_medium_sort(t_machine *machine)
{
	if (machine->input_size <= 1)
		return ;
	if (machine->input_size <= 3)
		return (ft_sort_three(machine));
	ft_chunk_sort(machine);
}
