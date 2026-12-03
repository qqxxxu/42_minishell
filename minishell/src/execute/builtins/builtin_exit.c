/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 20:22:29 by qixu              #+#    #+#             */
/*   Updated: 2026/10/04 21:39:20 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// check limit
static int	add_digit(long *sum, int digit, int sign)
{
	if (sign == 1)
	{
		if (*sum > (LONG_MAX - digit) / 10)
			return (0);
		*sum = *sum * 10 + digit;
	}
	else
	{
		if (*sum < (LONG_MIN + digit) / 10)
			return (0);
		*sum = *sum * 10 - digit;
	}
	return (1);
}

static int	is_valid_long(const char *str, long *result)
{
	int		i;
	int		sign;
	long	sum;

	i = 0;
	sign = 1;
	sum = 0;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]) || !add_digit(&sum, str[i] - '0', sign))
			return (0);
		i++;
	}
	*result = sum;
	return (1);
}

int	builtin_exit(t_shell *shell, char **argv)
{
	long	result;

	if (!argv[1])
	{
		free_argv(argv);
		clean_exit(shell, shell->status);
	}
	if (!is_valid_long(argv[1], &result))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(argv[1], 2);
		ft_putendl_fd(": numeric argument required", 2);
		free_argv(argv);
		clean_exit(shell, 2);
	}
	if (argv[2])
	{
		ft_putendl_fd("minishell: exit: too many arguments", 2);
		return (2);
	}
	free_argv(argv);
	clean_exit(shell, result);
	return (0);
}
