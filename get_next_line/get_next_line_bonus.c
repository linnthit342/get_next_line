/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lwin <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/07 19:32:15 by lwin              #+#    #+#             */
/*   Updated: 2024/08/07 19:32:23 by lwin             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*clean_left_ov(char **left_ov)
{
	if (*left_ov)
	{
		free(*left_ov);
		*left_ov = NULL;
	}
	return (NULL);
}

char	*modify_line(char *line)
{
	char	*this_left_ov;
	int		i;

	i = 0;
	while (line[i] != '\n' && line[i] != '\0')
		i++;
	if (line[i] == 0)
		return (NULL);
	this_left_ov = ft_substr(line, i + 1, ft_strlen(line) - i);
	if (!this_left_ov)
		return (NULL);
	if (*this_left_ov == 0)
	{
		free(this_left_ov);
		this_left_ov = NULL;
	}
	line[i + 1] = '\0';
	return (this_left_ov);
}

char	*put_line(int fd, char *left_ov, char *buffer)
{
	char	*tmp;
	int		rd_bytes;

	rd_bytes = 1;
	while (rd_bytes != 0)
	{
		rd_bytes = read(fd, buffer, BUFFER_SIZE);
		if (rd_bytes == -1)
			return (0);
		else if (rd_bytes == 0)
			break ;
		buffer[rd_bytes] = '\0';
		if (!left_ov)
			left_ov = ft_strdup("");
		tmp = left_ov;
		left_ov = ft_strjoin(tmp, buffer);
		if (tmp)
			free(tmp);
		tmp = NULL;
		if (!left_ov)
			return (NULL);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (left_ov);
}

char	*get_next_line(int fd)
{
	static char	*left_ov[FD_MAX];
	char		*line;
	char		*buffer;
	char		*output;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (clean_left_ov(&left_ov[fd]));
	line = put_line(fd, left_ov[fd], buffer);
	free(buffer);
	if (!line)
		return (clean_left_ov(&left_ov[fd]));
	left_ov[fd] = modify_line(line);
	output = ft_strdup(line);
	free(line);
	if (!output)
		return (clean_left_ov(&left_ov[fd]));
	return (output);
}
