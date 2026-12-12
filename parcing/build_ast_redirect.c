/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_ast_redirect.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 13:05:23 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 10:59:29 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_ast_redirect_vars(t_token **tmp, t_tree **tree,
		t_redirect **files, t_tok_info *info)
{
	*tmp = info->tokens;
	*tree = NULL;
	*files = NULL;
	*tree = gc_malloc(sizeof(t_tree), info->gc);
	if (*tree)
		(*tree)->type = REDIR;
}

void	count_redir_tokens(t_token *tmp_red, t_block *block,
		t_tok_info *info, int *j)
{
	info->i = 0;
	*j = 0;
	while (tmp_red && tmp_red->index < block->end)
	{
		if (is_redir_operator(tmp_red->type, 0))
			info->i++;
		else if (tmp_red->type == STRING)
			(*j)++;
		tmp_red = tmp_red->next;
	}
}

void	handle_heredoc_case(t_token *tmp, t_redirect **files_redire,
		t_tok_info *info)
{
	info->here_qpute = is_qoute(tmp->next->value);
	tmp->next->value = remove_qoute(info, tmp->next->value);
	add_redire(files_redire, new_redire(
			gc_strdup(tmp->next->value, info->gc),
			tmp->type, info, NULL));
}

void	handle_redirection_case(t_token *tmp, t_redirect **files_redire,
		t_tok_info *info)
{
	char	*tmp_val;

	tmp_val = tmp->next->value;
	info->len_expand = 0;
	tmp->next->value = expand_str_part(info, tmp->next->value);
	if (tmp->next->value[0] == '\0' || info->len_expand > 1)
		info->len_expand = 1;
	else
		info->len_expand = 0;
	tmp->next->value = remove_qoute(info, tmp->next->value);
	tmp->next->value = replace_quote_expand(tmp->next->value, 0);
	add_redire(files_redire, new_redire(
			gc_strdup(tmp->next->value, info->gc),
			tmp->type, info, tmp_val));
}

char	**fill_command_and_files(t_token *tmp, int end,
		t_tok_info *info, t_redirect **files)
{
	int	j;

	j = 0;
	while (tmp && tmp->index < end)
	{
		info->here_qpute = 0;
		if (is_redir_operator(tmp->type, 0))
		{
			if (tmp->type != HEREDOC)
				handle_redirection_case(tmp, files, info);
			else
				handle_heredoc_case(tmp, files, info);
			tmp = tmp->next->next;
		}
		if (tmp && tmp->type == STRING)
		{
			info->cmd[j++] = gc_strdup(tmp->value, info->gc);
			tmp = tmp->next;
		}
	}
	info->cmd[j] = 0;
	return (info->cmd);
}
