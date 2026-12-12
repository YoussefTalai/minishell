/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipe.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 22:25:13 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 06:56:27 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	fork_left_process(t_tok_info *info, t_tree *node, int *fd, pid_t *pid1)
{
	*pid1 = fork();
	if (*pid1 == 0)
	{
		dup2(fd[1], STDOUT_FILENO);
		close(fd[0]);
		close(fd[1]);
		exit(execute_tree(info, node->left));
	}
	return (0);
}

int	fork_right_process(t_tok_info *info, t_tree *node, int *fd, pid_t *pid2)
{
	*pid2 = fork();
	if (*pid2 == 0)
	{
		dup2(fd[0], STDIN_FILENO);
		close(fd[0]);
		close(fd[1]);
		exit(execute_tree(info, node->right));
	}
	return (0);
}

int	execute_pipe(t_tok_info *info, t_tree *node)
{
	int		fd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status;

	if (pipe(fd) == -1)
	{
		ft_perror("pipe");
		return (1);
	}
	if (fork_left_process(info, node, fd, &pid1))
		return (1);
	if (fork_right_process(info, node, fd, &pid2))
		return (1);
	close(fd[0]);
	close(fd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (status);
}

void	ft_perror(char *msg)
{
	write(STDERR_FILENO, "minishell: ", 11);
	perror(msg);
}
