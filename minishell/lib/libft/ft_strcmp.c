/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 00:29:59 by qchin             #+#    #+#             */
/*   Updated: 2026/10/04 16:49:08 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	if (ft_strlen(s1) > ft_strlen(s2))
		return (s1[ft_strlen(s2)] - s2[ft_strlen(s2)]);
	if (ft_strlen(s2) > ft_strlen(s1))
		return (s1[ft_strlen(s1)] - s2[ft_strlen(s1)]);
	return (ft_strncmp(s1, s2, ft_strlen(s1)));
}
