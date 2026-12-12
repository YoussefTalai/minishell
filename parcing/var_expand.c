/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_expand.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 13:55:56 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/26 18:28:23 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_var_value(char *str, t_tok_info *info)
{
	t_env	*env_tmp;

	env_tmp = info->env_l;
	while (env_tmp)
	{
		if (ft_strcmp(env_tmp->key, str) == 0 && env_tmp->flag == 0)
			return (env_tmp->value);
		env_tmp = env_tmp->next;
	}
	return (NULL);
}

char	*expand_sing(t_tok_info *info, char *str, int *j, char *new_str)
{
	char	*var_n;
	char	*var_value;
	int		len;

	var_n = gc_strndup(&str[info->var_start], *j - info->var_start, info->gc);
	var_value = replace_quote_expand(get_env_value(info->env_l, var_n), 1);
	len = count_words(var_value);
	if (len > info->len_expand)
		info->len_expand = len;
	if (var_value)
	{
		new_str = join_g(new_str, var_value, info->gc);
		if (ft_strcmp(var_value, "export") == 0)
			info->ex_is_qoute = true;
	}
	else
		new_str = join_g(new_str, var_value, info->gc);
	return (new_str);
}

int	check_sing(t_tok_info *info, char *str, int *j)
{
	int	flag;

	flag = 0;
	if ((str[*j] == '\"' && str[*j + 1] != '\"')
		|| (str[*j] == '\'' && str[*j + 1] != '\''))
	{
		info->var_start = ++(*j);
		while (str[*j] != '\"' && str[*j] != '\'')
		{
			flag = 1;
			(*j)++;
		}
	}
	if (str[*j] == '\"' && str[*j + 1] == '\'')
		flag = -1;
	return (flag);
}

void	help_sing(char *str, int *j, int *flag, t_tok_info *info)
{
	*flag = 0;
	info->var_start = ++(*j);
	while (str[*j] && (ft_isalnum(str[*j]) || str[*j] == '?' || str[*j] == '_'))
	{
		if (str[*j] == '?' && *flag == 0 && *j == info->var_start)
		{
			*flag = 1;
			break ;
		}
		(*j)++;
	}
}

char	*are_sing(t_tok_info *info, char *str, char *new, int *j)
{
	int		flag;
	char	*exit;

	help_sing(str, j, &flag, info);
	if (flag == 1)
	{
		(1) && ((*j)++, exit = ft_itoa(*get_status_value(), info->gc));
		new = join_g(new, exit, info->gc);
	}
	else if (*j > 0 && (str[*j] != '\"' || str[*j - 1] != '\'')
		&& *j == info->var_start)
		new = join_g(new, "$", info->gc);
	else if (!ft_isalnum(str[info->var_start])
		|| ((str[*j] == '\"' || str[*j] == '\'')
			&& (*j == info->var_start || (str[*j] == ' ' && info->feq))))
		new = join_g(new, "$", info->gc);
	else if (*j != info->var_start)
		new = expand_sing(info, str, j, new);
	else
	{
		info->expand = gc_strndup(&str[info->var_start],
				*j - info->var_start, info->gc);
		(1) && ((*j)++, new = join_g(new, info->expand, info->gc));
	}
	return (new);
}
