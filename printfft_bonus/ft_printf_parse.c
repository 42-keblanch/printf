/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 01:15:03 by kblanche          #+#    #+#             */
/*   Updated: 2026/11/18 18:37:54 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>
#define NULL_STR "(null)"

static void	ft_printf_parse2(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	if (fmtsp->specifier == PRINT_INTEGER)
		ft_printf_parse_integer(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_UNSIGNED)
		ft_printf_parse_unsigned(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_UPHEX)
		ft_printf_parse_uphex(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_LOHEX)
		ft_printf_parse_lohex(out, cursor, args, fmtsp);
	else if (fmtsp->specifier == PRINT_PERCENT)
		ft_printf_parse_percent(out, cursor, fmtsp);
	else
		++*cursor;
}

void	ft_printf_parse(t_buff *out, size_t *cursor, va_list *args)
{
	char	*percent_pos;
	t_fmtsp	fmtsp;

	if (*cursor >= out->curr_size)
		return ;
	percent_pos = ft_memchr(out->data + *cursor, '%', out->curr_size - *cursor);
	if (!percent_pos)
		return ;
	*cursor = percent_pos - out->data;
	fmtsp = ft_printf_parse_format(out, cursor);
	if (fmtsp.specifier == PRINT_CHAR)
		ft_printf_parse_char(out, cursor, args, &fmtsp);
	else if (fmtsp.specifier == PRINT_BUFF)
		ft_printf_parse_string(out, cursor, args, &fmtsp);
	else if (fmtsp.specifier == PRINT_POINTER)
		ft_printf_parse_pointer(out, cursor, args, &fmtsp);
	else if (fmtsp.specifier == PRINT_DECIMAL)
		ft_printf_parse_integer(out, cursor, args, &fmtsp);
	else
		ft_printf_parse2(out, cursor, args, &fmtsp);
	if (fmtsp.flags)
		free(fmtsp.flags);
	fmtsp.flags = 0;
}

void	ft_printf_parse_char(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	char	c;
	char	*buff;
	size_t	size;

	size = 1;
	if (fmtsp->width > 0)
		size = fmtsp->width;
	buff = malloc(size * sizeof(char));
	ft_memset(buff, ' ', size);
	c = va_arg(*args, int);
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
		buff[0] = c;
	else
		buff[size - 1] = c;
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	*cursor += ft_buff_insert(out, *cursor, buff, size);
	free(buff);
}

void	ft_printf_parse_string(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	char	*str;
	char	*buff;
	size_t	size;

	str = va_arg(*args, char *);
	if (!str)
		str = NULL_STR;
	size = ft_strlen(str);
	buff = str;
	if (fmtsp->width > size)
	{
		size = fmtsp->width;
		buff = malloc(size * sizeof(char));
		ft_memset(buff, ' ', size);
		if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
			ft_memcpy(buff, str, ft_strlen(str));
		else
			ft_memcpy(buff + (size - ft_strlen(str)), str, ft_strlen(str));
	}
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	*cursor += ft_buff_insert(out, *cursor, buff, size);
	if (buff != str)
		free(buff);
}

void	ft_printf_parse_pointer(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	void	*p;

	p = va_arg(*args, void *);
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	*cursor += ft_buff_insert_ptr(out, *cursor, p);
}
