/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_search.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 12:43:56 by qixu              #+#    #+#             */
/*   Updated: 2026/10/04 16:52:51 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*build_path(char *dir, char *cmd)
{
	char	*tmp;
	char	*full;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	full = ft_strjoin(tmp, cmd);
	free(tmp);
	if (!full)
		return (NULL);
	return (full);
}

static int	is_regular_file(char *path)
{
	struct stat	st;

	if (stat(path, &st) != 0)
		return (0);
	return (!S_ISDIR(st.st_mode));
}

static char	*try_dirs(char **dirs, char *cmd)
{
	char	*full;
	int		i;

	i = 0;
	while (dirs[i])
	{
		full = build_path(dirs[i], cmd);
		if (full && access(full, X_OK) == 0 && is_regular_file(full))
			return (full);
		free(full);
		i++;
	}
	return (NULL);
}

static void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

char	*find_command_path(char *cmd, char **envp)
{
	char	**dirs;
	char	*path;

	if (ft_strlen(cmd) == 0)
		return (NULL);
	if (has_slash(cmd))
		return (ft_strdup(cmd));
	if (!envp || get_env_value(envp, "PATH") == NULL)
		return (NULL);
	dirs = ft_split(get_env_value(envp, "PATH"), ':');
	if (!dirs)
		return (NULL);
	path = try_dirs(dirs, cmd);
	free_split(dirs);
	return (path);
}
