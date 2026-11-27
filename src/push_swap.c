/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 15:39:31 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

int	main(int ac, const char** av)
{
	t_context	*ctx;
	t_stack		*stack_a;
	t_stack		*stack_b;

	ctx = malloc(sizeof(t_context));
	stack_b = malloc(sizeof(t_stack));
	if (!ctx || !stack_b)
		return (1);
	if (ft_init_context(ctx) && ft_parser(++av, ac, ctx) 
		&& ft_validator(ctx))
	{
		stack_a = stack_init(ctx);	
		t_node	*node = stack_a->head;
		size_t	i = 0;
		while (i < stack_a->size)
		{
			printf("%d ", node->value);
			node = node->next;
			i++;
		}
		free_stack(&stack_a);
		free(stack_b);
		return (0);
	}
	write(2, "Error\n", 6);
	return (1);
}
