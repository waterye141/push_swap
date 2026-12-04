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

static uint64_t	ft_isqrt_up(uint64_t n)
{
	uint64_t	r;

	r = 0;
	while (r * r < n)
		r++;
	return (r);
}

static void	ft_align_min(t_machine *m)
{
	size_t	min_i;

	min_i = ft_target(m->a, INT32_MAX, 0);
	ft_apply_rot(m, ft_distance(min_i, m->a->size), 0);
}

static void	ft_chunk_sort(t_machine *m)
{
	int32_t	n;
	int32_t	k;
	int32_t	s;
	int32_t	i;

	n = (int32_t)m->input_size;
	k = (int32_t)ft_isqrt_up(n) / 2;
	s = (n + k - 1) / k;
	i = 0;
	while (i < k)
	{
		ft_push_chunk(m, i * s, (i + 1) * s);
		i++;
	}
	ft_pull_back(m);
	ft_align_min(m);
}

void	ft_medium_sort(t_machine *m)
{
	if (m->input_size <= 1)
		return ;
	if (m->input_size <= 3)
		return (ft_sort_three(m));
	ft_chunk_sort(m);
}
