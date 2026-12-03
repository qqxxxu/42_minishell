/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 16:53:05 by qchin             #+#    #+#             */
/*   Updated: 2026/10/04 16:53:09 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	free_copy(char **env, int j)
{
	while (j > 0)
		free(env[--j]);
	free(env);
}

char	**copy_env(char **env)
{
	int		i;
	int		j;
	char	**new_env;

	i = env_len(env);
	j = 0;
	new_env = malloc(sizeof(char *) * (i + 1));
	if (!new_env)
		return (NULL);
	while (env[j])
	{
		new_env[j] = ft_strdup(env[j]);
		if (!new_env[j])
		{
			free_copy(new_env, j);
			return (NULL);
		}
		j++;
	}
	new_env[j] = NULL;
	return (new_env);
}
