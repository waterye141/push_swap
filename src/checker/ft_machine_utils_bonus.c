/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_machine_utils_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:48 by albaz             #+#    #+#             */
/*   Updated: 2026/12/04 14:06:01 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

static void	ft_mutate(t_machine *machine, t_op op)
{
	if (op == SA)
		swap_a(&machine->a);
	else if (op == SB)
		swap_b(&machine->b);
	else if (op == PA)
		push_a(&machine->a, &machine->b);
	else if (op == PB)
		push_b(&machine->b, &machine->a);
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

uint8_t	ft_machine_apply(t_machine *machine, t_op op)
{
	if (!is_effective(machine, op))
		return (1);
	ft_mutate(machine, op);
	return (1);
}
