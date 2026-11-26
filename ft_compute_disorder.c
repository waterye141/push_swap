/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_compute_disorder.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 18:32:52 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/26 14:36:31 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

float	ft_compute_disorder(t_context *stack_a)
{
	size_t	i;
	size_t	j;
	size_t	total_pairs;
	float	mistakes;

	total_pairs = 0;
	mistakes = 0;
	i = 0;
	while (i < stack_a->size - 1)
	{
		j = i + 1;
		while (j < stack_a->size)
		{
			total_pairs++;
			if (stack_a->arr[i] > stack_a->arr[j])
				mistakes++;
			j++;
		}
		i++;
	}
	return (mistakes / total_pairs);
}
