/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 00:16:58 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/23 13:33:31 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	counter_words(char const *s, char c)
{
	int	i;
	int	count_words;

	i = 0;
	count_words = 0;
	while (s[i])
	{
		if (s[i] != c && (i == 0 || s[i - 1] == c))
			count_words++;
		i++;
	}
	return (count_words);
}

char	**ft_other_split(char const *s, char c, t_garbage **gc)
{
	int		i;
	int		index_word;
	int		len_word;
	char	**he;

	i = 0;
	he = (char **)gc_malloc(((counter_words(s, c)) + 1) * sizeof(char *), gc);
	if (!he)
		return (NULL);
	index_word = 0;
	while (s[i] && index_word < (counter_words(s, c)))
	{
		while (s[i] == c)
			i++;
		len_word = 0;
		while (s[i + len_word] != c && s[i + len_word] != '\0')
			len_word++;
		he[index_word] = gc_substr(s, i, len_word, gc);
		if (!he[index_word])
			return (NULL);
		(1) && (i += len_word, index_word++);
	}
	he[index_word] = NULL;
	return (he);
}

char	**gc_split(char const *s, char c, t_garbage **gc)
{
	if (!s)
		return (NULL);
	return (ft_other_split(s, c, gc));
}
