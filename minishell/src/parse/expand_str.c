/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:27:49 by quewonchin        #+#    #+#             */
/*   Updated: 2026/10/05 16:42:55 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	dollar_sign_or_free(t_shell *shell, char **result, char **s)
{
	if (!dollar_sign(shell, result, s))
	{
		free(*result);
		return (0);
	}
	return (1);
}

static int	change_state(int no_state, int *state, char c)
{
	if (no_state)
		return (0);
	if (*state == 0 && (c == '\'' || c == '\"'))
	{
		*state = 1 + (c == '\"');
		return (1);
	}
	else if ((*state == 1 && c == '\'') || (*state == 2 && c == '\"'))
	{
		*state = 0;
		return (1);
	}
	return (0);
}

// returns a string with all its variables ($VAR) expanded.
char	*expand_str(t_shell *shell, char *s, int no_vars, int no_state)
{
	char	*result;
	int		state;

	if (s == NULL)
		return (NULL);
	result = ft_calloc(sizeof(char), 1);
	if (!result)
		return (NULL);
	state = 0;
	while (*s)
	{
		if (!no_vars && (state == 0 || state == 2) && *s == '$')
		{
			if (!dollar_sign_or_free(shell, &result, &s))
				return (NULL);
		}
		else if (!change_state(no_state, &state, *s))
		{
			strcat_char(&result, *s);
			if (!result)
				return (NULL);
		}
		s++;
	}
	return (result);
}
