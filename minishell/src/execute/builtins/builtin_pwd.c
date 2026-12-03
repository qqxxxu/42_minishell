/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 16:11:48 by qixu              #+#    #+#             */
/*   Updated: 2026/08/29 18:44:41 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_pwd(t_shell *shell, char **argv)
{
	char	buffer[PATH_MAX];

	(void)shell;
	(void)argv;
	if (getcwd(buffer, sizeof(buffer)) != NULL)
	{
		ft_putstr_fd(buffer, 1);
		ft_putchar_fd('\n', 1);
		return (0);
	}
	minishell_perror("pwd");
	return (1);
}
