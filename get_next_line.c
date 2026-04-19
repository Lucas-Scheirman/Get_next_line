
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

char	*get_next_line(int fd)
{
	static char	buffer [BUFFER_SIZE + 1];
	ssize_t		bytes_read;

	bytes_read = 1;
	if(buffer[0] == '\0')
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		buffer[bytes_read] = '\0';
	}
	if (bytes_read != 0 && bytes_read != -1)
		return (find_newline(bytes_read, buffer, fd));
	return (NULL);
}
char *find_newline(ssize_t bytes_read, char *buffer,int fd)
{
	char		*line;
	char 		*old_line;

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
		if(bytes_read == -1)
			{
				free(line);
				return (NULL);
			}
		buffer[bytes_read] = '\0';
	}
	return (line);
}

char *return_line(char *line, char *buffer)
{
	size_t		new_line_index;

	new_line_index = find_newline_char(line) + 1;
	while(line[new_line_index])
		{
			line[new_line_index] = '\0';
			new_line_index++;
		}
		ft_memcpy(buffer,  &buffer[find_newline_char(buffer) + 1] ,ft_strlen(&buffer[find_newline_char(buffer) + 1]) + 1);
	return (line);
}

#include <stdio.h>
#include <fcntl.h>
int main(void)
{
    int     fd;
    char    *line;

    fd = open("fichier.txt", O_RDONLY);


    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
