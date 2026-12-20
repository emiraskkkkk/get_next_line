/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masik <masik@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:30:37 by masik             #+#    #+#             */
/*   Updated: 2026/12/20 18:28:38 by masik            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*gnl_grow(char *line, size_t *capacity)
{
	char	*new_line;
	size_t	i;
	size_t	size;

	if (*capacity > (size_t) - 1 / 2)
		return (free(line), NULL);
	size = 64;
	if (*capacity)
		size = *capacity * 2;
	new_line = malloc(size);
	if (!new_line)
		return (free(line), NULL);
	i = 0;
	while (i + 1 < *capacity)
	{
		new_line[i] = line[i];
		i++;
	}
	free(line);
	*capacity = size;
	return (new_line);
}

int	gnl_next(int fd)
{
	static unsigned char	buffer[GNL_READ_SIZE];
	static ssize_t			count;
	static ssize_t			pos;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		pos = 0;
		count = 0;
		return (-1);
	}
	if (pos >= count)
	{
		count = read(fd, buffer, GNL_READ_SIZE);
		pos = 0;
		if (count < 0)
			return (-1);
		if (count == 0)
			return (-2);
	}
	return (buffer[pos++]);
}
