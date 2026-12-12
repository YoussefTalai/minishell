/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/03 02:29:19 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/16 23:56:01 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*gc_substr(char const *s, unsigned int t, size_t len, t_garbage **gc)
{
	size_t	i;
	size_t	size;
	char	*sub;

	if (!s)
		return (NULL);
	size = ft_strlen(s);
	if (t >= size)
		return (gc_strdup("", gc));
	if (size - t < len)
		len = size - t;
	sub = (char *)gc_malloc(len + 1, gc);
	if (!sub)
		return (NULL);
	i = 0;
	while (s[t] != '\0' && i < len)
	{
		sub[i] = s[t + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}
