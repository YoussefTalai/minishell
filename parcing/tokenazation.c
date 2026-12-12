/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenazation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 23:09:54 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 22:48:31 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check(char *input, int i)
{
	return (input[i] && input[i] != ' ' && input[i] != '\n' && input[i] != '>'
		&& input[i] != '<' && input[i] != '|' && input[i] != '&'
		&& input[i] != '\t' && input[i] != '(' && input[i] != ')');
}

int	check_is_same(char *input, t_tok_info *info, int *i)
{
	char	*value;

	if (!input[*i + 1] || !input[*i])
		return (0);
	else if (input[*i] == input[*i + 1])
	{
		value = gc_strndup(&input[*i], 2, info->gc);
		if (ft_strcmp(value, ">>") == 0)
			add_token(&info->tokens, new_token(value, APPEND, info->gc));
		else if (ft_strcmp(value, "<<") == 0)
		{
			info->len_herdoc++;
			add_token(&info->tokens, new_token(value, HEREDOC, info->gc));
		}
		else if (ft_strcmp(value, "||") == 0)
			add_token(&info->tokens, new_token(value, OR_IF, info->gc));
		else if (ft_strcmp(value, "&&") == 0)
			add_token(&info->tokens, new_token(value, AND_IF, info->gc));
		*i += 2;
		return (1);
	}
	return (0);
}

void	*handle_operator(t_tok_info *info, int *i, char *input)
{
	if (check_is_same(input, info, i))
		return (info);
	else if (input[*i] == '&')
		return (error_s("&", 1), update_status(258), NULL);
	else if (input[*i] == '|')
		add_token(&info->tokens, new_token(gc_strdup("|",
					info->gc), PIPE, info->gc));
	else if (input[*i] == '<')
		add_token(&info->tokens,
			new_token(gc_strdup("<", info->gc), REDIRECT_IN, info->gc));
	else if (input[*i] == '>')
	{
		if (input[*i + 1] && input[*i + 1] == '|')
			return (error_s("new_line", 1), update_status(258), NULL);
		if (input[*i + 1] && input[*i + 1] == '&')
			return (error_s("&", 1), update_status(258), NULL);
		add_token(&info->tokens, new_token(gc_strdup(">",
					info->gc), REDIRECT_OUT, info->gc));
	}
	(*i)++;
	return (info);
}

void	handle_paren(t_tok_info *info, char *input, int *i)
{
	if (input[*i] == '(')
	{
		add_token(&info->tokens, new_token(gc_strdup("(",
					info->gc), LEFT_PAREN, info->gc));
		(*i)++;
	}
	else if (input[*i] == ')')
	{
		add_token(&info->tokens, new_token(gc_strdup(")",
					info->gc), RIGHT_PAREN, info->gc));
		(*i)++;
	}
}

int	handle_string(t_tok_info *info, char *input)
{
	info->s = info->i;
	while (check(input, info->i))
	{
		if (input[info->i] == '\"')
		{
			info->i++;
			while (input[info->i] && input[info->i] != '\"')
				info->i++;
			if (input[info->i] != '\"')
				return (error_s("\"", 0), update_status(258), 0);
		}
		else if (input[info->i] == '\'')
		{
			info->i++;
			while (input[info->i] && input[info->i] != '\'')
				info->i++;
			if (input[info->i] != '\'')
				return (error_s("\'", 0), update_status(258), 0);
		}
		info->i++;
	}
	if (info->s != info->i)
		add_token(&info->tokens, new_token(gc_strndup(&input[info->s],
					info->i - info->s, info->gc), STRING, info->gc));
	return (1);
}
