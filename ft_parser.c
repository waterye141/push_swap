/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parser.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:10:53 by albaz             #+#    #+#             */
/*   Updated: 2026/11/26 16:13:56 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static uint8_t	ft_atoi(const char **str, int32_t *out)
{
	uint8_t		n;
	uint64_t	r;
	uint8_t		d;
	const char	*start;

	while ((uint8_t)(**str) < 33
		&& (0x0000000100003E00ULL >> (uint8_t)(**str) & 1ULL))
		(*str)++;
	n = ((uint8_t)(**str) == '-');
	*str += ((((uint8_t)(**str) - 43u) | 2u) == 2u);
	start = *str;
	r = 0;
	while ((uint8_t)(**str) < 58
		&& (0x03FF000000000000ULL >> (uint8_t)(**str) & 1ULL))
	{
		d = **str - 48;
		if (r > 0x0CCCCCCCULL || (r == 0x0CCCCCCCULL && d > 7 + n))
			return (0);
		r = r * 10 + d;
		(*str)++;
	}
	if (start == *str || (**str != '\0' && **str != ' '))
		return (0);
	*out = (int32_t)((r ^ -(uint64_t)n) + n);
	return (1);
}

uint8_t	ft_parser(const char **av, int32_t ac, t_context *out)
{
	if (ac <= 1)
		return 0;
	int32_t i = 1;
	while (i < ac)
	{
		if (out->size >= out->capacity && !ft_init_context(out))
			return 0;
		if (!ft_atoi(av, out->arr + out->size++))
			return 0;
		while (**av == ' ')
		{
			if ((*out).size >= (*out).capacity && !ft_init_context(out))
				return 0;
			if (!ft_atoi(av, out->arr + out->size++))
				return 0;
		}
		av++;
		i++;
	}
	return 1;
}
