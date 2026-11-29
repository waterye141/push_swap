/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:58:27 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/29 15:57:39 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	loc_value(t_machine *machine, int loc)
{
	if (loc == TOP_A)
		return (t_machine->stack_a->head->value);
	if (loc == BOTTOM_A)
		return (t_machine->stack_a->head->prev->value);
	if (loc == TOP_B)
		return (t_machine->stack_b->head->value);
	return (t_machine->stack_b->head->prev->value);
}
