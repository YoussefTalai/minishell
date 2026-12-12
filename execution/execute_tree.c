/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_tree.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 22:35:32 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 08:34:31 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handle_logical_ops(t_tok_info *info, t_tree *node)
{
	int	status;

	if (node->type == AND_IF)
	{
		status = execute_tree(info, node->left);
		if (status == 0)
			status = execute_tree(info, node->right);
	}
	else
	{
		status = execute_tree(info, node->left);
		if (status != 0)
			status = execute_tree(info, node->right);
	}
	return (status);
}

int	handle_block_and_redir(t_tok_info *info, t_tree *node, int out)
{
	int	status;

	if (node->type == BLOCK)
	{
		status = execute_tree(info, node->left);
		if (status == 0)
			status = execute_tree(info, node->right);
		dup2(out, STDOUT_FILENO);
	}
	else
		status = execute_redirection(info, node);
	return (status);
}

int	execute_tree(t_tok_info *info, t_tree *node)
{
	int	status;
	int	out;

	status = 0;
	if (!info || !node)
		return (1);
	out = dup(STDOUT_FILENO);
	if (node->type == CMD)
		status = execute_command(info, node);
	else if (node->type == PIPE)
		status = execute_pipe(info, node);
	else if (node->type == AND_IF || node->type == OR_IF)
		status = handle_logical_ops(info, node);
	else if (node->type == BLOCK || node->type == REDIR)
		status = handle_block_and_redir(info, node, out);
	close(out);
	return (status);
}

void	execute_and_restore(t_tok_info *info)
{
	int	stdinbuf;
	int	stdoutbuf;

	stdinbuf = dup(STDIN_FILENO);
	stdoutbuf = dup(STDOUT_FILENO);
	update_status(execute_tree(info, info->tree));
	dup2(stdinbuf, STDIN_FILENO);
	dup2(stdoutbuf, STDOUT_FILENO);
	close(stdinbuf);
	close(stdoutbuf);
}
