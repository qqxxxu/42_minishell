/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_job.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 16:45:09 by qchin             #+#    #+#             */
/*   Updated: 2026/10/05 15:44:37 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_gsignal(t_shell *shell)
{
	if (g_signal != 0)
	{
		shell->status = 128 + g_signal;
		g_signal = 0;
	}
}

static void	update_history(t_shell *shell, char *buffer)
{
	if (!shell->history_entry)
		shell->history_entry = ft_strdup(buffer);
	else
		ft_strcat(&(shell->history_entry), buffer);
}

static void	*free_and_return_null(void *ptr)
{
	free(ptr);
	return (NULL);
}

t_job	*read_job(t_shell *shell, char *prompt)
{
	t_job	*job;
	t_token	*tokens;
	char	*buffer;

	buffer = readline(prompt);
	if (buffer == NULL)
	{
		if (isatty(STDIN_FILENO))
			ft_putendl_fd("exit", 2);
		clean_exit(shell, shell->status);
	}
	if (is_blank(buffer))
		return (free_and_return_null(buffer));
	update_gsignal(shell);
	update_history(shell, buffer);
	tokens = tokenize(shell, buffer);
	if (!tokens)
		return (free_and_return_null(buffer));
	free(buffer);
	job = parse_tokens(shell, tokens);
	free_token(tokens);
	return (job);
}
