/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_integer.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:43:35 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/25 17:59:51 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

int	ft_printf_parse_integer(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	char	*str;
	size_t	size;

	str = ft_itoa(va_arg(*args, int));
	if (!str)
		str = NULL_STR;
	size = ft_strlen(str);
	// buff = str;
	// if (fmtsp->width > size)
	// {
	// 	size = fmtsp->width;
	// 	buff = malloc(size * sizeof(char));
	// 	ft_memset(buff, ' ', size);
	// 	if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
	// 		ft_memcpy(buff, str, ft_strlen(str));
	// 	else
	// 		ft_memcpy(buff + (size - ft_strlen(str)), str, ft_strlen(str));
	// 	free (str);
	// }
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	*cursor += ft_buff_insert(out, *cursor, str, size);
	free(str);
	return (0);
}
