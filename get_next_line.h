/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masik <masik@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:32:12 by masik             #+#    #+#             */
/*   Updated: 2026/11/21 17:32:15 by masik            ###   ########.fr       */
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
size_t	gnl_strlen(const char *s);
int		gnl_has_newline(const char *s);
char	*gnl_strjoin(const char *s1, const char *s2);
char	*gnl_extract_line(const char *stash);
char	*gnl_trim_stash(char *stash);

#endif
