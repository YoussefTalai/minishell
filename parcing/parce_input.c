/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:25:38 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/30 20:49:32 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token	*tokenazation(char *input, t_tok_info *info)
{
	info->s = 0;
	while (input[info->i])
	{
		if (input[info->i] == ' ' || input[info->i] == '\t'
			|| input[info->i] == '\n')
			info->i++;
		else if (input[info->i] == '>' || input[info->i] == '<'
			|| input[info->i] == '|' || input[info->i] == '&')
		{
			if (!handle_operator(info, &info->i, input))
				return (NULL);
		}
		else if (input[info->i] == '(' || input[info->i] == ')')
			handle_paren(info, info->input, &info->i);
		else if (input[info->i] == '$' && input[info->i + 1] == '(')
			return (error_s("$()", 1), update_status(258), NULL);
		else
		{
			if (!handle_string(info, info->input))
				return (NULL);
		}
	}
	return (info->tokens);
}

void	*syntax_error(t_token *tokens, t_tok_info *info, int *i)
{
	t_token	*tmp;

	tmp = tokens;
	while (tmp)
	{
		tmp->index = (*i)++;
		if (is_redir_operator(tmp->type, 1)
			&& !error_pipe_statement(tmp))
			return (NULL);
		else if ((tmp->type == RIGHT_PAREN || tmp->type == LEFT_PAREN)
			&& !error_paren(tmp, info))
			return (NULL);
		else if (is_redir_operator(tmp->type, 0)
			&& !error_redirection(tmp))
			return (NULL);
		tmp = tmp->next;
	}
	if (info->left_paren > 0)
		return (error_s("(", 1), update_status(258), NULL);
	info->last_index = --(*i);
	return (tokens);
}

t_tok_info	*parcing(t_tok_info *info)
{
	if (!info)
		return (NULL);
	info->tokens = tokenazation(info->input, info);
	if (!info->tokens)
		return (NULL);
	info->i = 0;
	if (!syntax_error(info->tokens, info, &info->i))
		return (NULL);
	info->tree = build_ast(info, 0, info->last_index + 1);
	if (!info->tree)
		return (NULL);
	return (info);
}
