/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 13:04:06 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 19:03:57 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_sigint(int sig)
{
	(void)sig;
	if (waitpid(-1, NULL, WNOHANG) == 0)
		return ;
	rl_replace_line("", 0);
	write(STDOUT_FILENO, "\n", 1);
	rl_on_new_line();
	rl_redisplay();
	update_status(1);
}

void	close_redirect_fds(t_redirect *redir)
{
	while (redir)
	{
		if (redir->fd >= 0)
		{
			close(redir->fd);
			redir->fd = -1;
		}
		redir = redir->next;
	}
}

void	close_all_redirect_fds(t_tree *node)
{
	if (!node)
		return ;
	if (node->type == REDIR)
		close_redirect_fds(node->files);
	close_all_redirect_fds(node->left);
	close_all_redirect_fds(node->right);
}

void	close_all(void)
{
	int	i;

	i = 3;
	while (i <= OPEN_MAX)
	{
		close(i);
		i++;
	}
}

int	handle_null_input(char *input, char **envp)
{
	(void)envp;
	if (!input && !*envp)
	{
		write(1, "exit\n", 5);
		return (1);
	}
	else if (!input)
	{
		write(1, "\033[1A\033[2KMiniShell-$ exit\n", 25);
		return (1);
	}
	return (0);
}
