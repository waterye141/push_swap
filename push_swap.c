/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:16:40 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/26 16:53:33 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

int	main(int ac, char **av)
{
	t_context	ctx;

	ft_init_context(&ctx);
	ft_parser(av, ac, &ctx);
	size_t i = 0;
	while (i < ctx.size)
		printf("%d\n", ctx.arr[i++]);
}
