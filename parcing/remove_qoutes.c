/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_qoutes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 10:25:31 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/26 19:04:12 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*remove_single(char *new_str, t_tok_info *info, int *j, char *str)
{
	int		i;
	char	*tmp;

	(1) && (info->s = ++(*j), i = --info->s);
	while (str[*j] && str[*j] != '\'')
		(*j)++;
	if (info->s != *j)
	{
		tmp = gc_strdup("", info->gc);
		while (++i < *j)
		{
			if (str[i] == '*')
				tmp = join_g(tmp, gc_strdup("\2*\2", info->gc), info->gc);
			else
				tmp = join_g(tmp, gc_strndup(&str[i], 1, info->gc), info->gc);
		}
		new_str = join_g(new_str, tmp, info->gc);
	}
	if (str[*j] == '\'')
		(*j)++;
	return (new_str);
}

char	*remove_double(t_tok_info *info, char *str, char *new_str, int *j)
{
	int		i;
	char	*tmp;

	(1) && (info->s = ++(*j), i = --info->s);
	while (str[*j] && str[*j] != '"')
		(*j)++;
	if (info->s != *j)
	{
		tmp = gc_strdup("", info->gc);
		while (++i < *j)
		{
			if (str[i] == '*')
				tmp = join_g(tmp, gc_strdup("\2*\2", info->gc), info->gc);
			else
				tmp = join_g(tmp, gc_strndup(&str[i], 1, info->gc), info->gc);
		}
		new_str = join_g(new_str, tmp, info->gc);
	}
	if (str[*j] == '"')
		(*j)++;
	return (new_str);
}

char	*remove_qoute(t_tok_info *info, char *src)
{
	int		j;
	char	*new_str;

	j = 0;
	new_str = gc_strdup("", info->gc);
	while (src[j])
	{
		if (src[j] == '\'')
			new_str = remove_single(new_str, info, &j, src);
		else if (src[j] == '"')
			new_str = remove_double(info, src, new_str, &j);
		else
		{
			info->s = j;
			while (src[j] && src[j] != '\'' && src[j] != '"')
				j++;
			new_str = join_g(new_str,
					gc_strndup(&src[info->s], j - info->s,
						info->gc), info->gc);
		}
	}
	return (new_str);
}
