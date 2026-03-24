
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

#include "get_next_line.h"

char	*extract_line(char *str, char *buffer, int new_line_pos)
{
	char	*result;

	free(buffer);
	result = malloc(new_line_pos + 2);
	if (!result)
		return (NULL);
	ft_memcpy(result, str, new_line_pos + 1);
	result[new_line_pos + 1] = '\0';
	ft_memmove(str, &str[new_line_pos + 1], ft_strlen(str) + 1);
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
