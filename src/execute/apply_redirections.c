/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 17:25:56 by qchin             #+#    #+#             */
/*   Updated: 2026/10/04 17:29:31 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ambiguous_redirect_error(t_shell *shell, t_redirection *redir)
{
	shell->status = 1;
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(redir->pathname_raw, 2);
	ft_putendl_fd(": ambiguous redirect", 2);
	return (1);
}

static int	redir_fd(t_redirection *redir)
{
	int	fd;

	fd = -1;
	if (redir->type == T_OUT)
		fd = open(redir->pathname, O_WRONLY | O_CREAT | O_TRUNC,
				REDIR_FLAGS);
	else if (redir->type == T_APPEND)
		fd = open(redir->pathname, O_WRONLY | O_CREAT | O_APPEND,
				REDIR_FLAGS);
	else if (redir->type == T_IN)
		fd = open(redir->pathname, O_RDONLY);
	else if (redir->type == T_HEREDOC)
		fd = redir->heredoc_fd;
	return (fd);
}

int	apply_redirections(t_shell *shell, t_redirection *redir)
{
	int	fd;

	while (redir)
	{
		if (redir->pathname == NULL)
			return (ambiguous_redirect_error(shell, redir));
		fd = redir_fd(redir);
		if (fd < 0)
		{
			minishell_perror(redir->pathname);
			return (1);
		}
		if (redir->type == T_IN || redir->type == T_HEREDOC)
			dup2(fd, STDIN_FILENO);
		else
			dup2(fd, STDOUT_FILENO);
		close(fd);
		if (redir->type == T_HEREDOC)
			redir->heredoc_fd = -1;
		redir = redir->next;
	}
	return (0);
}
