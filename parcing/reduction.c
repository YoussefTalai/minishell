/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reduction.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 23:10:03 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 22:48:31 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handle_group_redir(t_tok_info *info, t_token **end, int last_i)
{
	while (*end && !is_redir_operator((*end)->type, 1)
		&& (*end)->index < last_i)
	{
		if (is_redir_operator((*end)->type, 0) && info->i == 0)
		{
			info->i++;
			info->s = (*end)->index;
			info->token_redirect = gc_malloc(sizeof(t_redirect), info->gc);
			if (!info->token_redirect)
				return (-1);
			info->token_redirect->value = gc_strdup((*end)->value, info->gc);
			info->token_redirect->index = (*end)->index;
			info->token_redirect->type = (*end)->type;
			info->token_redirect->prev = (*end)->prev;
			info->token_redirect->next = NULL;
			info->type_t = BLOCK;
		}
		*end = (*end)->next;
	}
	return (0);
}

int	reduction_group(t_token *end, int *depth)
{
	t_token	*next;

	if (end->type == LEFT_PAREN)
		(*depth)++;
	else if (end->type == RIGHT_PAREN)
	{
		next = end->next;
		while (next && is_redir_operator(next->type, 0))
		{
			if (next->next && next->next->type == STRING)
				next = next->next->next;
			else
				break ;
		}
		if (next && (next->type == STRING || next->type == LEFT_PAREN))
		{
			error_s(next->value, 1);
			return (update_status(258), -1);
		}
		(*depth)--;
	}
	end = end->next;
	return (1);
}

int	handle_group(t_tok_info *info, t_block **last,
		t_token **curr, int last_i)
{
	t_token	*start;
	t_token	*end;
	int		depth;

	(1) && (depth = 1, info->type_t = GROUP, start = (*curr)->next);
	end = (*curr)->next;
	while (end && depth > 0 && end->index < last_i)
	{
		if (reduction_group(end, &depth) == -1)
			return (-1);
		end = end->next;
	}
	if (handle_group_redir(info, &end, last_i) < 0)
		return (-1);
	if (end)
	{
		add_block(info, last, start->index - 1, end->index);
		*curr = end;
	}
	else
	{
		add_block(info, last, start->index - 1, info->last_index + 1);
		*curr = NULL;
	}
	return ((*last)->token_red = info->token_redirect, 0);
}

int	handle_command(t_tok_info *info, t_block **last,
		t_token **curr, int last_i)
{
	t_token	*start;

	start = *curr;
	while (*curr && (*curr)->type != LEFT_PAREN && (*curr)->type != RIGHT_PAREN
		&& !is_redir_operator((*curr)->type, 1) && (*curr)->index < last_i)
	{
		if (is_redir_operator((*curr)->type, 0) && info->i == 0)
		{
			if (init_redirect_info(info, *curr) == -1)
				return (-1);
		}
		*curr = (*curr)->next;
	}
	if (info->type_t != BLOCK)
		info->type_t = CMD;
	if (*curr)
		add_block(info, last, start->index, (*curr)->index);
	else
		add_block(info, last, start->index, info->last_index + 1);
	(*last)->token_red = info->token_redirect;
	return (0);
}

t_block	*reduction_tokens(t_tok_info *info, int start, int last_i)
{
	t_block	*last;
	t_token	*curr;

	(1) && (last = NULL, curr = info->tokens, info->blocks = NULL);
	while (curr->index != start)
		curr = curr->next;
	while (curr && curr->index >= start && curr->index < last_i)
	{
		(1) && (info->type_t = -1, info->s = -1, info->i = 0);
		info->token_redirect = NULL;
		if (curr->type == LEFT_PAREN)
		{
			if (handle_group(info, &last, &curr, last_i) < 0)
				return (NULL);
		}
		else if (curr->type == AND_IF || curr->type == OR_IF
			|| curr->type == PIPE)
			handle_operator_red(info, &last, &curr);
		else
		{
			if (handle_command(info, &last, &curr, last_i) < 0)
				return (NULL);
		}
	}
	return (info->blocks);
}
