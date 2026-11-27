/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 12:41:40 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>
#include <unistd.h>

int	main(int ac, const char **av)
{
	t_context	ctx;
	size_t		i;
	t_stack		*stack_a;

	if (ft_init_context(&ctx) && ft_parser(++av, ac, &ctx)
		&& ft_validator(&ctx))
	{
		i = 0;
		stack_a = malloc(sizeof(t_stack));
		while (i < ctx.size)
		{
			stack_a->value = ctx.arr[i];
			stack_a->size = i + 1;
			stack_a->next = malloc(sizeof(t_stack));
			i++;
		}
		i = 0;
		while (i < 4)
		{	
			printf("%d\n", stack_a->value);
			stack_a = stack_a->next;
			i++;
		}
		free(stack_a);
		return (0);
	}
	write(2, "Error\n", 6);
	return (1);
}
