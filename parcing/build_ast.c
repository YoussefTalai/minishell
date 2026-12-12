/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 14:07:02 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 22:48:31 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_tree	*handle_no_operator(t_tok_info *info, t_block *block)
{
	if (block->type == GROUP)
		return (handle_group_case(info, block));
	else if (block->type == BLOCK)
		return (command_is_block(info, block));
	else if ((block && block->type == CMD) || !block)
		return (handle_cmd_case(info, block));
	return (NULL);
}

int	get_index_of_operator(t_block *blocks)
{
	int		idx_and_or;
	int		idx_pipe;
	t_block	*tmp;

	idx_and_or = 0;
	idx_pipe = 0;
	tmp = blocks;
	while (tmp)
	{
		if (tmp->type == AND_IF || tmp->type == OR_IF)
			idx_and_or = tmp->tokens_op->index;
		if (tmp->type == PIPE)
			idx_pipe = tmp->tokens_op->index;
		tmp = tmp->next;
	}
	if (idx_and_or != 0)
		return (idx_and_or);
	else if (idx_pipe != 0)
		return (idx_pipe);
	return (-1);
}

int	get_last_block(t_block *block)
{
	while (block->next)
		block = block->next;
	return (block->end);
}

t_tree	*not_multiple_cmd(t_tok_info *info, t_block *block,
			t_tree *new_node, int b_start)
{
	t_token	*t_curr;
	int		end_b;

	t_curr = info->tokens;
	end_b = get_last_block(block);
	while (t_curr && t_curr->index != info->i)
		t_curr = t_curr->next;
	if (t_curr->type == AND_IF || t_curr->type == OR_IF
		|| t_curr->type == PIPE)
	{
		new_node = init_tree_node(info);
		if (!new_node)
			return (NULL);
		new_node->type = t_curr->type;
		new_node->left = build_ast(info, b_start, t_curr->index);
		new_node->right = build_ast(info,
				t_curr->next->index, end_b);
	}
	return (new_node);
}

t_tree	*build_ast(t_tok_info *info, int start_b, int end_b)
{
	t_tree	*new_tree;
	t_token	*curr;
	t_block	*block;
	int		b_start;

	new_tree = NULL;
	curr = info->tokens;
	block = reduction_tokens(info, start_b, end_b);
	b_start = info->s;
	if (block)
		b_start = block->start;
	info->i = get_index_of_operator(block);
	if (info->i != -1)
		new_tree = not_multiple_cmd(info, block, new_tree, b_start);
	else
		new_tree = handle_no_operator(info, block);
	return (new_tree);
}
