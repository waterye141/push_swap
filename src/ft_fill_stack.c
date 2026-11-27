/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fill_stack.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:53:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 14:43:01 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_stack(t_stack **stack_a, int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return ;
	node->value = value;
	if ((*stack_a)->size == 0)
	{
		node->next = node;
		node->prev = node;
	}
	else
	{
		node->next = (*stack_a)->head;
		node->prev = (*stack_a)->head->prev;
		(*stack_a)->head->prev->next = node;
		(*stack_a)->head->prev = node;
	}
	(*stack_a)->size++;
	(*stack_a)->head = node;
}

t_stack	*stack_init(t_context *ctx)
{
	t_stack	*stack_a;

	stack_a = malloc(sizeof(t_stack));
	if (!stack_a)
		return (NULL);
	stack_a->head = NULL;
	stack_a->size = 0;
	while (ctx->size)
		push_stack(&stack_a, ctx->arr[--ctx->size]);	
	return (stack_a);
}
