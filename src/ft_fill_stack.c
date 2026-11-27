/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fill_stack.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:53:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 12:31:22 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_a(t_stack *stack_a, int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	node->value = value;
	node->next = stack_a->head;
	stack_a->head = node;
}

t_stack	*ft_fill_stack(t_context *ctx)
{
	t_stack	*stack_a;
	size_t	i;

	stack_a = malloc(sizeof(t_stack));
	i = 0;
	while (i < ctx->size)
	{
		push_a(stack_a, ctx->arr[i]);	
		i++;
	}
	return (stack_a);
}
