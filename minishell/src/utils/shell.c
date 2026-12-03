/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 17:40:08 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:04:47 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

// perror with a "minishell: " prefix
void	minishell_perror(char *s)
{
	int	saved_errno;

	saved_errno = errno;
	ft_putstr_fd("minishell: ", 2);
	errno = saved_errno;
	perror(s);
}

void	free_shell(t_shell *shell)
{
	free_array(shell->envp);
	shell->envp = NULL;
	free(shell->history_entry);
	shell->history_entry = NULL;
	rl_clear_history();
}

void	init_shell(t_shell *shell, char **envp)
{
	shell->envp = copy_env(envp);
	if (!(shell->envp))
		return ;
	shell->status = 0;
	shell->saved_in = -1;
	shell->saved_out = -1;
	shell->history_entry = NULL;
	shell->job = NULL;
	shell->pids = NULL;
}
