/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_machine_func.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:59:03 by albaz             #+#    #+#             */
/*   Updated: 2026/12/08 14:18:43 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static uint8_t	is_effective(t_machine *machine, t_op op)
{
	if (op == PA)
		return (machine->b->size > 0);
	if (op == PB)
		return (machine->a->size > 0);
	if (op == SA)
		return (machine->a->size > 1);
	if (op == SB)
		return (machine->b->size > 1);
	if (op == RA || op == RRA)
		return (machine->a->size > 1);
	if (op == RB || op == RRB)
		return (machine->b->size > 1);
	return (machine->a->size > 1 || machine->b->size > 1);
}

uint8_t	ft_init_machine(t_machine *machine, t_context *ctx)
{
	machine->a = stack_init(ctx);
	machine->b = ft_calloc(1, sizeof(t_stack));
	if (!machine->a || !machine->b)
		return (0);
	machine->input = ctx->arr;
	machine->input_size = ctx->size;
	return (ft_init_stats(&machine->stats, ctx));
}

void	ft_machine_apply(t_machine *machine, t_op op)
{
	if (!is_effective(machine, op))
		return ;
	ft_mutate(machine, op);
	ft_stats_push_op(&machine->stats, op);
}

uint8_t	ft_machine_is_sorted(t_machine *machine)
{
	size_t	i;

	if (machine->b->size > 0)
		return (0);
	i = 0;
	while (i + 1 < machine->a->size)
	{
		if (ft_stack_at(machine->a, i)->value > ft_stack_at(machine->a, i
				+ 1)->value)
			return (0);
		i++;
	}
	return (1);
}
