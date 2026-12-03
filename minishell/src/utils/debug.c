/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 22:39:05 by quewonchin        #+#    #+#             */
/*   Updated: 2026/10/04 19:22:46 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_tokens(t_token *token)
{
	while (token)
	{
		if (token->type == T_WORD)
			printf("[%s]", token->data);
		else if (token->type == T_PIPE)
			printf("[|]");
		else if (token->type == T_OUT)
			printf("[>]");
		else if (token->type == T_APPEND)
			printf("[>>]");
		else if (token->type == T_IN)
			printf("[<]");
		else if (token->type == T_HEREDOC)
			printf("[<<]");
		token = token->next;
	}
}

static void	print_redirections(t_redirection *redir, int indent)
{
	while (redir)
	{
		printf("[");
		if (redir->type == T_OUT)
			printf("> ");
		else if (redir->type == T_APPEND)
			printf(">> ");
		else if (redir->type == T_IN)
			printf("< ");
		else if (redir->type == T_HEREDOC)
			printf("<< ");
		else
			printf("%*stype: -1, ", indent, "");
		printf("[%s]", redir->pathname);
		printf("] ");
		redir = redir->next;
	}
}

static void	print_command(int indent, t_command *command)
{
	if (command == NULL)
	{
		printf("%*scommand: NULL\n", indent, "");
		return ;
	}
	printf("%*scommand:\n", indent, "");
	indent += 2;
	printf("%*spathname: [%s]\n", indent, "", command->pathname);
	printf("%*stokens: ", indent, "");
	print_tokens(command->tokenlist);
	printf("\n");
	if (command->redirection)
	{
		printf("%*sredirections: ", indent, "");
		indent += 2;
		print_redirections(command->redirection, indent);
		printf("\n");
	}
	else
	{
		printf("%*sredirections: NULL\n", indent, "");
	}
}

void	print_job(int indent, t_job *job)
{
	if (job == NULL)
	{
		printf("%*sjob: NULL\n", indent, "");
		return ;
	}
	printf("%*sjob:\n", indent, "");
	indent += 2;
	print_command(indent, job->command);
	print_job(indent, job->job);
}
