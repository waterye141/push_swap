/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:47:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/23 19:08:19 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <stdint.h>
#include <stdlib.h>

typedef struct	s_list
{
	int32_t	*arr;
	size_t	size;
	size_t	capacity;
}	t_list;

typedef struct	s_stack
{
	int32_t			n;
	size_t			size;
	struct s_stack	*next;
	struct s_stack	*prev;
}	t_stack;

uint8_t	ft_validator(t_list *arr);
uint8_t	ft_parser(char **av, t_list *out);
float	ft_compute_disorder(t_stack *stack_a);

#endif
