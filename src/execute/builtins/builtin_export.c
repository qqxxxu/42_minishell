/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/06 17:58:41 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:15:33 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*consider:
1)export VAR(don't change original env value)
2)export VAR=123
*/
static void	print_export_error(char *key)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd(key, 2);
	ft_putendl_fd("': not a valid identifier", 2);
}

static int	handle_export_key(t_shell *shell, char *arg)
{
	int		key_len;
	int		index;
	char	**new_env;
	char	*tmp;

	key_len = get_key_len(arg);
	index = find_key_index(shell->envp, arg, key_len);
	if (index == -1)
	{
		new_env = append_env(shell->envp, arg);
		if (!new_env)
			return (-1);
		shell->envp = new_env;
	}
	else if (ft_strchr(arg, '='))
	{
		tmp = ft_strdup(arg);
		if (!tmp)
			return (-1);
		free(shell->envp[index]);
		shell->envp[index] = tmp;
	}
	return (0);
}

static int	export_loop(t_shell *shell, char **argv)
{
	int	i;
	int	status;
	int	ret;

	status = 0;
	i = 1;
	while (argv[i])
	{
		if (!is_valid_export_key(argv[i]))
		{
			print_export_error(argv[i]);
			status = 1;
		}
		else
		{
			ret = handle_export_key(shell, argv[i]);
			if (ret == -1)
				return (status);
		}
		i++;
	}
	return (status);
}

int	builtin_export(t_shell *shell, char **argv)
{
	if (argv[1] == NULL)
	{
		print_export(shell->envp);
		return (0);
	}
	return (export_loop(shell, argv));
}
