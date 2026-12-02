/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:46:28 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/01 18:47:51 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_bzero(void *s, size_t n)
{
	unsigned char	*str;

	str = s;
	while (n--)
		*str++ = 0;
}


void	*ft_calloc(size_t nmemb, size_t size)
{
	char			*buf;

	if (nmemb == 0 || size == 0)
	{
		buf = malloc(1);
		if (!buf)
			return (NULL);
		buf[0] = '\0';
		return (buf);
	}
	if (nmemb > (size_t)-1 / size)
		return (NULL);
	buf = malloc(nmemb * size);
	if (!buf)
		return (NULL);
	ft_bzero(buf, (nmemb * size));
	return (buf);
}

