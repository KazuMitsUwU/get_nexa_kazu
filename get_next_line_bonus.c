/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sitrakaa <sitrakaa@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 13:23:36 by sitrakaa          #+#    #+#             */
/*   Updated: 2026/05/11 23:33:48 by sitrakaa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	ft_has_sep(char *stash)
{
	size_t	k;

	k = 0;
	while (stash[k] && stash[k] != SEP)
		k++;
	return (stash[k] == SEP);
}

static char	*ft_append_block(char *stash, char *block, int bytes)
{
	char	*tmp;

	block[bytes] = '\0';
	tmp = stash;
	stash = ft_strjoin(stash, block);
	free(tmp);
	return (stash);
}

char	*ft_read_to_stash(char *stash, int fd)
{
	char	*block;
	int		bytes;

	block = malloc(BUFFER_SIZE + 1);
	if (!block)
		return (NULL);
	bytes = 1;
	while (bytes > 0)
	{
		bytes = read(fd, block, BUFFER_SIZE);
		if (bytes == -1)
			return (free(block), free(stash), NULL);
		stash = ft_append_block(stash, block, bytes);
		if (!stash || ft_has_sep(stash))
			break ;
	}
	free(block);
	if (stash && !stash[0])
		return (free(stash), NULL);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = ft_read_to_stash(stash[fd], fd);
	if (!stash[fd])
		return (NULL);
	line = ft_extract_line(stash[fd]);
	stash[fd] = ft_update_stash(stash[fd]);
	return (line);
}
