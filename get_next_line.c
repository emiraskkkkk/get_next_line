/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masik <masik@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:31:31 by masik             #+#    #+#             */
/*   Updated: 2026/12/20 18:28:25 by masik            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char	*line;
	size_t	len;
	size_t	capacity;
	int		c;

	line = NULL;
	len = 0;
	capacity = 0;
	c = gnl_next(fd);
	while (c >= 0)
	{
		if (len + 1 >= capacity)
			line = gnl_grow(line, &capacity);
		if (!line)
			return (gnl_next(-1), NULL);
		line[len++] = c;
		if (c == '\n')
			break ;
		c = gnl_next(fd);
	}
	if (c == -1)
		return (free(line), NULL);
	if (line)
		line[len] = '\0';
	return (line);
}
