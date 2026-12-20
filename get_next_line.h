/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masik <masik@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:32:12 by masik             #+#    #+#             */
/*   Updated: 2026/12/20 18:28:41 by masik            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# if BUFFER_SIZE > 0
#  define GNL_READ_SIZE BUFFER_SIZE
# else
#  define GNL_READ_SIZE 1
# endif

char	*get_next_line(int fd);
int		gnl_next(int fd);
char	*gnl_grow(char *line, size_t *capacity);

#endif
