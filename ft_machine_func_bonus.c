/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_machine_func_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:02:23 by albaz             #+#    #+#             */
/*   Updated: 2026/12/07 14:33:30 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

uint8_t	ft_init_machine(t_machine *machine, t_stack *a, t_stack *b,
		t_context *ctx)
{
	if (!a)
	{
		free_all(&a, &b, ctx, machine);
		exit(EXIT_FAILURE);
	}
	machine->a = a;
	machine->b = b;
	machine->input = ctx->arr;
	machine->input_size = ctx->size;
	return (1);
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
