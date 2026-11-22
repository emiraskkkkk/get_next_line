/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masik <masik@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:31:31 by masik             #+#    #+#             */
/*   Updated: 2026/11/21 18:19:36 by masik            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*gnl_release(char *stash)
{
	free(stash);
	return (NULL);
}

static char	*gnl_append(char *stash, char *buffer)
{
	char	*new_stash;

	new_stash = gnl_strjoin(stash, buffer);
	free(stash);
	return (new_stash);
}

static char	*gnl_read(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes;

	buffer = malloc(GNL_READ_SIZE + 1);
	if (!buffer)
		return (gnl_release(stash));
	bytes = 1;
	while (bytes > 0 && !gnl_has_newline(stash))
	{
		bytes = read(fd, buffer, GNL_READ_SIZE);
		if (bytes > 0)
		{
			buffer[bytes] = '\0';
			stash = gnl_append(stash, buffer);
			if (!stash)
				break ;
		}
	}
	free(buffer);
	if (bytes < 0)
		return (gnl_release(stash));
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		stash = gnl_release(stash);
		return (NULL);
	}
	stash = gnl_read(fd, stash);
	if (!stash)
		return (NULL);
	line = gnl_extract_line(stash);
	if (!line)
	{
		stash = gnl_release(stash);
		return (NULL);
	}
	stash = gnl_trim_stash(stash);
	return (line);
}
