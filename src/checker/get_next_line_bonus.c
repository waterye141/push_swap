/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aboughad <aboughad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 10:29:35 by aboughad          #+#    #+#             */
/*   Updated: 2026/12/03 15:26:05 by aboughad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

char	*extract_line(char *s, int end)
{
	char	*line;

	line = malloc(end + 1);
	if (!line)
		return (NULL);
	ft_memcpy(line, s, end);
	line[end] = '\0';
	return (line);
}

char	*end_read(char *temp, char **line, char **stash)
{
	free(temp);
	*line = *stash;
	*stash = NULL;
	return (*line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*temp;
	int			bytes_read;

	if (BUFFER_SIZE <= 0)
		return (NULL);
	temp = malloc((size_t)BUFFER_SIZE + 1);
	if (!temp)
		return (NULL);
	while (find_newline(stash) < 0)
	{
		bytes_read = read(fd, temp, BUFFER_SIZE);
		if (bytes_read <= 0)
			return (end_read(temp, &line, &stash));
		temp[bytes_read] = '\0';
		stash = ft_strjoin(stash, temp);
	}
	free(temp);
	line = extract_line(stash, find_newline(stash) + 1);
	stash = ft_substr(stash, find_newline(stash) + 1);
	return (line);
}
