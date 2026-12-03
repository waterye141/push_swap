/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_chunk.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:12:16 by albaz             #+#    #+#             */
/*   Updated: 2026/12/03 16:10:52 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_pull_back(t_machine *m)
{
	size_t	i;

	while (m->b->size > 0)
	{
		i = ft_target(m->b, INT32_MAX, 1);
		ft_apply_rot(m, 0, ft_distance(i, m->b->size));
		ft_machine_apply(m, PA);
	}
}

uint8_t	ft_push_chunk(t_machine *m, int32_t lo, int32_t hi)
{
	size_t	i;
	int32_t	mid;

	i = 0;
	while (i < m->a->size)
	{
		if (ft_stack_at(m->a, i)->value >= lo && ft_stack_at(m->a,
				i)->value < hi)
			break ;
		i++;
	}
	if (i == m->a->size)
		return (0);
	mid = lo + (hi - lo) / 2;
	ft_apply_rot(m, (ssize_t)i, 0);
	ft_machine_apply(m, PB);
	if (m->b->size > 1 && ft_stack_at(m->b, 0)->value < mid)
		ft_machine_apply(m, RB);
	return (1);
}
