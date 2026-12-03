/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_print.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/06 21:07:29 by qixu              #+#    #+#             */
/*   Updated: 2026/10/04 18:06:23 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	compare_env(char *a, char *b)
{
	int	len_a;
	int	len_b;
	int	min_len;

	len_a = get_key_len(a);
	len_b = get_key_len(b);
	if (len_a < len_b)
		min_len = len_a;
	else
		min_len = len_b;
	if (ft_strncmp(a, b, min_len) != 0)
		return (ft_strncmp(a, b, min_len));
	else
		return (len_a - len_b);
}

static void	sort_env(char **copy, int len)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (i < len - 1)
	{
		j = 0;
		while (j < len - 1 - i)
		{
			if (compare_env(copy[j], copy[j + 1]) > 0)
			{
				tmp = copy[j];
				copy[j] = copy[j + 1];
				copy[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	free_envp_copy(char **copy)
{
	int	i;

	if (!copy)
		return ;
	i = 0;
	while (copy[i])
	{
		free(copy[i]);
		i++;
	}
	free(copy);
}

static void	print_declare_lines(char **copy)
{
	char	*equal_sign;
	int		i;

	i = 0;
	while (copy[i])
	{
		equal_sign = ft_strchr(copy[i], '=');
		if (equal_sign)
		{
			ft_putstr_fd("declare -x ", 1);
			write(1, copy[i], equal_sign - copy[i] + 1);
			ft_putchar_fd('"', 1);
			ft_putstr_fd(equal_sign + 1, 1);
			ft_putendl_fd("\"", 1);
		}
		else
		{
			ft_putstr_fd("declare -x ", 1);
			ft_putendl_fd(copy[i], 1);
		}
		i++;
	}
}

int	print_export(char **envp)
{
	int		len;
	char	**env_dup;

	env_dup = copy_env(envp);
	if (!env_dup)
		return (1);
	len = env_len(env_dup);
	sort_env(env_dup, len);
	print_declare_lines(env_dup);
	free_envp_copy(env_dup);
	return (0);
}
