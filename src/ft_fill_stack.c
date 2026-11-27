/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fill_stack.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:53:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 17:28:45 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stack(t_stack **stack)
{
	t_node	*node;

	while ((*stack)->size)
	{
		node = (*stack)->head;
		(*stack)->head = (*stack)->head->next;
		free(node);
		(*stack)->size--;
	}
	free(*stack);
}

void	push_stack(t_stack **stack, t_node *node)
{
	if ((*stack)->size == 0)
	{
		node->next = node;
		node->prev = node;
	}
	else
	{
		node->next = (*stack)->head;
		node->prev = (*stack)->head->prev;
		(*stack)->head->prev->next = node;
		(*stack)->head->prev = node;
	}
	(*stack)->size++;
	(*stack)->head = node;
}

static t_node	*ft_lstnew(int32_t content)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = content;
	node->next = NULL;
	node->prev = NULL;
	return (node);
}

t_stack	*stack_init(t_context *ctx)
{
	t_stack	*stack_a;
	t_node	*node;

	stack_a = malloc(sizeof(t_stack));
	if (!stack_a)
		return (NULL);
	stack_a->head = NULL;
	stack_a->size = 0;
	while (ctx->size)
	{
		node = ft_lstnew(ctx->arr[--ctx->size]);
		push_stack(&stack_a, node);	
	}
	return (stack_a);
}
