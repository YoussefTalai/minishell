/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 12:20:55 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 12:00:30 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	error_s(char *str2, int flag)
{
	if (flag == 1)
	{
		ft_putstr_fd("Minishell: syntax error near unexpected token", 2);
		if (str2)
			ft_putstr_fd_value(str2, 2, 1);
		else
			write(2, "\n", 1);
	}
	else
	{
		ft_putstr_fd("Minishell: syntax error unexpected end of file", 2);
		if (str2)
			ft_putstr_fd_value(str2, 2, 1);
		else
			write(2, "\n", 1);
	}
}

int	is_redir_operator(t_type type, int flag)
{
	if (flag == 0)
		return (type == REDIRECT_IN || type == REDIRECT_OUT
			|| type == APPEND || type == HEREDOC);
	else
		return (type == PIPE || type == AND_IF || type == OR_IF);
	return (0);
}

void	*error_redirection(t_token *tmp)
{
	if (!tmp->next)
		return (error_s("newline", 1), update_status(258), NULL);
	if (tmp->next && (is_redir_operator(tmp->next->type, 1)
			|| is_redir_operator(tmp->next->type, 0)))
		return (error_s(tmp->next->value, 1), update_status(258), NULL);
	if (tmp->next && (tmp->next->type == LEFT_PAREN
			|| tmp->next->type == RIGHT_PAREN))
		return (error_s(tmp->next->value, 1), update_status(258), NULL);
	return (tmp);
}

void	*error_pipe_statement(t_token *tmp)
{
	if (tmp->type == PIPE)
	{
		if (tmp->prev == NULL || (tmp->next && tmp->next->type == PIPE))
			return (error_s("|", 1), update_status(258), NULL);
		if (!tmp->next)
			return (error_s("|", 0), update_status(258), NULL);
		if (tmp->next && (tmp->next->type == AND_IF
				|| tmp->next->type == OR_IF || tmp->next->type == RIGHT_PAREN))
			return (error_s(tmp->next->value, 1), update_status(258), NULL);
	}
	else
	{
		if (!tmp->next)
			return (error_s(NULL, 0), update_status(258), NULL);
		if ((!tmp->prev && tmp->type == AND_IF)
			|| (tmp->next && tmp->next->type == AND_IF))
			return (error_s("&&", 1), update_status(258), NULL);
		if ((!tmp->prev && tmp->type == OR_IF)
			|| (tmp->next && tmp->next->type == OR_IF))
			return (error_s("||", 1), update_status(258), NULL);
		if (tmp->next && (is_redir_operator(tmp->next->type, 1)
				|| tmp->next->type == RIGHT_PAREN))
			return (error_s(tmp->next->value, 1), update_status(258), NULL);
	}
	return (tmp);
}

void	*error_paren(t_token *tmp, t_tok_info *info)
{
	if (tmp->type == LEFT_PAREN)
	{
		info->left_paren++;
		if (tmp->next && (is_redir_operator(tmp->next->type, 1)
				|| tmp->next->type == RIGHT_PAREN))
			return (error_s(tmp->next->value, 1), update_status(258), NULL);
	}
	else
	{
		info->left_paren--;
		if (tmp->next && !is_redir_operator(tmp->next->type, 1)
			&& !is_redir_operator(tmp->next->type, 0)
			&& tmp->next->type != RIGHT_PAREN)
			return (error_s(tmp->next->value, 1), update_status(258), NULL);
		if (info->left_paren < 0)
			return (error_s(")", 1), update_status(258), NULL);
	}
	return (tmp);
}
