/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:53:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/08 14:22:17 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stack(t_stack **stack)
{
	t_node	*node;

	if (stack && *stack)
	{
		while ((*stack)->size)
		{
			node = (*stack)->head;
			(*stack)->head = (*stack)->head->next;
			free(node);
			(*stack)->size--;
		}
		free(*stack);
		*stack = NULL;
	}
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

t_node	*pop_stack(t_stack **stack)
{
	t_node	*node;

	node = (*stack)->head;
	if ((*stack)->size == 1)
		(*stack)->head = NULL;
	else
	{
		(*stack)->head->prev->next = (*stack)->head->next;
		(*stack)->head->next->prev = (*stack)->head->prev;
		(*stack)->head = (*stack)->head->next;
	}
	(*stack)->size--;
	return (node);
}

static t_node	*ft_lstnew(int32_t content)
{
	t_node	*node;

	node = ft_calloc(1, sizeof(t_node));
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
	size_t	size;

	stack_a = ft_calloc(1, sizeof(t_stack));
	if (!stack_a)
		return (NULL);
	size = ctx->size;
	while (size)
	{
		node = ft_lstnew(ctx->rank[--size]);
		if (!node)
		{
			free_stack(&stack_a);
			return (NULL);
		}
		push_stack(&stack_a, node);
	}
	return (stack_a);
}
