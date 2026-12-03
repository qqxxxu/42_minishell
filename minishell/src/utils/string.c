/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/02 13:25:50 by username          #+#    #+#             */
/*   Updated: 2026/10/04 16:52:50 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	strcat_char(char **dest, char c)
{
	int		dsize;
	char	*new;

	dsize = ft_strlen(*dest);
	new = malloc(sizeof(char) * (dsize + 2));
	if (!new)
	{
		free(*dest);
		*dest = NULL;
		return ;
	}
	ft_strlcpy(new, *dest, dsize + 1);
	new[dsize] = c;
	new[dsize + 1] = '\0';
	free(*dest);
	*dest = new;
}

int	has_quotes(char *s)
{
	return (ft_strrchr(s, '\"') || ft_strrchr(s, '\''));
}

int	is_blank(char *s)
{
	while (*s)
	{
		if (!(*s == ' ' || *s == '\t'))
			return (0);
		s++;
	}
	return (1);
}

int	has_slash(char *s)
{
	return (ft_strchr(s, '/') != NULL);
}
