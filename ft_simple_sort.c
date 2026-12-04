/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_simple_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 23:25:20 by albaz             #+#    #+#             */
/*   Updated: 2026/12/03 16:11:35 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_select_push(t_machine *m)
{
	size_t	i;

	i = ft_target(m->a, INT32_MAX, 0);
	ft_apply_rot(m, ft_distance(i, m->a->size), 0);
	ft_machine_apply(m, PB);
}

static void	ft_select_sort(t_machine *m)
{
	while (m->a->size > 0)
		ft_select_push(m);
	ft_pull_back(m);
}

void	ft_simple_sort(t_machine *m)
{
	if (m->a->size <= 1)
		return ;
	if (m->a->size <= 3)
	{
		ft_sort_three(m);
		return ;
	}
	ft_select_sort(m);
}
