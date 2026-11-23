/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:47:46 by aboughad          #+#    #+#             */
/*   Updated: 2026/11/23 18:19:19 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <stdint.h>
#include <stdlib.h>

typedef struct s_list
{
	int32_t	*arr;
	size_t	size;
	size_t	capacity;
} t_list;

uint8_t	validator(t_list *arr);
uint8_t	parser(char **av, t_list *out);

#endif
