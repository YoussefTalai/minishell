/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_join_g.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 17:00:34 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/25 18:55:53 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*join_g(char *s1, char *s2, t_garbage **gc)
{
	char	*con;
	size_t	i;
	size_t	j;

	if (!s1 && s2)
		return (gc_strdup(s2, gc));
	if (s1 && !s2)
		return (gc_strdup(s1, gc));
	if (!s1 && !s2)
		return (NULL);
	con = (char *)gc_malloc(ft_strlen(s1) + ft_strlen(s2) + 1, gc);
	if (!con)
		return (NULL);
	i = -1;
	while (++i < ft_strlen(s1))
		con[i] = s1[i];
	j = -1;
	while (++j < ft_strlen(s2))
		con[i + j] = s2[j];
	con[ft_strlen(s1) + ft_strlen(s2)] = '\0';
	return (con);
}

char	*join_g_char(char *s1, char c, t_garbage **gc)
{
	char	*con;
	size_t	i;

	if (!s1 && c)
		return (gc_strdup(&c, gc));
	if (s1 && !c)
		return (gc_strdup(s1, gc));
	if (!s1 && !c)
		return (NULL);
	con = (char *)gc_malloc(ft_strlen(s1) + 2, gc);
	if (!con)
		return (NULL);
	i = 0;
	while (i < ft_strlen(s1))
	{
		con[i] = s1[i];
		i++;
	}
	con[i] = c;
	con[i + 1] = '\0';
	return (con);
}
