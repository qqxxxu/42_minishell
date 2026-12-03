/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 16:09:39 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:32:21 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*new_token(int size)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->data = ft_calloc(size + 1, 1);
	if (!(token->data))
	{
		free(token);
		return (NULL);
	}
	token->type = T_WORD;
	token->next = NULL;
	return (token);
}

t_token	*copy_token(t_token *token)
{
	t_token	*copy;

	copy = malloc(sizeof(t_token));
	if (!copy)
		return (NULL);
	copy->data = ft_strdup(token->data);
	if (!(copy->data))
	{
		free(copy);
		return (NULL);
	}
	copy->type = token->type;
	copy->next = NULL;
	return (copy);
}

t_token	*last_token(t_token *token)
{
	if (token == NULL)
		return (NULL);
	while (token->next)
		token = token->next;
	return (token);
}

void	free_token(t_token *token)
{
	t_token	*next;

	while (token)
	{
		free(token->data);
		next = token->next;
		free(token);
		token = next;
	}
}

int	syntax_error_near_token(t_shell *shell, t_token *token)
{
	shell->status = 2;
	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
	if (token->type == T_WORD && ft_strlen(token->data) == 0)
		ft_putstr_fd("newline", 2);
	else if (token->type == T_WORD)
		ft_putchar_fd(token->data[0], 2);
	else if (token->type == T_PIPE)
		ft_putchar_fd('|', 2);
	else if (token->type == T_IN || token->type == T_HEREDOC)
		ft_putchar_fd('<', 2);
	else if (token->type == T_OUT || token->type == T_APPEND)
		ft_putchar_fd('>', 2);
	ft_putstr_fd("'\n", 2);
	return (0);
}
