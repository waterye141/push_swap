/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:48:45 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/03 16:21:47 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_sort(t_machine *machine, t_context *ctx)
{
	float	disorder;

	disorder = ft_compute_disorder(ctx);
	if (disorder < 0.2)
		ft_simple_sort(machine);
	else if (disorder < 0.5)
		ft_medium_sort(machine);
	else
		complex_sort(machine);
}
