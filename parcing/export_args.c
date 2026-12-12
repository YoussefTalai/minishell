/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_args.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 17:44:53 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/21 00:16:49 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**export_normal(t_tok_info *info, int *count,
		char *expanded_arg, char **args)
{
	char	**arg_split;

	arg_split = gc_split_export(expanded_arg, info->gc);
	while (*arg_split)
	{
		*arg_split = remove_qoute(info, *arg_split);
		*arg_split = replace_quote_expand(*arg_split, 0);
		args = append_arg(args, (*count)++, *arg_split, info->gc);
		arg_split++;
	}
	return (args);
}

int	is_qoute(char *str)
{
	while (*str)
	{
		if (*str == '\'')
			return (1);
		if (*str == '\"')
			return (1);
		str++;
	}
	return (0);
}

bool	is_valid_keyname(const char *s)
{
	int	i;

	i = 0;
	if (!s || !s[0])
		return (false);
	if (!(ft_isalpha(s[0]) || s[0] == '_'))
		return (false);
	i = 1;
	while (s[i])
	{
		if (!(ft_isalnum(s[i]) || s[i] == '_' || s[i] == '+'))
			return (false);
		i++;
	}
	return (true);
}

char	**casa_of_export(t_tok_info *info, char **args,
		char *new_str, int *count)
{
	info->key = gc_strndup(info->expand,
			info->value - info->expand, info->gc);
	info->key_quote = is_qoute(info->key);
	if (is_valid_keyname(remove_qoute(info, info->key))
		&& !info->ex_is_qoute && !info->key_quote)
	{
		new_str = replace_quote_export(info, info->expand, 0);
		new_str = remove_qoute(info, new_str);
		args = append_arg(args, (*count)++, new_str, info->gc);
	}
	else if (is_valid_keyname(remove_qoute(info, info->key))
		&& (info->ex_is_qoute || info->key_quote))
	{
		new_str = replace_quote_export(info, info->expand, 0);
		args = export_normal(info, count, new_str, args);
	}
	else if (!is_valid_keyname(remove_qoute(info, info->key)))
	{
		new_str = replace_quote_export(info, info->expand, 0);
		args = export_normal(info, count, new_str, args);
	}
	return (args);
}

char	**handle_export_p(t_tok_info *info, char **args,
		int *count, char **str)
{
	char	*new_str;

	new_str = NULL;
	info->i = 1;
	while (str[info->i])
	{
		new_str = replace_quote_export(info, str[info->i], 1);
		info->expand = expand_str_part(info, new_str);
		info->value = ft_strchr(info->expand, '=');
		if (info->value)
			args = casa_of_export(info, args, new_str, count);
		else
			args = export_normal(info, count, info->expand, args);
		info->i++;
	}
	return (args);
}
