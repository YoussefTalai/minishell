/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node_command.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 13:25:39 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 22:48:31 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token	*set_curr_to_block_start(t_token *tokens, int block_start)
{
	while (tokens && tokens->index != block_start)
		tokens = tokens->next;
	return (tokens);
}

void	count_command_tokens(t_tok_info *info, t_token *tmp)
{
	while (tmp && tmp->type != RIGHT_PAREN && !is_redir_operator(tmp->type, 1))
	{
		if (is_redir_operator(tmp->type, 1))
			info->i++;
		if (tmp->type == STRING)
			info->s++;
		tmp = tmp->next;
	}
}

void	fill_command_args(t_tok_info *info, t_token *curr, char **cmd)
{
	info->i = 0;
	while (curr && curr->type == STRING)
	{
		cmd[info->i] = gc_strdup(curr->value, info->gc);
		(1) && (info->i++, curr = curr->next);
	}
	while (curr && curr->type != RIGHT_PAREN
		&& !is_redir_operator(curr->type, 1))
	{
		while (curr && is_redir_operator(curr->type, 0))
		{
			if (curr->next && curr->next->type == STRING)
				curr = curr->next->next;
			else
				break ;
		}
		if (curr && curr->type == STRING)
		{
			cmd[info->i] = gc_strdup(curr->value, info->gc);
			(1) && (info->i++, curr = curr->next);
		}
		else
			break ;
	}
	cmd[info->i] = 0;
}

char	**node_command(t_tok_info *info, t_block *block)
{
	char	**cmd;
	t_token	*curr;
	t_token	*tmp;
	size_t	size;

	cmd = NULL;
	curr = info->tokens;
	info->i = 0;
	info->s = 0;
	curr = set_curr_to_block_start(curr, block->start);
	tmp = curr;
	count_command_tokens(info, tmp);
	size = sizeof(char *) * (info->s - info->i + 1);
	cmd = gc_malloc(size, info->gc);
	if (!cmd)
		return (NULL);
	fill_command_args(info, curr, cmd);
	return (cmd);
}
