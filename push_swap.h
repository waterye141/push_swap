/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:47:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/26 15:16:58 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdint.h>
# include <stdlib.h>

typedef struct s_context
{
	int32_t			*arr;
	size_t			size;
	size_t			capacity;
}					t_context;

typedef struct s_stack
{
	int32_t			value;
	size_t			size;
	struct s_stack	*next;
	struct s_stack	*prev;
}					t_stack;

uint8_t				ft_validator(t_context *arr);
uint8_t				ft_parser(const char **av, int32_t ac, t_context *out);
float				ft_compute_disorder(t_context *stack_a);
uint8_t				ft_init_context(t_context *context);
uint8_t				ft_grow_context_arr(t_context *context);

#endif
