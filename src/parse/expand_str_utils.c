/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_str_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:27:49 by quewonchin        #+#    #+#             */
/*   Updated: 2026/10/05 16:17:52 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*grab_varname(char *s)
{
	int		size;

	size = 0;
	while (ft_isalnum(s[size]) || s[size] == '_')
		size++;
	return (ft_substr(s, 0, size));
}

static int	expand_status(char **result, t_shell *shell, char **s)
{
	char	*v;

	v = ft_itoa(shell->status);
	if (!v)
		return (0);
	ft_strcat(result, v);
	free(v);
	if (!(*result))
		return (0);
	(*s)++;
	return (1);
}

static int	expand_var(char **result, t_shell *shell, char **s)
{
	char	*vn;
	char	*v;

	vn = grab_varname(*s + 1);
	if (!vn)
		return (0);
	v = get_env_value(shell->envp, vn);
	if (!v)
		v = "";
	ft_strcat(result, v);
	*s += ft_strlen(vn);
	free(vn);
	if (!(*result))
		return (0);
	return (1);
}

int	dollar_sign(t_shell *shell, char **result, char **s)
{
	if (*(*s + 1) == '?')
	{
		if (!expand_status(result, shell, s))
			return (0);
	}
	else if (ft_isalpha(*(*s + 1)) || *(*s + 1) == '_')
	{
		if (!expand_var(result, shell, s))
			return (0);
	}
	else if (ft_isdigit(*(*s + 1)))
		(*s)++;
	else
		strcat_char(result, **s);
	return (1);
}
