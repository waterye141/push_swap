/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 10:37:24 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/08 15:06:51 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

void	free_all(t_context *ctx, t_machine *machine)
{
	if (ctx)
	{
		free(ctx->arr);
		free(ctx->rank);
		free(ctx);
	}
	if (machine)
	{
		free_stack(&machine->a);
		free_stack(&machine->b);
		free(machine);
	}
}

static uint8_t	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 || *s2)
	{
		if (*s1 != *s2)
			return (1);
		s1++;
		s2++;
	}
	return (0);
}

static uint8_t	exec_instruct(char *instruct, t_machine *machine)
{
	if (!ft_strcmp(instruct, "sa\n"))
		return (ft_machine_apply(machine, SA));
	if (!ft_strcmp(instruct, "sb\n"))
		return (ft_machine_apply(machine, SB));
	if (!ft_strcmp(instruct, "ss\n"))
		return (ft_machine_apply(machine, SS));
	if (!ft_strcmp(instruct, "pa\n"))
		return (ft_machine_apply(machine, PA));
	if (!ft_strcmp(instruct, "pb\n"))
		return (ft_machine_apply(machine, PB));
	if (!ft_strcmp(instruct, "ra\n"))
		return (ft_machine_apply(machine, RA));
	if (!ft_strcmp(instruct, "rb\n"))
		return (ft_machine_apply(machine, RB));
	if (!ft_strcmp(instruct, "rr\n"))
		return (ft_machine_apply(machine, RR));
	if (!ft_strcmp(instruct, "rra\n"))
		return (ft_machine_apply(machine, RRA));
	if (!ft_strcmp(instruct, "rrb\n"))
		return (ft_machine_apply(machine, RRB));
	if (!ft_strcmp(instruct, "rrr\n"))
		return (ft_machine_apply(machine, RRR));
	return (0);
}

static void	check_exec(t_machine *machine, t_context *ctx)
{
	char	*instruct;

	instruct = get_next_line(0);
	while (instruct)
	{
		if (!exec_instruct(instruct, machine))
		{
			free(instruct);
			free_all(ctx, machine);
			write(2, "Error\n", 6);
			exit(EXIT_FAILURE);
		}
		free(instruct);
		instruct = get_next_line(0);
	}
	free(instruct);
}

int	main(int ac, const char **av)
{
	t_context	*ctx;
	t_machine	*machine;

	if (ac < 2)
		return (0);
	machine = ft_calloc(1, sizeof(t_machine));
	ctx = ft_calloc(1, sizeof(t_context));
	if (!init_context(ctx) || !ft_parser(++av, ac, ctx)
		|| !ft_validator(ctx) || !ft_init_machine(machine, ctx))
	{
		write(2, "Error\n", 6);
		free_all(ctx, machine);
		exit(EXIT_FAILURE);
	}
	check_exec(machine, ctx);
	if (!ft_machine_is_sorted(machine))
		write(1, "KO\n", 3);
	else
		write(1, "OK\n", 3);
	free_all(ctx, machine);
	exit(EXIT_SUCCESS);
}
