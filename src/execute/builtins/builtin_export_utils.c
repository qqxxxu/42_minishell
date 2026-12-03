/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/06 21:07:39 by qixu              #+#    #+#             */
/*   Updated: 2026/10/04 19:47:55 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_export_key(char *str)
{
	int	i;

	if (!str || str[0] == '=' || str[0] == '\0')
		return (0);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

int	get_key_len(char *str)
{
	char	*pos;
	int		key_len;

	pos = ft_strchr(str, '=');
	if (pos == NULL)
		return (ft_strlen(str));
	key_len = ft_strlen(str) - ft_strlen(pos);
	return (key_len);
}

int	find_key_index(char **envp, char *str, int key_len)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if ((ft_strncmp(envp[i], str, key_len) == 0) && (envp[i][key_len] == '='
			|| envp[i][key_len] == '\0'))
			return (i);
		i++;
	}
	return (-1);
}

char	**append_env(char **envp, char *new_env)
{
	int		len;
	int		i;
	char	**new_envp;

	i = 0;
	len = env_len(envp);
	new_envp = malloc(sizeof(char *) * (len + 2));
	if (!new_envp)
		return (NULL);
	while (i < len)
	{
		new_envp[i] = envp[i];
		i++;
	}
	new_envp[i] = ft_strdup(new_env);
	if (!new_envp[i])
	{
		free(new_envp);
		return (NULL);
	}
	new_envp[i + 1] = NULL;
	free(envp);
	return (new_envp);
}
