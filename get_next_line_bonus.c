/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ihasbi <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 19:30:17 by ihasbi            #+#    #+#             */
/*   Updated: 2025/12/08 19:30:20 by ihasbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

char	*r_and_s(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes;
	char	*tmp;

	bytes = 1;
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (ft_strchr(stash, '\n') == NULL && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buffer), free(stash), stash = NULL, NULL);
		buffer[bytes] = '\0';
		tmp = ft_strjoin(stash, buffer);
		if (!tmp)
			return (free(buffer), NULL);
		free(stash);
		stash = tmp;
	}
	return (free(buffer), stash);
}

char	*just_line(char *stash)
{
	ssize_t	i;

	i = 0;
	if (!stash || stash[0] == '\0')
	{
		return (NULL);
	}
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\0')
		return (ft_substr(stash, 0, i));
	else
		return (ft_substr(stash, 0, i + 1));
}

char	*clear_stash(char *stash)
{
	size_t	i;
	char	*rest;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	rest = ft_substr(stash, i + 1, ft_strlen(stash) - (i + 1));
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (BUFFER_SIZE <= 0 || !(fd >= 0 && fd <= 1024))
		return (NULL);
	if (!stash[fd])
	{
		stash[fd] = ft_strdup("");
		if (!stash[fd])
			return (NULL);
	}
	stash[fd] = r_and_s(fd, stash[fd]);
	if (stash[fd] == NULL)
		return (NULL);
	line = just_line(stash[fd]);
	stash[fd] = clear_stash(stash[fd]);
	return (line);
}
