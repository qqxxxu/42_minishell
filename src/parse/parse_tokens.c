/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_tokens.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 12:16:36 by qixu              #+#    #+#             */
/*   Updated: 2026/10/06 10:56:47 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*expand_word(t_shell *shell, char *s, int no_vars)
{
	char	*expanded;

	expanded = expand_str(shell, s, no_vars, 0);
	if (!expanded)
		return (NULL);
	if (!has_quotes(s) && ft_strlen(expanded) == 0)
	{
		free(expanded);
		return (NULL);
	}
	return (expanded);
}

static int	t_word(t_shell *shell, t_token *token, t_job *c_job)
{
	t_token	*new;

	if (c_job->command == NULL || c_job->command->pathname == NULL)
	{
		if (c_job->command == NULL)
			c_job->command = new_command();
		if (c_job->command == NULL)
			return (0);
		c_job->command->pathname = expand_word(shell, token->data, 0);
	}
	else
	{
		new = copy_token(token);
		if (!new)
			return (0);
		if (c_job->command->tokenlist == NULL)
			c_job->command->tokenlist = new;
		else
			last_token(c_job->command->tokenlist)->next = new;
	}
	return (1);
}

static int	t_redir(t_shell *shell, t_token **token, t_job *c_job)
{
	t_redirection	*r;

	if (c_job->command == NULL)
	{
		c_job->command = new_command();
		if (!(c_job->command))
			return (0);
	}
	r = new_redirection();
	if (!r)
		return (0);
	if (c_job->command->redirection == NULL)
		c_job->command->redirection = r;
	else
		last_redir(c_job->command->redirection)->next = r;
	r->type = (*token)->type;
	if ((*token)->next->type != T_WORD || ft_strlen((*token)->next->data) == 0)
		return (syntax_error_near_token(shell, (*token)->next));
	r->pathname_raw = ft_strdup((*token)->next->data);
	if (!(r->pathname_raw))
		return (0);
	r->pathname = expand_word(shell, (*token)->next->data,
			(*token)->type == T_HEREDOC);
	*token = (*token)->next;
	return (1);
}

static int	t_pipe(t_shell *shell, t_token *token, t_job **c_job)
{
	if ((*c_job)->command == NULL)
		return (syntax_error_near_token(shell, token));
	if (token->next->type == T_PIPE || (token->next->type == T_WORD
			&& ft_strlen(token->next->data) == 0))
		return (syntax_error_near_token(shell, token->next));
	(*c_job)->job = new_job();
	if (!((*c_job)->job))
		return (0);
	*c_job = (*c_job)->job;
	return (1);
}

t_job	*parse_tokens(t_shell *shell, t_token *token)
{
	t_job	*job;
	t_job	*current_job;
	int		ret;

	job = new_job();
	if (!job)
		return (NULL);
	current_job = job;
	while (token)
	{
		if (token->type == T_WORD)
			ret = t_word(shell, token, current_job);
		else if (token->type == T_OUT || token->type == T_IN
			|| token->type == T_APPEND || token->type == T_HEREDOC)
			ret = t_redir(shell, &token, current_job);
		else if (token->type == T_PIPE)
			ret = t_pipe(shell, token, &current_job);
		if (!ret)
		{
			free_job(job);
			return (NULL);
		}
		token = token->next;
	}
	return (job);
}
