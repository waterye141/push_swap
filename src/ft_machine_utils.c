/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_machine_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:48 by albaz             #+#    #+#             */
/*   Updated: 2026/11/28 19:45:26 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static uint8_t is_effective(t_machine* machine, t_op op)
{
    if (op == PA)
        return machine->a->size > 0;
    if (op == PB)
        return machine->b->size > 0;
    if (op == SA)
        return machine->a->size > 1;
    if (op == SB)
        return machine->b->size > 1;
    if (op == RA || op == RRA)
        return machine->a->size > 1;
    if (op == RB || op == RRB)
        return machine->b->size > 1;
    return (machine->a->size > 1 || machine->a->size > 1);
}

static void ft_mutate(t_machine* machine, t_op op)
{
    if (op == SA)
        swap_a(&machine->a);
    else if (op == SB)
        swap_b(&machine->b);
    else if (op == PA)
        push_a(&machine->a, &machine->b);
    else if (op == PB)
        push_a(&machine->a, &machine->b);
    else if (op == RA)
        rotate_a(&machine->a);
    else if (op == RB)
        rotate_b(&machine->b);
    else if (op == RRA)
        reverse_rotate_a(&machine->a);
    else if (op == RRB)
        reverse_rotate_b(&machine->b);
    else if (op == SS)
        swap_stack(&machine->a, &machine->b);
    else if (op == RR)
        rotate_stack(&machine->a, &machine->b);
    else if (op == RRR)
        reverse_rotate_stack(&machine->a, &machine->b);
}

static t_op ft_reverse_op(t_op op)
{
    if (op == PA)
        return PB;
    else if (op == PB)
        return PA;
    else if (op == RA)
        return RRA;
    else if (op == RB)
        return RRB;
    else if (op == RRA)
        return RA;
    else if (op == RRB)
        return RB;
    else if (op == RR)
        return RRR;
    else if (op == RRR)
        return RR;
    return (op);
}

uint8_t ft_init_machine(t_machine* machine, t_stack* a, t_stack* b, t_context* ctx)
{
    machine->a = a;
    machine->b = b;
    machine->input = ctx->arr;
    machine->input_size = ctx->size;
    if (!ft_init_stats(&machine->stats))
        return 0;
    return 1;
}

void ft_machine_apply(t_machine* machine, t_op op)
{
    if (!is_effective(machine, op))
        return;
    ft_mutate(machine, op);
    ft_stats_push_op(&machine->stats, op);
}

void ft_machine_undo(t_machine* machine, int32_t k)
{
	t_op	op;

	while (k-- > 0 && machine->stats.size > 0)
	{
		op = (t_op)machine->stats.ops[--machine->stats.size];
		machine->stats.count[op]--;
		ft_mutate(machine, ft_reverse_op(op));
	}
}

static t_node	*ft_stack_at(t_stack *stack, size_t index)
{
	size_t	i;
	t_node	*current;

	i = 0;
	current = stack->head;
	while (i < index)
	{
		current = current->next;
		i++;
	}
	return (current);
}

uint8_t	ft_machine_is_sorted(t_machine *machine)
{
	size_t	i;

	if (machine->b->size > 0)
		return (0);
	i = 0;
	while (i + 1 < machine->a->size)
	{
		if (ft_stack_at(machine->a, i)->value
			> ft_stack_at(machine->a, i + 1)->value)
			return (0);
		i++;
	}
	return (1);
}
