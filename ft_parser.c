/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parser.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:10:53 by albaz             #+#    #+#             */
/*   Updated: 2026/11/26 16:54:49 by albaz            ###   ########.fr       */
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

static uint8_t	ft_extract_strat(const char *flag, t_context *out)
{
	const char	names[4][8] = {"simple", "medium", "complex", "adaptive"};
	const int	strats[4] = {SIMPLE, MEDIUM, COMPLEX, ADAPTIVE};
	uint64_t			word;
	uint64_t			len;
	int32_t				i;

	len = 0;
	while (len <= 8 && flag[len])
		len++;
	if (len == 0 || len > 8)
		return 0;
	word = *(const uint64_t *)flag;
	if (len < 8)
		word &= (1ULL << (len * 8)) - 1;
	i = 0;
	while (i < 4)
	{
		if (word == *(const uint64_t *)names[i])
		{
			out->strategy = strats[i];
			return 1;
		}
		i++;
	}
	return 0;
}

uint8_t	ft_parser(const char **av, int32_t ac, t_context *out)
{
	int32_t	i;

	if (ac <= 1)
		return 0;
	i = 1;
	while (i < ac)
	{
		if ((*av)[0] == '-' && (*av)[1] == '-')
		{
			if ((i != 1 && i != ac - 1) || out->strategy != NONE
				|| !ft_extract_strat(*av + 2, out))
				return 0;
		}
		else if ((out->size >= out->capacity && !ft_grow_context_arr(out))
			|| !ft_atoi(av, out->arr + out->size++))
			return 0;
		if (**av != ' ')
		{
			av++;
			i++;
		}
	}
	if (out->strategy == NONE)
		out->strategy = ADAPTIVE;
	return out->size > 0;
}
