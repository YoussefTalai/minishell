/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_new_tool.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 09:35:03 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/21 23:10:28 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token	*new_token(char *value, t_type type, t_garbage **gc_garbage)
{
	t_token	*tok;

	tok = gc_malloc(sizeof(t_token), gc_garbage);
	if (!tok)
		return (NULL);
	tok->value = value;
	tok->type = type;
	tok->next = NULL;
	tok->prev = NULL;
	return (tok);
}

void	add_token(t_token **tokens, t_token *new)
{
	t_token	*tmp;

	if (!*tokens)
		*tokens = new;
	else
	{
		tmp = *tokens;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
		new->prev = tmp;
	}
}

t_redirect	*new_redire(char *value, t_type type,
				t_tok_info *info, char *ambig)
{
	t_redirect	*redire;

	redire = gc_malloc(sizeof(t_redirect), info->gc);
	if (!redire)
		return (NULL);
	redire->type = type;
	if (type != HEREDOC)
	{
		if (info->len_expand == 0)
			(1) && (redire->value = value, redire->ambig = NULL);
		else if (info->len_expand == 1)
			(1) && (redire->value = NULL, redire->ambig = ambig);
		redire->here_qpute = 0;
	}
	else
	{
		(1) && (redire->value = value, redire->ambig = NULL);
		redire->here_qpute = info->here_qpute;
	}
	redire->next = NULL;
	redire->prev = NULL;
	return (redire);
}

void	add_redire(t_redirect **files_redir, t_redirect *new)
{
	t_redirect	*tmp;
	int			i;

	i = 0;
	if (!*files_redir)
		*files_redir = new;
	else
	{
		tmp = *files_redir;
		while (tmp->next)
		{
			tmp->index = i++;
			tmp = tmp->next;
		}
		tmp->next = new;
		tmp->prev = NULL;
	}
}

void	add_block(t_tok_info *info, t_block **last, int start, int end)
{
	t_block	**head;
	t_block	*new_block;

	head = &info->blocks;
	new_block = gc_malloc(sizeof(t_block), info->gc);
	if (!new_block)
		return ;
	new_block->type = info->type_t;
	new_block->start = start;
	new_block->end = end;
	new_block->tokens_op = NULL;
	new_block->next = NULL;
	if (!*head)
	{
		*head = new_block;
		*last = new_block;
	}
	else
	{
		(*last)->next = new_block;
		*last = new_block;
	}
}
