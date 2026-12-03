/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execve_status.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 15:30:38 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:58:09 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_valid_path(t_shell *shell, t_command *cmd, char **argv)
{
	char	*valid_path;

	valid_path = find_command_path(cmd->pathname, shell->envp);
	if (!valid_path)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd->pathname, 2);
		ft_putendl_fd(": command not found", 2);
		free_argv(argv);
		return (NULL);
	}
	return (valid_path);
}

static int	is_directory(char *path)
{
	struct stat	path_stat;

	if (stat(path, &path_stat) == 0)
		return (S_ISDIR(path_stat.st_mode));
	return (0);
}

static char	**exported_env(char **envp)
{
	char	**out;
	int		i;
	int		n;

	n = 0;
	i = -1;
	while (envp[++i])
	{
		if (ft_strchr(envp[i], '='))
			n++;
	}
	out = malloc(sizeof(char *) * (n + 1));
	if (!out)
		return (NULL);
	n = 0;
	i = -1;
	while (envp[++i])
	{
		if (ft_strchr(envp[i], '='))
			out[n++] = envp[i];
	}
	out[n] = NULL;
	return (out);
}

static int	perror_and_free(int error, char *pathname, char *path, char **argv)
{
	minishell_perror(pathname);
	free(path);
	free_argv(argv);
	return (error);
}

int	execve_status(t_shell *shell, t_command *cmd, char *path, char **argv)
{
	char	**env;

	if (is_directory(path))
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(path, 2);
		ft_putendl_fd(": Is a directory", 2);
		free(path);
		free_argv(argv);
		return (126);
	}
	if (access(path, F_OK) != 0)
		return (perror_and_free(127, cmd->pathname, path, argv));
	if (access(path, X_OK) != 0)
		return (perror_and_free(126, cmd->pathname, path, argv));
	env = exported_env(shell->envp);
	if (env)
		execve(path, argv, env);
	free(env);
	return (perror_and_free(EXIT_FAILURE, cmd->pathname, path, argv));
}
