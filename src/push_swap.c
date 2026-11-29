/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/29 19:17:10 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	free_all(t_stack **stack_a, t_stack **stack_b)
{
	free_stack(stack_a);
	free_stack(stack_b);
}

int	main(int ac, const char **av)
{
	t_context	*ctx;
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_machine	*machine;

	ctx = malloc(sizeof(t_context));
	machine = malloc(sizeof(t_machine));
	stack_b = malloc(sizeof(t_stack));
	stack_b->head = NULL;
	stack_b->size = 0;
	if (!ctx || !stack_b)
		return (1);
	if (ft_init_context(ctx) && ft_parser(++av, ac, ctx) && ft_validator(ctx)
		&& ft_normalizer(ctx->arr, &ctx->rank, ctx->size))
	{
		stack_a = stack_init(ctx);
		if (!ft_init_machine(machine, stack_a, stack_b, ctx))
			return 0;
		ft_machine_apply(machine, PB);
		ft_machine_apply(machine, PB);
		ft_machine_apply(machine, PB);
		t_node	*node = stack_b->head;
		size_t	i = 0;
		while (i < stack_b->size)
		{
			printf("Stack b: %d\n", node->value);
			node = node->next;
			i++;
		}
		if (ft_machine_is_sorted(machine))
			printf("stack a is sorted");
		free_all(&stack_a, &stack_b);
		free(ctx->arr);
		free(ctx->rank);
		free(ctx);
		free(machine->stats.ops);
		free(machine);
		return (0);
	}
	write(2, "Error\n", 6);
	return (1);
}
