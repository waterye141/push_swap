/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_apply_medium.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:01:33 by albaz             #+#    #+#             */
/*   Updated: 2026/12/01 22:14:52 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static uint64_t isqrt_up(uint64_t n)
{
    uint64_t r;

    r = 0;
    while (r * r < n)
        r++;
    return (r);
}

static void ft_get_window_params(size_t size, int32_t *nwindows, int32_t *swindow, int32_t control)
{
    uint64_t root;

    root = isqrt_up(size);
    *nwindows = (root * control + 99) / 100;
    if (*nwindows < 1)
        *nwindows = 1;
    if ((size_t)*nwindows > size)
        *nwindows = (int32_t)size;
    *swindow = ((int32_t)size + *nwindows - 1) / *nwindows;
}

static size_t ft_count_window(t_stack *stack, int32_t lo, int32_t hi, int32_t max_rank)
{
    size_t i;
    size_t count;
    int32_t value;

    i = 0;
    count = 0;
    while (i < stack->size)
    {
        value = ft_stack_at(stack, i)->value;
        if (value >= lo && value < hi && value != max_rank)
            count++;
        i++;
    }
    return (count);
}

static size_t ft_find_best_candidate(t_machine *machine, size_t imax, int32_t lo, int32_t hi, size_t radius, t_move *best)
{
    size_t i;
    size_t index;
    size_t a_size;
    size_t limit;
    size_t backward;
    int32_t value;
    int32_t max_rank;
    size_t found;
    t_move move;

    a_size = machine->a->size;
    max_rank = (int32_t)(machine->input_size - 1);
    if (a_size == 0)
        return ((size_t)-1);
    limit = radius;
    if (limit > (a_size + 1) / 2)
        limit = (a_size + 1) / 2;
    found = (size_t)-1;
    best->cost = 0x7FFFFFFFFFFFFFFFLL;
    i = 0;
    while (i < limit)
    {
        index = i;
        value = ft_stack_at(machine->a, index)->value;
        if (value >= lo && value < hi && value != max_rank)
        {
            move = ft_eval_cost(
                machine, index,
                ft_target_desc(machine, imax, value));
            if (move.cost < best->cost)
            {
                *best = move;
                found = index;
            }
        }
        backward = a_size - 1 - i;
        if (backward != index)
        {
            value = ft_stack_at(machine->a, backward)->value;
            if (value >= lo && value < hi && value != max_rank)
            {
                move = ft_eval_cost(
                    machine, backward,
                    ft_target_desc(machine, imax, value));
                if (move.cost < best->cost)
                {
                    *best = move;
                    found = backward;
                }
            }
        }
        i++;
    }
    return (found);
}

static void ft_process_window(t_machine *machine, size_t *imax, int32_t lo, int32_t hi, size_t radius)
{
    t_move best;
    size_t remaining;
    size_t index;
    size_t bsize;
    size_t i;
    int32_t value;
    int32_t old_max;

    remaining = ft_count_window(
        machine->a, lo, hi,
        (int32_t)(machine->input_size - 1));
    while (remaining > 0)
    {
        index = ft_find_best_candidate(machine, *imax, lo, hi, radius, &best);
        if (index == (size_t)-1)
        {
            i = 0;
            while (i < radius)
            {
                ft_machine_apply(machine, RA);
                i++;
            }
            continue ;
        }
        value = ft_stack_at(machine->a, index)->value;
        bsize = machine->b->size;
        if (bsize > 0)
            old_max = ft_stack_at(machine->b, *imax)->value;
        ft_apply_rot(machine, best.distance_a, best.distance_b);
        if (bsize > 0)
            *imax = ft_mod((ssize_t)*imax - best.distance_b, (ssize_t)bsize);
        ft_machine_apply(machine, PB);
        if (bsize == 0)
            *imax = 0;
        else if (value > old_max)
            *imax = 0;
        else
            (*imax)++;
        remaining--;
    }
}

static size_t ft_find_rank(t_stack *stack, int32_t rank)
{
    size_t i;

    i = 0;
    while (i < stack->size)
    {
        if (ft_stack_at(stack, i)->value == rank)
            return (i);
        i++;
    }
    return (stack->size);
}

static void ft_push_remaining_max(t_machine *machine, size_t imax)
{
    size_t index;
    size_t size;
    size_t bsize;
    ssize_t distance_a;
    ssize_t distance_b;

    size = machine->a->size;
    index = ft_find_rank(machine->a, (int32_t)(machine->input_size - 1));
    if (index == size)
        return ;
    distance_a = (ssize_t)index;
    if (index > size / 2)
        distance_a -= (ssize_t)size;
    bsize = machine->b->size;
    distance_b = 0;
    if (bsize > 0)
    {
        distance_b = (ssize_t)imax;
        if (imax > bsize / 2)
            distance_b -= (ssize_t)bsize;
    }
    ft_apply_rot(machine, distance_a, distance_b);
    ft_machine_apply(machine, PB);
}

static void ft_push_back_all(t_machine *machine)
{
    while (machine->b->size > 0)
        ft_machine_apply(machine, PA);
}

void ft_apply_medium(t_machine *machine, int32_t control)
{
    int32_t nwindows;
    int32_t swindow;
    int32_t lo;
    int32_t hi;
    int32_t i;
    size_t imax;
    size_t radius;

    if (machine->input_size <= 1)
        return ;
    if (machine->input_size <= 3)
    {
        ft_sort_three(machine);
        return ;
    }
    ft_get_window_params(machine->input_size, &nwindows, &swindow, control);
    radius = 3 * isqrt_up(machine->input_size);
    imax = 0;
    i = 0;
    while (i < nwindows)
    {
        lo = i * swindow;
        hi = lo + swindow;
        if (hi > (int32_t)machine->input_size)
            hi = (int32_t)machine->input_size;
        ft_process_window(machine, &imax, lo, hi, radius);
        i++;
    }
    ft_push_remaining_max(machine, imax);
    ft_push_back_all(machine);
}
