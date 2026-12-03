/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_job.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 12:47:10 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:57:29 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	child_process(t_shell *shell, t_job *job, int *pipefd, int in)
{
	restore_child_signals();
	if (in != STDIN_FILENO)
	{
		dup2(in, STDIN_FILENO);
		close(in);
	}
	if (job->job != NULL)
	{
		dup2(pipefd[1], STDOUT_FILENO);
		close(pipefd[1]);
		close(pipefd[0]);
	}
	clean_exit(shell, run_command(shell, job->command));
}

static int	fork_and_run_child(t_shell *shell, t_job *job, int *pipefd, int in)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		minishell_perror("fork");
		return (pid);
	}
	if (pid == 0)
		child_process(shell, job, pipefd, in);
	if (in != STDIN_FILENO)
		close(in);
	if (job->job)
		close(pipefd[1]);
	return (pid);
}

static int	job_loop(t_shell *shell, t_job **job)
{
	int	pipefd[2];
	int	in;
	int	i;

	i = 0;
	in = STDIN_FILENO;
	while (*job)
	{
		if ((*job)->job && pipe(pipefd) < 0)
			break ;
		shell->pids[i] = fork_and_run_child(shell, *job, pipefd, in);
		if (shell->pids[i] < 0)
			break ;
		if ((*job)->job)
			in = pipefd[0];
		else
			in = STDIN_FILENO;
		i++;
		*job = (*job)->job;
	}
	if (in != STDIN_FILENO)
		close(in);
	return (i);
}

static void	waitpid_loop(t_shell *shell, int n)
{
	int	i;
	int	status;
	int	sig;

	i = 0;
	sig = 0;
	while (i < n)
	{
		if (waitpid(shell->pids[i], &status, 0) < 0)
			shell->status = EXIT_FAILURE;
		else if (WIFSIGNALED(status))
		{
			if (WTERMSIG(status) == SIGINT || WTERMSIG(status) == SIGQUIT)
				sig = WTERMSIG(status);
			shell->status = 128 + WTERMSIG(status);
		}
		else
			shell->status = WEXITSTATUS(status);
		i++;
	}
	if (sig == SIGQUIT)
		ft_putendl_fd("Quit", 2);
	else if (sig == SIGINT)
		ft_putstr_fd("\n", 2);
}

void	run_job(t_shell *shell, t_job *job)
{
	int	n;

	if (count_stages(job) == 1 && is_builtin(job->command->pathname))
	{
		run_lone_builtin(shell, job);
		return ;
	}
	shell->pids = malloc(sizeof(pid_t) * count_stages(job));
	if (!(shell->pids) || read_heredocs(shell, job) < 0)
	{
		close_heredocs(job);
		free(shell->pids);
		shell->pids = NULL;
		return ;
	}
	setup_parent_signals();
	n = job_loop(shell, &job);
	waitpid_loop(shell, n);
	if (job)
		shell->status = 1;
	free(shell->pids);
	shell->pids = NULL;
	close_heredocs(shell->job);
	setup_prompt_signals();
}
