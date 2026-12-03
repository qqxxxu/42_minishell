/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_command.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 17:25:45 by qchin             #+#    #+#             */
/*   Updated: 2026/10/05 14:32:58 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	execute_command(t_shell *shell, t_command *command)
{
	char	**argv;
	char	*valid_path;

	argv = build_argv(shell, command);
	if (!argv)
		return (1);
	valid_path = get_valid_path(shell, command, argv);
	if (!valid_path)
		return (127);
	return (execve_status(shell, command, valid_path, argv));
}

int	run_command(t_shell *shell, t_command *command)
{
	int	ret;

	ret = apply_redirections(shell, command->redirection);
	close_heredocs(shell->job);
	if (ret == 1)
		return (1);
	if (is_builtin(command->pathname))
		return (run_builtin(shell, command));
	else if (command->pathname)
		return (execute_command(shell, command));
	return (0);
}

void	run_lone_builtin(t_shell *shell, t_job *job)
{
	if (read_heredocs(shell, job) < 0)
	{
		close_heredocs(job);
		return ;
	}
	shell->saved_in = dup(STDIN_FILENO);
	shell->saved_out = dup(STDOUT_FILENO);
	if (apply_redirections(shell, job->command->redirection) == 1)
		shell->status = 1;
	else
	{
		if (!ft_strcmp(job->command->pathname, "exit") && isatty(STDIN_FILENO))
			ft_putendl_fd("exit", 2);
		shell->status = run_builtin(shell, job->command);
	}
	dup2(shell->saved_in, STDIN_FILENO);
	dup2(shell->saved_out, STDOUT_FILENO);
	close(shell->saved_in);
	close(shell->saved_out);
	shell->saved_in = -1;
	shell->saved_out = -1;
	close_heredocs(job);
}
