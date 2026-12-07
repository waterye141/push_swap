/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_compute_disorder.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 18:32:52 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/07 10:57:32 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

float	ft_compute_disorder(t_context *ctx)
{
	size_t	i;
	size_t	j;
	int32_t	total_pairs;
	double	mistakes;

	total_pairs = 0;
	mistakes = 0;
	i = 0;
	while (ctx->size > 1 && i < ctx->size - 1)
	{
		j = i + 1;
		while (j < ctx->size)
		{
			total_pairs++;
			if (ctx->arr[i] > ctx->arr[j])
				mistakes++;
			j++;
		}
		i++;
	}
	return ((double)mistakes / total_pairs);
}
