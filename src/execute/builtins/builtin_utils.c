/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:41:53 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 14:29:04 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	dispatch_builtin(t_shell *shell, char **argv)
{
	if (!ft_strcmp(argv[0], "echo"))
		return (builtin_echo(shell, argv));
	if (!ft_strcmp(argv[0], "pwd"))
		return (builtin_pwd(shell, argv));
	if (!ft_strcmp(argv[0], "env"))
		return (builtin_env(shell, argv));
	if (!ft_strcmp(argv[0], "unset"))
		return (builtin_unset(shell, argv));
	if (!ft_strcmp(argv[0], "export"))
		return (builtin_export(shell, argv));
	if (!ft_strcmp(argv[0], "cd"))
		return (builtin_cd(shell, argv));
	if (!ft_strcmp(argv[0], "exit"))
		return (builtin_exit(shell, argv));
	return (0);
}

int	is_builtin(char *str)
{
	if (!str)
		return (0);
	return (!ft_strcmp(str, "echo") || !ft_strcmp(str, "pwd") || !ft_strcmp(str,
			"env") || !ft_strcmp(str, "unset") || !ft_strcmp(str, "export")
		|| !ft_strcmp(str, "cd") || !ft_strcmp(str, "exit"));
}

int	run_builtin(t_shell *shell, t_command *command)
{
	char	**argv;
	int		ret;

	argv = build_argv(shell, command);
	if (!argv)
		return (1);
	ret = dispatch_builtin(shell, argv);
	free_argv(argv);
	return (ret);
}
