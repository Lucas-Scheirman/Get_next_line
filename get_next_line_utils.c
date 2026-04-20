/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lscheirm <lscheirm@student.42.be>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 00:34:14 by lscheirm          #+#    #+#             */
/*   Updated: 2026/04/21 00:34:17 by lscheirm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	y;
	size_t	i;
	char	*str;

	if (!s1)
		s1 = "";
	i = 0;
	y = 0;
	str = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!str)
		return (NULL);
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	while (s2[y])
	{
		str[i] = s2[y];
		i++;
		y++;
	}
	str[i] = 0;
	return (str);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	find_newline_char(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
		{
			return (i);
		}
		i++;
	}
	return (-1);
}

char	*return_line(char *line, char *buffer)
{
	size_t	index_after_new_line_line;
	size_t	i;
	size_t	index_after_new_line_buffer;

	index_after_new_line_line = find_newline_char(line) + 1;
	index_after_new_line_buffer = find_newline_char(buffer) + 1;
	i = 0;
	while (line[index_after_new_line_line])
	{
		line[index_after_new_line_line] = '\0';
		index_after_new_line_line++;
	}
	while (buffer[index_after_new_line_buffer])
	{
		buffer[i] = buffer[index_after_new_line_buffer];
		index_after_new_line_buffer++;
		i++;
	}
	buffer[i] = '\0';
	return (line);
}

char	*find_newline(ssize_t bytes_read, char *buffer, int fd)
{
	char	*line;
	char	*old_line;

	line = NULL;
	while (bytes_read > 0)
	{
		old_line = line;
		line = ft_strjoin(line, buffer);
		free(old_line);
		if (!(line))
			return (NULL);
		if (find_newline_char(line) != (-1))
			return (return_line(line, buffer));
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(line);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
	}
	return (line);
}
