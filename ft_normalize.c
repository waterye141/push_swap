/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_normalize.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 14:25:34 by albaz             #+#    #+#             */
/*   Updated: 2026/12/07 14:26:43 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_pack(const int32_t *arr, uint64_t *source, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		source[i] = ((uint64_t)((uint32_t)arr[i] ^ 0x80000000u) << 32) | i;
		i++;
	}
}

static void	ft_count_digits(uint64_t *src, size_t size, uint32_t *count,
		uint32_t shift)
{
	uint32_t	sum;
	uint32_t	temp;
	size_t		i;

	i = 0;
	while (i < size)
	{
		count[(src[i] >> shift) & 2047]++;
		i++;
	}
	sum = 0;
	i = 0;
	while (i < 2048)
	{
		temp = count[i];
		count[i] = sum;
		sum += temp;
		i++;
	}
}

static void	ft_radix_pass(uint64_t **src, uint64_t **dst, size_t size,
		uint32_t shift)
{
	uint32_t	count[2048];
	uint64_t	*temp;
	size_t		i;

	i = 0;
	while (i < 2048)
	{
		count[i] = 0;
		i++;
	}
	ft_count_digits(*src, size, count, shift);
	i = 0;
	while (i < size)
	{
		(*dst)[count[((*src)[i] >> shift) & 2047]++] = (*src)[i];
		i++;
	}
	temp = *src;
	*src = *dst;
	*dst = temp;
}

static uint8_t	ft_assign_ranks(uint64_t *source, uint32_t **ranked,
		size_t size)
{
	size_t	i;

	if (size > SIZE_MAX / (2 * sizeof(uint32_t)))
		return (0);
	*ranked = malloc(sizeof(uint32_t) * size);
	if (!*ranked)
		return (0);
	i = 0;
	while (i < size)
	{
		(*ranked)[(uint32_t)source[i]] = i;
		i++;
	}
	return (1);
}

uint8_t	ft_normalizer(const int32_t *arr, uint32_t **ranked, size_t size)
{
	uint64_t	*base;
	uint64_t	*src;
	uint64_t	*dst;
	uint32_t	shift;

	if (size == 0)
		return (1);
	if (size > SIZE_MAX / (2 * sizeof(uint64_t)))
		return (0);
	base = malloc(2 * size * sizeof(uint64_t));
	if (!base)
		return (0);
	src = base;
	dst = base + size;
	ft_pack(arr, src, size);
	shift = 32;
	while (shift < 64)
	{
		ft_radix_pass(&src, &dst, size, shift);
		shift += 11;
	}
	if (!ft_assign_ranks(src, ranked, size))
		return (free(base), 0);
	free(base);
	return (1);
}
