/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_machine_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:48 by albaz             #+#    #+#             */
/*   Updated: 2026/12/07 14:34:58 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_mutate(t_machine *machine, t_op op)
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

t_node	*ft_stack_at(t_stack *stack, size_t index)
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
