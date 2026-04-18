
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lscheirm <lscheirm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 19:29:27 by lscheirm          #+#    #+#             */
/*   Updated: 2026/03/22 20:03:00 by lscheirm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include "get_next_line.h"

char	*extract_line(char *str, char *buffer, int new_line_index)
{
	char	*result;
	char	*index_after_newline;
	size_t	len_str_after_newline;
	char	*old_str;

	index_after_newline = &str[new_line_index + 1];
	len_str_after_newline = ft_strlen(index_after_newline);
	free(buffer);
	result = ft_substr(str, 0, new_line_index + 1);
	if (!result)
		return (NULL);
	old_str = str;
	str = ft_substr(str,new_line_index + 1, len_str_after_newline);
	free(old_str);
	return (result);

}

char	*end_or_error(ssize_t bytes_read, char *buffer, char **str)
{
	char	*result;

	if (bytes_read == (0))
	{
		free(buffer);
		result = *str;
		*str = NULL;
		return (result);
	}
	if (bytes_read == -1)
	{
		free(buffer);
		free(*str);
		*str = NULL;
		return (*str);
	}
	return (NULL);
}
char	*get_next_line(int fd)
{
	static char	*str;
	char		*old_str;
	char		*buffer;
	ssize_t		bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		old_str = str;
		str = ft_strjoin(str, buffer);
		free(old_str);
		if (!str)
		{
			free(buffer);
			return (NULL);
		}
		if (find_newline(str) != (-1))
			return (extract_line(str, buffer, find_newline(str)));
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	return (end_or_error(bytes_read, buffer, &str));
}

