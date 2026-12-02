/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medium_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:01:33 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 17:23:44 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static uint64_t isqrt_up(uint64_t n)
{
    uint64_t r;

    r = 0;
    while (r * r < n)
        r++;
    return (r);
}

void	ft_medium_sort(t_machine *m, int32_t control)
{
	int32_t	n;
	int32_t	k;
	int32_t	s;
	int32_t	i;

	n = (int32_t)m->input_size;
	if (n <= 1)
		return ;
	if (n <= 3)
		return (ft_sort_three(m));
	k = ((int32_t)isqrt_up(n) * control + 99) / 100;
	if (k < 1)
		k = 1;
	s = (n + k - 1) / k;
	i = 0;
	while (i < k)
	{
		while (ft_push_window(m, i * s, i * s + s))
			continue ;
		i++;
	}
	ft_apply_rot(m, 0, ft_distance(ft_target(m->b, n, 1), m->b->size));
	while (m->b->size > 0)
		ft_machine_apply(m, PA);
}
