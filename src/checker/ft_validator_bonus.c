/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_validator_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 18:14:10 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/03 13:27:55 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

uint8_t	ft_validator(t_context *args)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (i < args->size - 1)
	{
		j = i + 1;
		while (j < args->size)
		{
			if (args->arr[i] == args->arr[j])
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}
