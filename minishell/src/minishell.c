/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 16:25:02 by quewonchin        #+#    #+#             */
/*   Updated: 2026/10/06 10:19:35 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	clean_exit(t_shell *shell, int status)
{
	if (shell->saved_in != -1)
		close(shell->saved_in);
	if (shell->saved_out != -1)
		close(shell->saved_out);
	if (shell->pids)
		free(shell->pids);
	if (shell->job)
	{
		close_heredocs(shell->job);
		free_job(shell->job);
	}
	free_shell(shell);
	exit(status);
}

static void	main_loop(t_shell *shell)
{
	while (1)
	{
		if (shell->history_entry)
			free(shell->history_entry);
		shell->history_entry = NULL;
		shell->job = read_job(shell, "$ ");
		if (shell->job)
		{
			run_job(shell, shell->job);
			free_job(shell->job);
			shell->job = NULL;
		}
		if (shell->history_entry)
			add_history(shell->history_entry);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	init_shell(&shell, envp);
	if (!(shell.envp))
	{
		ft_putendl_fd("minishell: malloc failed", 2);
		return (1);
	}
	setup_prompt_signals();
	main_loop(&shell);
	return (0);
}
