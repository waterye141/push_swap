/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/07 14:38:59 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_all(t_stack **stack_a, t_stack **stack_b, t_context *ctx,
		t_machine *machine)
{
	if (ctx)
	{
		free(ctx->arr);
		free(ctx->rank);
		free(ctx);
	}
	if (machine)
	{
		free(machine->stats.ops);
		free(machine);
	}
	if (stack_a && *stack_a)
		free_stack(stack_a);
	if (*stack_b)
		free_stack(stack_b);
}

static void	strat_selector(t_machine *machine, t_context *ctx)
{
	if (ft_machine_is_sorted(machine))
	{
		if (ctx->has_bench)
			ft_bench(ctx->strategy, machine->stats);
		return ;
	}
	else if (ctx->size <= 3)
		ft_sort_three(machine);
	else if (ctx->strategy == SIMPLE)
		ft_simple_sort(machine);
	else if (ctx->strategy == MEDIUM)
		ft_medium_sort(machine);
	else if (ctx->strategy == COMPLEX)
		complex_sort(machine);
	else
		adaptive_sort(machine, ctx);
	ft_print_ops(&machine->stats);
	if (ctx->has_bench)
		ft_bench(ctx->strategy, machine->stats);
}

int	main(int ac, const char **av)
{
	t_context	*ctx;
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_machine	*machine;

	if (ac < 2)
		return (0);
	ctx = ft_calloc(1, sizeof(t_context));
	machine = ft_calloc(1, sizeof(t_machine));
	stack_b = ft_calloc(1, sizeof(t_stack));
	if (!ctx || !machine || !stack_b)
		return (free_all(NULL, &stack_b, ctx, machine), 0);
	if (ft_init_context(ctx) && ft_parser(++av, ac, ctx) && ft_validator(ctx)
		&& ft_normalizer(ctx->arr, &ctx->rank, ctx->size))
	{
		stack_a = stack_init(ctx);
		if (!ft_init_machine(machine, stack_a, stack_b, ctx))
			return (free_all(&stack_a, &stack_b, ctx, machine), 0);
		strat_selector(machine, ctx);
		free_all(&stack_a, &stack_b, ctx, machine);
		exit(EXIT_SUCCESS);
	}
	write(2, "Error\n", 6);
	free_all(NULL, &stack_b, ctx, machine);
	exit(EXIT_FAILURE);
}
