/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_unsigned.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:43:35 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/25 21:35:08 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

static void	init(va_list *args, char **str)
{
	t_uint	n;

	n = va_arg(*args, t_uint);
	*str = ft_uitoa(n);
}

static void	fill_buff(char **buff, size_t size, char *str, t_fmtsp *fmtsp)
{
	*buff = malloc(size * sizeof(char));
	if (!*buff)
		return ;
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '0') &&
		!ft_strchr(fmtsp->flags, '-') && !fmtsp->has_precision)
		ft_memset(*buff, '0', size);
	else
		ft_memset(*buff, ' ', size);
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
	{
		if (!fmtsp->has_precision || fmtsp->precision < ft_strlen(str))
			ft_memcpy(*buff, str, ft_strlen(str));
		else
		{
			ft_memset(*buff, '0', fmtsp->precision);
			ft_memcpy(*buff + fmtsp->precision - ft_strlen(str), str, ft_strlen(str));
		}
	}
	else
	{
		if (fmtsp->has_precision)
			ft_memset(*buff + size - fmtsp->precision, '0', fmtsp->precision);
		ft_memcpy(*buff + size - ft_strlen(str), str, ft_strlen(str));
	}
}

static size_t	compute_size(char *str, t_fmtsp *fmtsp)
{
	size_t	size;

	size = ft_strlen(str);
	if (size < fmtsp->width)
		size = fmtsp->width;
	if (fmtsp->has_precision && size < fmtsp->precision)
		size = fmtsp->precision;
	return (size);
}

int	ft_printf_parse_unsigned(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	char	*str;
	char	*buff;
	size_t	size;

	init(args, &str);
	if (!str)
		return (1);
	size = compute_size(str, fmtsp);
	fill_buff(&buff, size, str, fmtsp);
	free(str);
	if (!buff)
		return (1);
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	ft_buff_insert(out, *cursor, buff, size);
	free(buff);
	*cursor += size;
	return (0);
}
