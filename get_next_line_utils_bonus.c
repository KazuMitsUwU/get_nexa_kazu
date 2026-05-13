/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sitrakaa <sitrakaa@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 16:11:00 by sitrakaa          #+#    #+#             */
/*   Updated: 2026/05/11 23:33:49 by sitrakaa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*res;
	size_t	i;
	size_t	j;

	if (!s2)
		return (NULL);
	if (!s1)
		s1 = "";
	res = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!res)
		return (NULL);
	i = 0;
	j = 0;
	while (s1[j])
		res[i++] = s1[j++];
	j = 0;
	while (s2[j])
		res[i++] = s2[j++];
	res[i] = '\0';
	return (res);
}

char	*ft_extract_line(char *stash)
{
	char	*line;
	size_t	i;

	i = 0;
	if (!stash || !stash[0])
		return (NULL);
	while (stash[i] && stash[i] != SEP)
		i++;
	if (stash[i] == SEP)
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != SEP)
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == SEP)
		line[i++] = SEP;
	line[i] = '\0';
	return (line);
}

char	*ft_update_stash(char *stash)
{
	char	*leftover;
	size_t	i;
	size_t	j;

	i = 0;
	if (!stash)
		return (NULL);
	while (stash[i] && stash[i] != SEP)
		i++;
	if (!stash[i])
		return (free(stash), NULL);
	i++;
	leftover = malloc(ft_strlen(stash) - i + 1);
	if (!leftover)
		return (free(stash), NULL);
	j = 0;
	while (stash[i])
		leftover[j++] = stash[i++];
	leftover[j] = '\0';
	free(stash);
	if (!leftover[0])
		return (free(leftover), NULL);
	return (leftover);
}
