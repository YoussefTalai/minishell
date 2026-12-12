/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_split_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 10:56:12 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/26 18:42:17 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	is_delim(int c)
{
	return (c == '\t' || c == ' ' || c == '\n');
}

int	word_len(const char *s)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (s[i])
	{
		if (!quote && (s[i] == '\'' || s[i] == '"'))
			quote = s[i];
		else if (quote && s[i] == quote)
			quote = 0;
		else if (!quote && is_delim(s[i]))
			break ;
		i++;
	}
	return (i);
}

int	count_words(const char *s)
{
	int		i;
	int		count;
	char	quote;

	(1) && (i = 0, count = 0, quote = 0);
	if (!s)
		return (i);
	while (s[i])
	{
		while (is_delim(s[i]))
			i++;
		if (!s[i])
			break ;
		(1) && (count++, --i);
		while (s[++i])
		{
			if (!quote && (s[i] == '\'' || s[i] == '"'))
				quote = s[i];
			else if (quote && s[i] == quote)
				quote = 0;
			else if (!quote && is_delim(s[i]))
				break ;
		}
	}
	return (count);
}

char	**gc_split_export(const char *s, t_garbage **gc)
{
	int		i;
	int		k;
	int		len;
	int		words;
	char	**out;

	i = 0;
	k = 0;
	words = count_words(s);
	out = gc_malloc((words + 1) * sizeof(char *), gc);
	if (!out)
		return (NULL);
	while (s[i] && k < words)
	{
		while (s[i] && is_delim(s[i]))
			i++;
		len = word_len(s + i);
		out[k] = gc_substr(s, i, len, gc);
		if (!out[k])
			return (NULL);
		i += len;
		k++;
	}
	out[k] = NULL;
	return (out);
}
