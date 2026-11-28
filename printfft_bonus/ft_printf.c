/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 19:58:49 by kblanche          #+#    #+#             */
/*   Updated: 2026/11/24 15:57:36 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../printfft_bonus.h"
#include "../libft.h"
#include <stdarg.h>
#include <unistd.h>
#include <stddef.h>

int	ft_printf(const char *str, ...)
{
	va_list		args;
	t_buff		out;
	int			ret;
	size_t		cursor;
	int			error;

	if (!str)
		return (-1);
	ft_buff_init_str(&out, str);
	if (!out.data)
		return (-1);
	va_start(args, str);
	cursor = 0;
	error = 0;
	while (!error && cursor < out.curr_size
		&& ft_memchr(out.data + cursor, '%', out.curr_size - cursor))
		error = ft_printf_parse(&out, &cursor, &args);
	if (!error)
		write(PRINTF_OUT, out.data, out.curr_size);
	ret = error;
	if (!ret)
		ret = out.curr_size;
	ft_buff_destroy(&out);
	va_end(args);
	return (ret);
}
