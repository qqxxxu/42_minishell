/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 16:09:25 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 15:43:29 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_redirection	*new_redirection(void)
{
	t_redirection	*redirection;

	redirection = malloc(sizeof(t_redirection));
	if (!redirection)
		return (NULL);
	redirection->type = -1;
	redirection->heredoc_fd = -1;
	redirection->pathname = NULL;
	redirection->pathname_raw = NULL;
	redirection->next = NULL;
	return (redirection);
}

t_redirection	*last_redir(t_redirection *redirection)
{
	if (redirection == NULL)
		return (NULL);
	while (redirection->next)
		redirection = redirection->next;
	return (redirection);
}

void	free_redirection(t_redirection *redirection)
{
	t_redirection	*next;

	while (redirection)
	{
		free(redirection->pathname);
		free(redirection->pathname_raw);
		next = redirection->next;
		free(redirection);
		redirection = next;
	}
}
