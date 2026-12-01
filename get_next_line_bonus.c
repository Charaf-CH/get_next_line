/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chel-bou <chel-bou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:05:02 by chel-bou          #+#    #+#             */
/*   Updated: 2026/12/01 21:34:02 by chel-bou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	read_to_stash(char **stash, int fd, size_t buffer_size)
{
	char	*buffer;
	char	*new_stash;
	ssize_t	bytes_read;

	buffer = malloc(buffer_size + 1);
	if (!buffer)
		return (-1);
	while (!*stash || !ft_strchr(*stash, '\n'))
	{
		bytes_read = read(fd, buffer, buffer_size);
		if (bytes_read <= 0)
			return (free(buffer), (int)bytes_read);
		buffer[bytes_read] = '\0';
		new_stash = ft_strjoin(*stash, buffer);
		if (!new_stash)
			return (free(buffer), -1);
		free(*stash);
		*stash = new_stash;
	}
	free(buffer);
	return (0);
}

char	*extract_line(char *stash)
{
	char	*line;
	char	*newline;
	size_t	len;
	size_t	i;

	if (!stash || !*stash)
		return (NULL);
	newline = ft_strchr(stash, '\n');
	if (!newline)
		len = ft_strlen(stash);
	else
		len = newline - stash + 1;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

int	update_stash(char **stash)
{
	char	*newline;
	char	*new_stash;
	size_t	len;

	if (!*stash)
		return (0);
	newline = ft_strchr(*stash, '\n');
	if (!newline || !*(newline + 1))
	{
		free(*stash);
		*stash = NULL;
		return (0);
	}
	len = ft_strlen(newline + 1);
	new_stash = ft_substr(*stash, newline - *stash + 1, len);
	if (!new_stash)
		return (-1);
	free(*stash);
	*stash = new_stash;
	return (0);
}

char	*free_stash(char **stash)
{
	free(*stash);
	*stash = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash[FD_MAX];
	char		*line;
	size_t		buffer_size;

	if (fd < 0 || fd > FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	buffer_size = BUFFER_SIZE;
	if (read_to_stash(&stash[fd], fd, buffer_size) < 0)
		return (free_stash(&stash[fd]));
	line = extract_line(stash[fd]);
	if (!line)
		return (free_stash(&stash[fd]));
	if (update_stash(&stash[fd]) < 0)
	{
		free(line);
		return (free_stash(&stash[fd]));
	}
	return (line);
}
