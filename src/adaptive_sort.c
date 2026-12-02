/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:48:45 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/02 11:13:21 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	adaptive_sort(t_machine *machine, t_context *ctx)
{
	float	disorder;

	disorder = ft_compute_disorder(ctx);
	if (disorder < 0.2)
		ft_apply_simple(machine);
	else if (disorder < 0.5)
		printf("medium");
	else
		complex_sort(machine);
}
