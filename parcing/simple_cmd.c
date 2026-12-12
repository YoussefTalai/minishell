/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 09:46:02 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 10:59:41 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_tree	*build_ast_redirect(t_block *block, t_tok_info *info)
{
	t_token		*tmp;
	t_token		*tmp_red;
	t_tree		*tree_redirect;
	t_redirect	*files_redire;
	int			j;

	init_ast_redirect_vars(&tmp, &tree_redirect, &files_redire, info);
	if (!tree_redirect)
		return (NULL);
	while (tmp && tmp->index != block->token_red->index)
		tmp = tmp->next;
	(1) && (tmp_red = tmp, info->cmd = NULL);
	count_redir_tokens(tmp_red, block, info, &j);
	info->cmd = gc_malloc(sizeof(char *) * (j - info->i + 1), info->gc);
	if (!info->cmd)
		return (NULL);
	fill_command_and_files(tmp, block->end, info, &files_redire);
	tree_redirect->files = files_redire;
	tree_redirect->argument = NULL;
	tree_redirect->left = NULL;
	tree_redirect->right = NULL;
	tree_redirect->r_cmd = info->cmd;
	return (tree_redirect);
}

t_tree	*command_is_block(t_tok_info *info, t_block *block)
{
	t_tree	*new_node;

	new_node = init_tree_node(info);
	new_node->type = BLOCK;
	new_node->left = build_ast_redirect(block, info);
	if (block->token_red && block->token_red->prev
		&& block->token_red->prev->type == RIGHT_PAREN)
		new_node->right = build_ast(info,
				block->start + 1, block->token_red->index - 1);
	else
	{
		if (block->start == block->token_red->index)
		{
			new_node->right = init_tree_node(info);
			if (!new_node->right)
				return (NULL);
			new_node->right->type = CMD;
			new_node->right->argument = new_node->left->r_cmd;
		}
		else
			new_node->right = build_ast(info,
					block->start, block->token_red->index);
	}
	return (new_node);
}

t_tree	*handle_group_case(t_tok_info *info, t_block *block)
{
	t_tree	*node;

	node = init_tree_node(info);
	if (!node)
		return (NULL);
	return (build_ast(info, block->start + 1, block->end - 1));
}

t_tree	*handle_cmd_case(t_tok_info *info, t_block *block)
{
	t_tree	*node;

	node = init_tree_node(info);
	if (!node)
		return (NULL);
	node->type = CMD;
	node->argument = node_command(info, block);
	return (node);
}
