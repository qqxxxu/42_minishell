/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quewonchin <quewonchin@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 17:15:07 by qixu              #+#    #+#             */
/*   Updated: 2026/10/01 15:01:42 by quewonchin       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*edge case: -n; -nnnnnn*/
static int	is_n_option(char *str)
{
	int	i;

	i = 2;
	if (str == NULL || str[0] != '-' || str[1] != 'n')
		return (0);
	while (str[i])
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	builtin_echo(t_shell *shell, char **argv)
{
	int	i;
	int	new_line;

	new_line = 0;
	i = 1;
	(void)shell;
	while (is_n_option(argv[i]))
	{
		i++;
		new_line = 1;
	}
	while (argv[i])
	{
		ft_putstr_fd(argv[i], 1);
		if (argv[i + 1] != NULL)
			ft_putchar_fd(' ', 1);
		i++;
	}
	if (new_line == 0)
		ft_putchar_fd('\n', 1);
	return (0);
}
