/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:02:42 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/08 15:15:12 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_all(t_context *ctx, t_machine *machine)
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
		free_stack(&machine->a);
		free_stack(&machine->b);
		free(machine);
	}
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
	t_machine	*machine;

	if (ac < 2)
		return (0);
	ctx = ft_calloc(1, sizeof(t_context));
	machine = ft_calloc(1, sizeof(t_machine));
	if (ctx && machine && ft_init_context(ctx) 
		&& ft_parser(++av, ac, ctx) && ft_validator(ctx)
		&& ft_normalizer(ctx->arr, &ctx->rank, ctx->size)
		&& ft_init_machine(machine, ctx))
	{
		strat_selector(machine, ctx);
		free_all(ctx, machine);
		return (0);
	}
	write(2, "Error\n", 6);
	free_all(ctx, machine);
	exit(EXIT_FAILURE);
}
