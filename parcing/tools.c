/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 23:38:13 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 22:48:31 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_tok_info	*init_tok_info(t_garbage **gc, char *input, t_env *my_env)
{
	t_tok_info	*tmp;

	tmp = gc_malloc(sizeof(t_tok_info), gc);
	if (!tmp)
		return (NULL);
	(1) && (tmp->i = 0, tmp->left_paren = 0, tmp->input = input);
	(1) && (tmp->tokens = NULL, tmp->gc = gc, tmp->env_l = my_env);
	tmp->env_s = NULL;
	tmp->cmd = NULL;
	tmp->tree = NULL;
	tmp->last_index = -1;
	tmp->token_redirect = NULL;
	tmp->lo_redir = 0;
	tmp->var_start = 0;
	tmp->v_ex_status = 0;
	tmp->ex_is_qoute = false;
	tmp->key = NULL;
	tmp->value = NULL;
	tmp->key_quote = 0;
	tmp->in_export_quote = 0;
	tmp->expand = NULL;
	tmp->here_qpute = 0;
	tmp->len_expand = 0;
	tmp->len_herdoc = 0;
	return (tmp);
}

t_tree	*init_tree_node(t_tok_info *info)
{
	t_tree	*new_node;

	new_node = gc_malloc(sizeof(t_tree), info->gc);
	if (!new_node)
		return (NULL);
	new_node->type = -1;
	new_node->argument = NULL;
	new_node->files = NULL;
	new_node->left = NULL;
	new_node->right = NULL;
	new_node->r_cmd = NULL;
	return (new_node);
}

int	init_redirect_info(t_tok_info *info, t_token *curr)
{
	info->i++;
	info->s = curr->index;
	info->token_redirect = gc_malloc(sizeof(t_redirect), info->gc);
	if (!info->token_redirect)
		return (-1);
	info->token_redirect->value = gc_strdup(curr->value, info->gc);
	info->token_redirect->index = curr->index;
	info->token_redirect->type = curr->type;
	info->token_redirect->prev = curr->prev;
	info->token_redirect->next = NULL;
	info->type_t = BLOCK;
	return (0);
}

char	**append_arg(char **args, int count, char *new_str, t_garbage **gc)
{
	char	**new_args;
	int		i;

	new_args = gc_malloc((count + 2) * sizeof(char *), gc);
	if (!new_args)
		return (NULL);
	i = 0;
	while (i < count)
	{
		new_args[i] = args[i];
		i++;
	}
	new_args[count] = gc_strdup(new_str, gc);
	new_args[count + 1] = NULL;
	return (new_args);
}

void	handle_operator_red(t_tok_info *info, t_block **last, t_token **curr)
{
	info->type_t = (*curr)->type;
	add_block(info, last, (*curr)->index, (*curr)->index + 1);
	(*last)->tokens_op = *curr;
	*curr = (*curr)->next;
}
