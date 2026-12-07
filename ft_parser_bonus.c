/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parser_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:10:53 by albaz             #+#    #+#             */
/*   Updated: 2026/12/07 10:55:08 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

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

static uint8_t	ft_parse_token(const char **s, t_context *out)
{
	if (out->size >= out->capacity && !ft_grow_context_arr(out))
		return (0);
	return (ft_atoi(s, out->arr + out->size++));
}

uint8_t	ft_parser(const char **av, int32_t ac, t_context *out)
{
	int32_t	i;

	if (ac <= 1)
		return (0);
	i = 0;
	while (i < ac - 1)
	{
		while (*av[i] == ' ')
			av[i]++;
		if (*av[i] == '\0')
			return (0);
		while (*av[i] != '\0')
		{
			if (!ft_parse_token(&av[i], out))
				return (0);
			else if (*av[i] == ' ')
				av[i]++;
		}
		i++;
	}
	return (out->size > 0);
}
