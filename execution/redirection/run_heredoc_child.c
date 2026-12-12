/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_heredoc_child.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:41:59 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 14:45:57 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	setup_heredoc_signals_in_child(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_IGN);
}

int	process_heredoc_files(t_tok_info *info, t_tree *node)
{
	t_redirect	*files;
	int			res;

	files = node->files;
	while (files)
	{
		if (files->type == HEREDOC)
		{
			res = handle_single_heredoc(info, files);
			if (res != 0)
				return (res);
		}
		files = files->next;
	}
	return (0);
}

int	run_heredoc_in_child(t_tok_info *info, t_tree *node)
{
	int	res_left;
	int	res_right;
	int	res;

	if (!node)
		return (0);
	if (node->type == REDIR)
	{
		res = process_heredoc_files(info, node);
		if (res != 0)
			return (5);
	}
	res_left = run_heredoc_in_child(info, node->left);
	if (res_left != 0)
		return (res_left);
	res_right = run_heredoc_in_child(info, node->right);
	if (res_right != 0)
		return (res_right);
	return (0);
}
