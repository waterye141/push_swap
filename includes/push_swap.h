/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:47:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/27 17:17:34 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stddef.h>
# include <stdint.h>
# include <stdlib.h>

typedef enum e_strat
{
	NONE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}					t_strat;

typedef struct s_context
{
	int32_t			*arr;
	uint32_t		*rank;
	size_t			size;
	size_t			capacity;
	t_strat			strategy;
	uint8_t			has_bench;
	uint8_t			in_tail;
}					t_context;

typedef struct s_stack
{
	int32_t			value;
	size_t			size;
	struct s_stack	*next;
	struct s_stack	*prev;
}					t_stack;

uint8_t				ft_init_context(t_context *context);
uint8_t				ft_grow_context_arr(t_context *context);
uint8_t				ft_validator(t_context *args);
uint8_t				ft_parser(const char **av, int32_t ac, t_context *out);
uint8_t				ft_normalizer(const int32_t *arr, uint32_t **ranked,
						size_t size);

#endif
