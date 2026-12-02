/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:53:46 by aboughad          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/12/01 19:03:08 by aboughad         ###   ########.fr       */
=======
/*   Updated: 2026/12/01 22:10:47 by albaz            ###   ########.fr       */
>>>>>>> b1f920f (fix: stop decreasing ctx->size when iterating)
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stack(t_stack **stack)
{
	t_node	*node;

	if (*stack)
	{
		while ((*stack)->size)
		{
			node = (*stack)->head;
			(*stack)->head = (*stack)->head->next;
			free(node);
			(*stack)->size--;
		}
		free(*stack);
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
	size_t	len;

	len = ctx->size;
	stack_a = malloc(sizeof(t_stack));
	if (!stack_a)
		return (NULL);
	stack_a->head = NULL;
	stack_a->size = 0;
	size_t size = ctx->size;
	while (size)
	{
		node = ft_lstnew(ctx->rank[--size]);
		push_stack(&stack_a, node);
	}
	return (stack_a);
}
