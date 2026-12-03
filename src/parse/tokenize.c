/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 16:41:51 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:49:57 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	step_token(char *buffer, t_token **token, int *t)
{
	t_token	*new;

	new = new_token(ft_strlen(buffer));
	if (!new)
		return (0);
	(*token)->next = new;
	*token = (*token)->next;
	*t = 0;
	return (1);
}

static void	handle_operators(char **buffer, t_token **token)
{
	if (**buffer == '>' && *(*buffer + 1) == '>')
	{
		(*token)->type = T_APPEND;
		(*buffer)++;
	}
	else if (**buffer == '<' && *(*buffer + 1) == '<')
	{
		(*token)->type = T_HEREDOC;
		(*buffer)++;
	}
	else if (**buffer == '>')
		(*token)->type = T_OUT;
	else if (**buffer == '<')
		(*token)->type = T_IN;
	else
		(*token)->type = T_PIPE;
}

static int	handle_unquoted(char **buffer, int *t, t_token **token, int *state)
{
	if (is_space(**buffer) || is_operator(**buffer))
	{
		if (*t > 0 && !step_token(*buffer, token, t))
			return (0);
		if (is_operator(**buffer))
		{
			handle_operators(buffer, token);
			return (step_token(*buffer, token, t));
		}
	}
	else
	{
		if (is_quote(**buffer))
			*state = 1 + (**buffer == '\"');
		(*token)->data[(*t)++] = **buffer;
	}
	return (1);
}

static t_token	*tokenize_error(t_shell *shell, t_token *list, int unclosed)
{
	if (unclosed)
	{
		shell->status = 2;
		ft_putendl_fd("minishell: syntax error: unclosed quote", 2);
	}
	free_token(list);
	return (NULL);
}

t_token	*tokenize(t_shell *shell, char *buffer)
{
	t_token		*token;
	t_token		*list;
	int			s;
	int			t;

	token = new_token(ft_strlen(buffer));
	if (!token)
		return (NULL);
	list = token;
	s = 0;
	t = 0;
	while (*buffer)
	{
		if (s != 0)
			token->data[t++] = *buffer;
		if ((s == 1 && *buffer == '\'') || (s == 2 && *buffer == '\"'))
			s = 0;
		else if (s == 0 && !handle_unquoted(&buffer, &t, &token, &s))
			break ;
		buffer++;
	}
	if (s != 0 || *buffer)
		return (tokenize_error(shell, list, s != 0));
	return (list);
}
