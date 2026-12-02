/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:16:12 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/02 17:46:29 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_putnbr_fd(int n, int fd)
{
	int32_t number;
	if (n == -2147483648)
	{
		write(2, "-2147483648", fd);
		return ;
	}
	if (n < 0)
	{
		write(1, "-", fd);
		n = -n;
	}
	if (n / 10)
		ft_putnbr_fd(n / 10, fd);
	number = n % 10 + '0';
	write(2, &number, 1);
}

static void	display_disorder(float disorder)
{
	int32_t scaled;

	scaled = (int32_t)(disorder * 10000.0f);
	ft_putnbr_fd(scaled / 100, 2);
	write(2, ".", 1);
	if (scaled % 100 < 10)
		write(2, "0", 1);
	ft_putnbr_fd(scaled % 100, 2);
	write(2, "%", 1);
	write(2, "\n", 1);
}

static void	display_adaptive(t_stats stats)
{
	if (stats.disorder == 0)
		write(2, "None\n", 5);
	else if (stats.disorder < 0.2)
		write(2, "Adaptive / O(n^2)\n", 18);
	else if (stats.disorder < 0.5)
		write(2, "Adaptive / O(n√n)\n", 20);
	else
		write(2, "Adaptive / O(n log n)\n", 22);
}

static void	display_strat(t_strat strat, t_stats stats)
{
	if (strat == SIMPLE)
		write(2, "Simple / O(n^2)\n", 16);
	else if (strat == MEDIUM)
		write(2, "Medium / O(n√n)\n", 18);
	else if (strat == COMPLEX)
		write(2, "Complex / O(n log n)\n", 21);
	else
		display_adaptive(stats);
}

void	display_op_count(t_stats stats)
{
	write(2, "[bench] sa: ", 12);
	ft_putnbr_fd(stats.count[SA], 2);
	write(2, " sb: ", 5);
	ft_putnbr_fd(stats.count[SB], 2);
	write(2, " ss: ", 5);
	ft_putnbr_fd(stats.count[SS], 2);
	write(2, " pa: ", 5);
	ft_putnbr_fd(stats.count[PA], 2);
	write(2, " pb: ", 5);
	ft_putnbr_fd(stats.count[PB], 2);
	write(2, "\n", 1);
	write(2, "[bench] ra: ", 12);
	ft_putnbr_fd(stats.count[RA], 2);
	write(2, " rb: ", 5);
	ft_putnbr_fd(stats.count[RB], 2);
	write(2, " rr: ", 5);
	ft_putnbr_fd(stats.count[RR], 2);
	write(2, " rra: ", 6);
	ft_putnbr_fd(stats.count[RRA], 2);
	write(2, " rrb: ", 6);
	ft_putnbr_fd(stats.count[RRB], 2);
	write(2, " rrr: ", 6);
	ft_putnbr_fd(stats.count[RRR], 2);
	write(2, "\n", 1);
}

void	ft_bench(t_strat strat, t_stats stats)
{
	int32_t	total_ops;

	total_ops = stats.count[SA] +  stats.count[SB] +  stats.count[SS] + 
		 stats.count[PA] +  stats.count[PB] +  stats.count[RA] + 
		 stats.count[RB] +  stats.count[RR] +  stats.count[RRA] + 
		 stats.count[RRB] +  stats.count[RRR];
	write(2, "[bench] disorder: ", 18);
	display_disorder(stats.disorder);
	write(2, "[bench] strategy: ", 18);
	display_strat(strat, stats);
	write(2, "[bench] total_ops: ", 19);
	ft_putnbr_fd(total_ops, 2);
	write(2, "\n", 1);
	display_op_count(stats);	
}
