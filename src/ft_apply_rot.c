/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_apply_rot.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:40:04 by albaz             #+#    #+#             */
/*   Updated: 2026/12/03 15:29:41 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_rep(t_machine *m, int op, ssize_t n)
{
	while (n-- > 0)
		ft_machine_apply(m, op);
}

void	ft_apply_rot(t_machine *m, ssize_t da, ssize_t db)
{
	ft_rep(m, RA, da);
	ft_rep(m, RRA, -da);
	ft_rep(m, RB, db);
	ft_rep(m, RRB, -db);
}
