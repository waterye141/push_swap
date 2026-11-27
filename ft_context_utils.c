/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_context_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:33:57 by albaz             #+#    #+#             */
/*   Updated: 2026/11/26 19:31:54 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

uint8_t ft_init_context(t_context* context)
{
    context->capacity = 64;
    context->size = 0;
    context->arr = malloc(sizeof(int32_t) * context->capacity);
    if (!context->arr)
        return 0;
    context->strategy = NONE;
    context->has_bench = 0;
    return 1;
}

uint8_t ft_grow_context_arr(t_context *context)
{
    int32_t *new_arr = malloc(sizeof(int32_t) * context->capacity * 2);
    size_t i = 0;

    if (!new_arr)
        return 0;
    while (i < context->size)
    {
        new_arr[i] = context->arr[i];
        i++;
    }
    free(context->arr);
    context->arr = new_arr;
    context->capacity *= 2;
    return 1;
}