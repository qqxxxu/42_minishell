/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 10:58:11 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:33:21 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*build_env_entry(char *key, char *value)
{
	char	*tmp;
	char	*new_var;

	tmp = ft_strjoin(key, "=");
	if (!tmp)
		return (NULL);
	new_var = ft_strjoin(tmp, value);
	free(tmp);
	return (new_var);
}

void	set_env_value(t_shell *shell, char *key, char *value)
{
	int		i;
	char	*new_var;
	char	**appended;

	if (!key || !value)
		return ;
	new_var = build_env_entry(key, value);
	if (!new_var)
		return ;
	i = find_key_index(shell->envp, key, ft_strlen(key));
	if (i != -1)
	{
		free(shell->envp[i]);
		shell->envp[i] = new_var;
		return ;
	}
	appended = append_env(shell->envp, new_var);
	free(new_var);
	if (appended)
		shell->envp = appended;
}
