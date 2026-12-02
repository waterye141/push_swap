/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cost.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:38:32 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 16:39:47 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static ssize_t	ft_abs(ssize_t num)
{
	return ((num ^ (num >> 63)) - (num >> 63));
}

static ssize_t	ft_max(ssize_t a, ssize_t b)
{
    return (a ^ ((a ^ b) & -(a < b)));
}
int32_t	ft_value(int32_t value, uint8_t is_descending)
{
    if (!is_descending)
        return (-value);
    return (value);
}
ssize_t	ft_distance(size_t i, size_t size)
{
	if (i > size / 2)
		return ((ssize_t)i - (ssize_t)size);
	return ((ssize_t)i);
}

 size_t	ft_cost(ssize_t distance_a, ssize_t distance_b)
{
	if ((distance_a >= 0) == (distance_b >= 0))
		return (ft_max(ft_abs(distance_a), ft_abs(distance_b)));
	return (ft_abs(distance_a) + ft_abs(distance_b));
}
