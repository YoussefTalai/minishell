/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 15:55:57 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 22:48:31 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*expand_heredoc(t_tok_info *info, char *str, t_redirect *files)
{
	int		i;
	char	*new_str;
	char	*expand;

	if (!str)
		return (NULL);
	i = 0;
	new_str = gc_strdup("", info->gc);
	while (str[i])
	{
		if (str[i] == '$' && !files->here_qpute)
		{
			expand = are_sing(info, str, new_str, &i);
			new_str = replace_quote_expand(expand, 0);
		}
		else
		{
			new_str = join_g_char(new_str, str[i], info->gc);
			i++;
		}
	}
	return (new_str);
}

char	*expand_single_quote(char *new_str, t_tok_info *info,
		int *j, char *src)
{
	info->s = (*j)++;
	while (src[*j] && src[*j] != '\'')
		(*j)++;
	if (src[*j] == '\'')
		(*j)++;
	new_str = join_g(new_str,
			gc_strndup(&src[info->s], *j - info->s, info->gc),
			info->gc);
	return (new_str);
}

char	*help_expand(t_tok_info *info, char *src, char *new_str, int *j)
{
	if ((src[*j - 1] == '\"' && src[*j + 1] == '\"')
		|| (src[*j - 1] == '\'' && src[*j + 1] == '\''))
	{
		(*j) += 1;
		if (*j != info->s)
			new_str = join_g(new_str,
					gc_strndup(&src[info->s],
						*j - info->s, info->gc),
					info->gc);
		info->s = *j;
		return (NULL);
	}
	else if (info->s != *j)
	{
		new_str = join_g(new_str,
				gc_strndup(&src[info->s],
					*j - info->s, info->gc),
				info->gc);
		new_str = are_sing(info, src, new_str, j);
	}
	info->s = *j;
	return (new_str);
}

char	*expand_double_quote(char *new_str, t_tok_info *info,
		int *j, char *src)
{
	info->s = (*j)++;
	info->feq = 1;
	while (src[*j] && src[*j] != '"')
	{
		if (src[*j] == '$')
		{
			if (info->s != *j)
				new_str = join_g(new_str,
						gc_strndup(&src[info->s],
							*j - info->s, info->gc),
						info->gc);
			new_str = are_sing(info, src, new_str, j);
			info->s = *j;
		}
		else
			(*j)++;
	}
	if (src[*j] == '"')
		(*j)++;
	new_str = join_g(new_str,
			gc_strndup(&src[info->s], *j - info->s, info->gc),
			info->gc);
	return (new_str);
}

char	*expand_str_part(t_tok_info *info, char *src)
{
	int		j;
	char	*new_str;

	(1) && (j = 0, info->len_expand = 0, info->expand = NULL);
	(1) && (info->feq = -1, new_str = gc_strdup("", info->gc));
	while (src[j])
	{
		if (src[j] == '\'')
			new_str = expand_single_quote(new_str, info, &j, src);
		else if (src[j] == '"')
			new_str = expand_double_quote(new_str, info, &j, src);
		else if (src[j] == '$')
			(1) && (info->feq = 0, new_str = are_sing(info, src, new_str, &j));
		else
		{
			info->s = j;
			while (src[j] && src[j] != '\'' && src[j] != '"' && src[j] != '$')
				j++;
			if (info->s != j)
				new_str = join_g(new_str,
						gc_strndup(&src[info->s],
							j - info->s, info->gc), info->gc);
		}
	}
	return (new_str);
}
