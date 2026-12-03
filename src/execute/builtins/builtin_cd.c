/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/06 21:24:36 by qixu              #+#    #+#             */
/*   Updated: 2026/10/04 16:47:17 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_cd_path(t_shell *shell, char **argv)
{
	if (!argv[1])
	{
		if (get_env_value(shell->envp, "HOME") == NULL)
		{
			ft_putendl_fd("minishell: cd: HOME not set", 2);
			return (NULL);
		}
		return (get_env_value(shell->envp, "HOME"));
	}
	else if (ft_strncmp(argv[1], "-", 2) == 0)
	{
		if (get_env_value(shell->envp, "OLDPWD") == NULL)
		{
			ft_putendl_fd("minishell: cd: OLDPWD not set", 2);
			return (NULL);
		}
		return (get_env_value(shell->envp, "OLDPWD"));
	}
	return (argv[1]);
}

static int	exec_cd(char *path, int is_dash)
{
	if (chdir(path) == 0)
	{
		if (is_dash)
			printf("%s\n", path);
		return (0);
	}
	ft_putstr_fd("minishell: cd: ", 2);
	perror(path);
	return (1);
}

static void	update_pwd_vars(t_shell *shell, char *old_pwd)
{
	char	new_pwd[1024];

	if (old_pwd != NULL)
		set_env_value(shell, "OLDPWD", old_pwd);
	if (getcwd(new_pwd, sizeof(new_pwd)) != NULL)
		set_env_value(shell, "PWD", new_pwd);
}

int	builtin_cd(t_shell *shell, char **argv)
{
	char	*path;
	char	old_pwd[1024];
	int		is_dash;

	if (!argv)
		return (1);
	if (argv[1] && argv[2] != NULL)
	{
		ft_putendl_fd("minishell: cd: too many arguments", 2);
		return (2);
	}
	is_dash = (argv[1] && ft_strncmp(argv[1], "-", 2) == 0);
	path = get_cd_path(shell, argv);
	if (!path)
		return (1);
	if (getcwd(old_pwd, sizeof(old_pwd)) == NULL)
		old_pwd[0] = '\0';
	if (exec_cd(path, is_dash) == 0)
	{
		update_pwd_vars(shell, old_pwd);
		return (0);
	}
	return (1);
}
