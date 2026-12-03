/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 17:25:29 by qchin             #+#    #+#             */
/*   Updated: 2026/10/05 15:11:45 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	heredoc_child(t_shell *shell, int fd, char *delim, int expand)
{
	char	*line;
	char	*expanded;

	signal(SIGINT, SIG_DFL);
	close_heredocs(shell->job);
	while (1)
	{
		line = readline("> ");
		if (!line || ft_strcmp(line, delim) == 0)
			break ;
		if (expand)
		{
			expanded = expand_str(shell, line, 0, 1);
			ft_putendl_fd(expanded, fd);
			free(expanded);
		}
		else
			ft_putendl_fd(line, fd);
		free(line);
	}
	free(line);
	close(fd);
	clean_exit(shell, 0);
}

static int	open_heredoc(t_shell *shell, char *delim, int expand)
{
	int		pipefd[2];
	pid_t	pid;
	int		status;

	if (pipe(pipefd) < 0)
		return (-1);
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == 0)
	{
		close(pipefd[0]);
		heredoc_child(shell, pipefd[1], delim, expand);
	}
	close(pipefd[1]);
	waitpid(pid, &status, 0);
	setup_prompt_signals();
	if (WIFSIGNALED(status))
	{
		ft_putstr_fd("\n", 1);
		close(pipefd[0]);
		shell->status = 130;
		return (-2);
	}
	return (pipefd[0]);
}

int	read_heredocs(t_shell *shell, t_job *job)
{
	t_redirection	*redir;

	while (job)
	{
		redir = job->command->redirection;
		while (redir)
		{
			if (redir->type == T_HEREDOC)
			{
				redir->heredoc_fd = open_heredoc(shell, redir->pathname,
						!has_quotes(redir->pathname_raw));
				if (redir->heredoc_fd < 0)
				{
					redir->heredoc_fd = -1;
					return (-1);
				}
			}
			redir = redir->next;
		}
		job = job->job;
	}
	return (0);
}

void	close_heredocs(t_job *job)
{
	t_redirection	*redir;

	while (job)
	{
		redir = job->command->redirection;
		while (redir)
		{
			if (redir->type == T_HEREDOC && redir->heredoc_fd != -1)
			{
				close(redir->heredoc_fd);
				redir->heredoc_fd = -1;
			}
			redir = redir->next;
		}
		job = job->job;
	}
}
