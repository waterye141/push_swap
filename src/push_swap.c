/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 17:18:13 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>
#include <unistd.h>

int	main(int ac, const char **av)
{
	t_context	ctx;
	size_t		i;

	if (ft_init_context(&ctx) && ft_parser(++av, ac, &ctx) && ft_validator(&ctx)
		&& ft_normalizer(ctx.arr, &ctx.rank, ctx.size))
	{
		i = 0;
		while (i < 4)
			printf("%d ", ctx.arr[i++]);
		printf("\n");
		i = 0;
		while (i < 4)
			printf("%d ", ctx.rank[i++]);
		free(ctx.arr);
		free(ctx.rank);
		return (0);
	}
	write(2, "Error\n", 6);
	return (1);
}
