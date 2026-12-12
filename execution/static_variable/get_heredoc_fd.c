/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_heredoc_fd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 23:05:56 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 10:46:15 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	*get_heredoc_value(void)
{
	static int	value;

	return (&value);
}

void	update_heredoc_value(int new_value)
{
	int	*ptr;

	ptr = get_heredoc_value();
	*ptr = new_value;
}
