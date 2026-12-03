/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   job.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 16:09:15 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 15:43:18 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_job	*new_job(void)
{
	t_job	*job;

	job = malloc(sizeof(t_job));
	if (!job)
		return (NULL);
	job->command = NULL;
	job->job = NULL;
	return (job);
}

void	free_job(t_job *job)
{
	t_job	*next;

	while (job)
	{
		free_command(job->command);
		next = job->job;
		free(job);
		job = next;
	}
}

int	count_stages(t_job *job)
{
	int	n;

	n = 0;
	while (job)
	{
		n++;
		job = job->job;
	}
	return (n);
}
