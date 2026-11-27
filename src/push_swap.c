/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 11:53:32 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

int	main(int ac, const char** av)
{
	t_context	*ctx;

	ctx = malloc(sizeof(t_context));
	if (ft_init_context(ctx) && ft_parser(++av, ac, ctx) 
		&& ft_validator(ctx))
	{
		return (0);
	}
	write(2, "Error\n", 6);
	return (1);
}
