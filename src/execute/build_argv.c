/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_argv.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 18:15:55 by qixu              #+#    #+#             */
/*   Updated: 2026/10/04 19:44:07 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_tokens(t_token *token)
{
	int	count;

	count = 0;
	while (token)
	{
		count++;
		token = token->next;
	}
	return (count);
}

void	free_argv(char **argv)
{
	int	i;

	if (!argv)
		return ;
	i = 1;
	while (argv[i])
	{
		free(argv[i]);
		i++;
	}
	free(argv);
}

static int	add_arg(t_shell *shell, char **argv, int *i, char *raw)
{
	argv[*i] = expand_str(shell, raw, 0, 0);
	if (!argv[*i])
		return (0);
	if (argv[*i][0] == '\0' && !has_quotes(raw))
		free(argv[*i]);
	else
		(*i)++;
	return (1);
}

char	**build_argv(t_shell *shell, t_command *command)
{
	t_token	*token;
	char	**argv;
	int		i;

	if (!command)
		return (NULL);
	argv = malloc(sizeof(char *) * (count_tokens(command->tokenlist) + 2));
	if (!argv)
		return (NULL);
	argv[0] = command->pathname;
	token = command->tokenlist;
	i = 1;
	while (token)
	{
		if (!add_arg(shell, argv, &i, token->data))
		{
			free_argv(argv);
			return (NULL);
		}
		token = token->next;
	}
	argv[i] = NULL;
	return (argv);
}
