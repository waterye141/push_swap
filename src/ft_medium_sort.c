/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medium_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:01:33 by albaz             #+#    #+#             */
/*   Updated: 2026/12/03 16:11:17 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static uint64_t	ft_isqrt_up(uint64_t n)
{
	uint64_t	r;

	r = 0;
	while (r * r < n)
		r++;
	return (r);
}

static void	ft_chunk_sort(t_machine *m)
{
	int32_t	n;
	int32_t	k;
	int32_t	s;
	int32_t	i;
	int32_t	hi;

	n = (int32_t)m->input_size;
	k = (int32_t)ft_isqrt_up(n);
	s = (n + k - 1) / k;
	i = 0;
	while (i < k)
	{
		hi = (i + 1) * s;
		if (hi > n)
			hi = n;
		while (ft_push_chunk(m, i * s, hi))
			;
		i++;
	}
	while (m->b->size > 0)
	{
		hi = ft_target(m->b, INT32_MAX, 1);
		ft_apply_rot(m, 0, ft_distance(hi, m->b->size));
		ft_machine_apply(m, PA);
	}
}

void	ft_medium_sort(t_machine *m)
{
	if (m->input_size <= 1)
		return ;
	if (m->input_size <= 3)
		return (ft_sort_three(m));
	ft_chunk_sort(m);
}
