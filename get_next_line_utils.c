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
