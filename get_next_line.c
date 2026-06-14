/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marbelas <marbelas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/09 18:52:25 by marbelas          #+#    #+#             */
/*   Updated: 2026/06/14 18:32:04 by marbelas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*clear_error(char *line, char *buf)
{
	free(line);
	free(buf);
	return (NULL);
}

static char	*read_file(char *star, int fd, char *buf)
{
	char	*temp;
	ssize_t	bytes_read;

	bytes_read = 1;
	while (bytes_read > 0 && (!star || !ft_strchr(star, '\n')))
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read < 0)
			return (clear_error(star, buf));
		if (bytes_read == 0)
			break ;
		buf[bytes_read] = '\0';
		temp = ft_strjoin(star, buf);
		if (!temp)
			return (clear_error(star, buf));
		free(star);
		star = temp;
	}
	free(buf);
	return (star);
}

static char	*extract_line(char *fullbuf, char **rest)
{
	char	*newline;
	char	*line;
	size_t	pos;

	if (!fullbuf || *fullbuf == '\0')
	{
		free(fullbuf);
		return (NULL);
	}
	newline = ft_strchr(fullbuf, '\n');
	if (newline)
	{
		pos = newline - fullbuf;
		*rest = ft_substr(fullbuf, pos + 1, ft_strlen(fullbuf) - (pos + 1));
		line = ft_substr(fullbuf, 0, pos + 1);
		free(fullbuf);
		return (line);
	}
	*rest = NULL;
	return (fullbuf);
}

static char	*check_rest(char **rest, char **line)
{
	char	*temp;
	char	*result;
	size_t	pos;

	if (!(*rest))
		return (NULL);
	temp = ft_strchr(*rest, '\n');
	if (temp)
	{
		pos = temp - (*rest);
		result = ft_substr(*rest, 0, pos + 1);
		temp = ft_substr(*rest, pos + 1, ft_strlen(*rest) - (pos + 1));
		free(*rest);
		*rest = temp;
		return (result);
	}
	*line = ft_substr(*rest, 0, ft_strlen(*rest));
	free(*rest);
	*rest = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*result;
	char		*buf;
	char		*fullbuf;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	fullbuf = NULL;
	result = check_rest(&rest, &fullbuf);
	if (result)
		return (result);
	buf = (char *)malloc(BUFFER_SIZE + 1);
	if (!buf)
	{
		free(fullbuf);
		return (NULL);
	}
	fullbuf = read_file(fullbuf, fd, buf);
	return (extract_line(fullbuf, &rest));
}
