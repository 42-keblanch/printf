/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 01:15:03 by kblanche          #+#    #+#             */
/*   Updated: 2026/11/24 16:42:43 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

static int	ft_printf_parse2(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	int	error;

	error = 0;
	if (fmtsp->specifier == PRINT_INTEGER)
		error = ft_printf_parse_integer(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_DECIMAL)
		error = ft_printf_parse_integer(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_UNSIGNED)
		error = ft_printf_parse_unsigned(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_UPHEX)
		error = ft_printf_parse_uphex(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_LOHEX)
		error = ft_printf_parse_lohex(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_PERCENT)
		error = ft_printf_parse_percent(out, cursor, fmtsp);
	else
		++*cursor;
	return (error);
}

int	ft_printf_parse(t_buff *out, size_t *cursor, va_list *args)
{
	char	*percent_pos;
	t_fmtsp	fmtsp;
	int		error;

	if (*cursor >= out->curr_size)
		return (0);
	percent_pos = ft_memchr(out->data + *cursor, '%', out->curr_size - *cursor);
	if (!percent_pos)
		return (0);
	error = 0;
	*cursor = percent_pos - out->data;
	fmtsp = ft_printf_parse_format(out, cursor);
	if (fmtsp.specifier == PRINT_CHAR)
		error = ft_printf_parse_char(out, cursor, args, &fmtsp);
	else if (fmtsp.specifier == PRINT_BUFF)
		error = ft_printf_parse_string(out, cursor, args, &fmtsp);
	else if (fmtsp.specifier == PRINT_POINTER)
		error = ft_printf_parse_pointer(out, cursor, args, &fmtsp);
	else
		error = ft_printf_parse2(out, cursor, args, &fmtsp);
	if (fmtsp.flags)
		free(fmtsp.flags);
	fmtsp.flags = 0;
	return (error);
}

int	ft_printf_parse_percent(t_buff *out, size_t *cursor,
	t_fmtsp *fmtsp)
{
	size_t	tmp;

	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	tmp = ft_buff_insert_char(out, *cursor, '%');
	*cursor += tmp;
	if (tmp != 1)
		return (1);
	return (0);
}
