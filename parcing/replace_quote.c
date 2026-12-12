/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   replace_quote.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 16:41:35 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 22:42:40 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*not_qout(t_tok_info *info, char *str, int *i, char *new_str)
{
	while (str[*i] && str[*i] != '\'' && str[*i] != '\"')
	{
		new_str = join_g_char(new_str, str[*i], info->gc);
		(*i)++;
	}
	return (new_str);
}

char	*is_double(t_tok_info *info, char *str, int *i, char *new_str)
{
	new_str = join_g_char(new_str, str[(*i)++], info->gc);
	while (str[*i] != '\"')
	{
		if (info->in_export_quote == 1)
		{
			if (str[*i] == '\'')
				new_str = join_g_char(new_str, 14, info->gc);
			else
				new_str = join_g_char(new_str, str[*i], info->gc);
		}
		else
		{
			if (str[*i] == 14)
				new_str = join_g_char(new_str, '\'', info->gc);
			else
				new_str = join_g_char(new_str, str[*i], info->gc);
		}
		(*i)++;
	}
	new_str = join_g_char(new_str, str[(*i)++], info->gc);
	return (new_str);
}

char	*is_single(t_tok_info *info, char *str, int *i, char *new_str)
{
	new_str = join_g_char(new_str, str[(*i)++], info->gc);
	while (str[*i] != '\'')
	{
		if (info->in_export_quote == 1)
		{
			if (str[*i] == '\"')
				new_str = join_g_char(new_str, 15, info->gc);
			else
				new_str = join_g_char(new_str, str[*i], info->gc);
		}
		else
		{
			if (str[*i] == 15)
				new_str = join_g_char(new_str, '\"', info->gc);
			else
				new_str = join_g_char(new_str, str[*i], info->gc);
		}
		(*i)++;
	}
	new_str = join_g_char(new_str, str[(*i)++], info->gc);
	return (new_str);
}

char	*replace_quote_export(t_tok_info *info, char *str, int flag)
{
	int		i;
	char	*new_str;

	i = 0;
	new_str = gc_strdup("", info->gc);
	info->in_export_quote = 0;
	(flag) && (info->in_export_quote = 1);
	while (str[i])
	{
		if (str[i] == '\"')
			new_str = is_double(info, str, &i, new_str);
		else if (str[i] == '\'')
			new_str = is_single(info, str, &i, new_str);
		else
			new_str = not_qout(info, str, &i, new_str);
	}
	return (new_str);
}

char	*replace_quote_expand(char *str, int flag)
{
	int	i;

	i = 0;
	if (!str)
		return (NULL);
	while (str[i])
	{
		if (flag == 1)
		{
			if (str[i] == '\'')
				str[i] = 14;
			else if (str[i] == '\"')
				str[i] = 15;
		}
		else
		{
			if (str[i] == 14)
				str[i] = '\'';
			else if (str[i] == 15)
				str[i] = '\"';
		}
		i++;
	}
	return (str);
}
