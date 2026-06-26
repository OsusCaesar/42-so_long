/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 11:29:07 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/07/21 15:48:20 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*get_next_line(int fd)
{
	char		*buffer;
	char		*line;
	static char	*prev[FD_MAX];

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	if (BUFFER_SIZE <= 0 || fd < 0 || read(fd, 0, 0) < 0)
	{
		ft_free(&buffer);
		ft_free(&(prev[fd]));
		return (NULL);
	}
	line = read_line(fd, prev[fd], buffer);
	ft_free(&buffer);
	if (!line)
		return (NULL);
	prev[fd] = extract_next_line(line);
	return (line);
}

char	*read_line(int fd, char *prev_fd, char *buffer)
{
	int		b_read;
	char	*tmp;

	b_read = 1;
	while (b_read > 0)
	{
		b_read = read(fd, buffer, BUFFER_SIZE);
		if (!b_read)
			break ;
		buffer[b_read] = '\0';
		if (prev_fd)
		{
			tmp = prev_fd;
			prev_fd = ft_strjoin(prev_fd, buffer);
			ft_free(&tmp);
		}
		else
			prev_fd = ft_strdup(buffer);
		if (ft_strchr(prev_fd, '\n'))
			break ;
	}
	return (prev_fd);
}

char	*extract_next_line(char *line)
{
	size_t	i;
	char	*new_prev;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (!line[i])
		return (NULL);
	new_prev = ft_substr(line, i + 1, ft_strlen(line) - i);
	if (new_prev[0] == '\0')
		ft_free(&new_prev);
	line[i + 1] = '\0';
	return (new_prev);
}

void	ft_free(char **to_free)
{
	if (*to_free)
	{
		free(*to_free);
		*to_free = NULL;
	}
}
