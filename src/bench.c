/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:16:12 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/03 10:04:37 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_bench(t_strat strat, t_stats stats)
{
	int32_t	total_ops;

	total_ops = stats.count[SA] + stats.count[SB] + stats.count[SS]
		+ stats.count[PA] + stats.count[PB] + stats.count[RA] + stats.count[RB]
		+ stats.count[RR] + stats.count[RRA] + stats.count[RRB]
		+ stats.count[RRR];
	write(2, "[bench] disorder: ", 18);
	display_disorder(stats.disorder);
	write(2, "[bench] strategy: ", 18);
	display_strat(strat, stats);
	write(2, "[bench] total_ops: ", 19);
	ft_putnbr_fd(total_ops, 2);
	write(2, "\n", 1);
	display_op_count(stats);
}
