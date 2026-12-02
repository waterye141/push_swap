/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/02 10:10:08 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

static void	free_all(t_stack **stack_a, t_stack **stack_b, t_context *ctx,
					 t_machine *machine)
{
	if (ctx)
	{
		free(ctx->arr);
		free(ctx->rank);
		free(ctx);
	}
	if (machine)
		free(machine);
	if (*stack_a)
		free_stack(stack_a);
	if (*stack_b)
		free(stack_b);
}

static void	strat_selector(t_machine *machine, t_context *ctx)
{
	if (ctx->has_bench)
		close(1);
	if (ctx->strategy == SIMPLE)
		// simple_sort(machine);
		printf("simple");
	else if (ctx->strategy == MEDIUM)
		// medium_sort(machine);
		printf("medium");
	else if (ctx->strategy == COMPLEX)
		complex_sort(machine);
	else
		adaptive_sort(machine, ctx);
}

int	main(int ac, const char **av)
{
	t_context	*ctx;
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_machine	*machine;

	ctx = ft_calloc(1, sizeof(t_context));
	machine = ft_calloc(1, sizeof(t_machine));
	if (!ctx || !machine)
		return (1);
	if (ft_init_context(ctx) && ft_parser(++av, ac, ctx) && ft_validator(ctx)
		&& ft_normalizer(ctx->arr, &ctx->rank, ctx->size))
	{
		stack_a = stack_init(ctx);
		stack_b = ft_calloc(1, sizeof(t_stack));
		if (!ft_init_machine(machine, stack_a, stack_b, ctx))
			return 0;
		ft_apply_simple(machine);
		ft_print_ops(&machine->stats);
		free_all(&stack_a, &stack_b, ctx, machine);
		free(ctx->arr);
		free(ctx->rank);
		free(ctx);
		free(machine->stats.ops);
		free(machine);
		return (0);
	}
	write(2, "Error\n", 6);
	free_all(&stack_a, &stack_b, ctx, machine);
	return (1);
}
