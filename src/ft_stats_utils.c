/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_stats_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:00:56 by albaz             #+#    #+#             */
/*   Updated: 2026/12/02 16:52:44 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

uint8_t	ft_init_stats(t_stats *stats, t_context *ctx)
{
	size_t	i;

	stats->ops = malloc(64 * 4);
	if (!stats->ops)
		return (0);
	stats->size = 0;
	stats->capacity = 64;
	i = 0;
	while (i < COUNT)
	{
		stats->count[i] = 0;
		i++;
	}
	stats->disorder = ft_compute_disorder(ctx);
	return (1);
}

uint8_t	ft_grow_stats_op_arr(t_stats *stats)
{
	t_op	*new_arr;
	size_t	i;

	new_arr = malloc(stats->capacity * 2 * sizeof(*new_arr));
	if (!new_arr)
		return (0);
	i = 0;
	while (i < stats->size)
	{
		new_arr[i] = stats->ops[i];
		i++;
	}
	free(stats->ops);
	stats->ops = new_arr;
	stats->capacity *= 2;
	return (1);
}

uint8_t	ft_stats_push_op(t_stats *stats, t_op op)
{
	if (stats->size >= stats->capacity && !ft_grow_stats_op_arr(stats))
		return (0);
	stats->ops[stats->size] = op;
	stats->size++;
	stats->count[op]++;
	return (1);
}

static void	ft_op_name(t_op op, char out[4])
{
	const char	*names[COUNT] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr",
			"rra", "rrb", "rrr"};
	size_t		i;

	i = 0;
	while (i < 4)
	{
		out[i] = '\0';
		i++;
	}
	i = 0;
	while (names[op][i])
	{
		out[i] = names[op][i];
		i++;
	}
}

void	ft_print_ops(t_stats *stats)
{
	char	name[4];
	size_t	len;
	size_t	i;

	i = 0;
	while (i < stats->size)
	{
		ft_op_name(stats->ops[i], name);
		len = 0;
		while (name[len])
			len++;
		write(1, name, len);
		write(1, "\n", 1);
		i++;
	}
}
