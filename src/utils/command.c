/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 16:09:04 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 15:43:07 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_command	*new_command(void)
{
	t_command	*command;

	command = malloc(sizeof(t_command));
	if (!command)
		return (NULL);
	command->pathname = NULL;
	command->tokenlist = NULL;
	command->redirection = NULL;
	return (command);
}

void	free_command(t_command *command)
{
	if (!command)
		return ;
	free(command->pathname);
	free_token(command->tokenlist);
	free_redirection(command->redirection);
	free(command);
}
