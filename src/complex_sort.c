/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:27 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/29 11:58:20 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	*calculate_medians(t_stack *substack)
{
	int	lo;
	int	mid;
	int	*limits;
	
	limits = malloc(sizeof(int) * 2);
	lo = substack->size / 3;
	mid = lo * 2;
	limits[0] = lo;
	limits[1] = mid;
}

void	threeway_quicksort(t_stack **stack_a, t_stack **stack_b)
{
	if ((*stack_a)->head->value )
}
