/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 07:47:57 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 10:14:29 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_strings(char **arr)
{
	int	count;

	count = 0;
	if (!arr)
		return (0);
	while (arr[count])
		count++;
	return (count);
}

int	has_wildcard_s(char *str)
{
	if (!str)
		return (0);
	if (ft_strchr(str, '*'))
		return (1);
	return (0);
}

int	has_wildcard(char **args)
{
	int	i;

	i = 0;
	while (args && args[i])
	{
		if (ft_strchr(args[i], '*'))
			return (1);
		i++;
	}
	return (0);
}

int	handle_wildcard(t_redirect *curr, t_tok_info *info)
{
	char	**matches;
	int		count;

	if (curr->type != HEREDOC)
	{
		if (!has_wildcard_s(curr->value))
			return (0);
		matches = expand_wildcards_s(curr->value, info);
		count = count_array(matches);
		if (count > 1)
		{
			write(2, "minishell: ambiguous redirect\n", 30);
			return (1);
		}
		else if (count == 1)
			curr->value = gc_strdup(matches[0], info->gc);
	}
	return (0);
}

int	handle_redirection_type(t_redirect *curr, t_tok_info *info)
{
	if (curr->type == REDIRECT_OUT)
		return (execute_redirection_out(curr, info));
	else if (curr->type == REDIRECT_IN)
		return (execute_redirection_in(curr, info));
	else if (curr->type == APPEND)
		return (execute_redirection_append(curr, info));
	else if (curr->type == HEREDOC)
		return (open_heredoc(curr));
	return (0);
}
