/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_flag.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 10:37:12 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 11:14:03 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	*get_export_flag(void)
{
	static int	value;

	return (&value);
}

void	update_export_flag(int new_value)
{
	int	*ptr;

	ptr = get_export_flag();
	*ptr = new_value;
}
