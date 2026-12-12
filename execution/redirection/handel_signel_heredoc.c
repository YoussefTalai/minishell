/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handel_signel_heredoc.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:01:05 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 07:35:07 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	setup_heredoc_signals_in_parent(void)
{
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
}

static int	fork_and_run_heredoc_child(t_tok_info *info,
	t_redirect *files, int fd)
{
	int	pid;
	int	status;

	pid = fork();
	if (pid == -1)
		return (-1);
	if (pid == 0)
	{
		setup_heredoc_signals_in_child();
		close(files->fd);
		if (execute_redirection_heredoc(info, files, fd))
			exit(1);
		exit(0);
	}
	close(fd);
	waitpid(pid, &status, 0);
	setup_heredoc_signals_in_parent();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		return (1);
	}
	return (0);
}

int	handle_single_heredoc(t_tok_info *info, t_redirect *files)
{
	int	fd;

	fd = open_unique_heredoc(files, info);
	if (fd == -1)
		return (-1);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	return (fork_and_run_heredoc_child(info, files, fd));
}
