/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parser.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:10:53 by albaz             #+#    #+#             */
/*   Updated: 2026/11/27 12:35:11 by albaz            ###   ########.fr       */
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

static uint8_t	ft_match(const char **str, const uint64_t word)
{
	const char	*anchor = *str;
	uint64_t	str_word;
	ptrdiff_t	len;

	while (*anchor && *anchor ^ 32u)
		anchor++;
	len = anchor - *str;
	if (len == 0 || len > 8)
		return (0);
	str_word = *(uint64_t *)(*str) & (-1ULL >> (64 - len * 8));
	if (str_word == 0x68636E6562 || str_word == word)
	{
		*str += len;
		return (1);
	}
	return (0);
}

static uint8_t	ft_extract_flag(const char **s, t_context *out)
{
	const uint64_t	names[4] = {0x656C706D6973, 0x6D756964656D,
			0x78656C706D6F63, 0x6576697470616461};
	const int		strats[4] = {SIMPLE, MEDIUM, COMPLEX, ADAPTIVE};
	int32_t			i;

	if (ft_match(s, 0x68636E6562))
	{
		if (out->has_bench)
			return (0);
		out->has_bench = 1;
		return (1);
	}
	i = 0;
	while (i < 4)
	{
		if (ft_match(s, names[i]) && out->strategy == NONE)
		{
			out->strategy = strats[i];
			return (1);
		}
		i++;
	}
	return (0);
}

static uint8_t	ft_parse_token(const char **s, t_context *out)
{
	if ((*s)[0] == '-' && (*s)[1] == '-')
	{
		out->in_tail = (out->size > 0);
		*s += 2;
		return (ft_extract_flag(s, out));
	}
	if (out->in_tail)
		return (0);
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
			i++;
		else if (!ft_parse_token(&av[i], out))
			return (0);
	}
	if (out->strategy == NONE)
		out->strategy = ADAPTIVE;
	return (out->size > 0);
}
