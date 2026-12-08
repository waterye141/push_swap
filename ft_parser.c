/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parser.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:10:53 by albaz             #+#    #+#             */
/*   Updated: 2026/12/08 15:12:40 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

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

static uint8_t	ft_match(const char **s, const char *name)
{
	size_t	i;

	i = 0;
	while (name[i] && (*s)[i] == name[i])
		i++;
	if (name[i] || ((*s)[i] != '\0' && (*s)[i] != ' '))
		return (0);
	*s += i;
	return (1);
}

static uint8_t	ft_extract_flag(const char **s, t_context *out)
{
	int32_t	strat;

	if (ft_match(s, "bench"))
		return (!out->has_bench++);
	strat = NONE;
	if (ft_match(s, "simple"))
		strat = SIMPLE;
	if (ft_match(s, "medium"))
		strat = MEDIUM;
	if (ft_match(s, "complex"))
		strat = COMPLEX;
	if (ft_match(s, "adaptive"))
		strat = ADAPTIVE;
	if (strat == NONE || out->strategy != NONE)
		return (0);
	out->strategy = strat;
	return (1);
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
	if (out->size == 0)
		exit(EXIT_SUCCESS);
	if (out->strategy == NONE)
		out->strategy = ADAPTIVE;
	return (1);
}
