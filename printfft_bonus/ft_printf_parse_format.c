/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_format.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 20:49:51 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/28 14:00:10 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

#define FORMAT_NUMBERS "0123456789"
#define FORMAT_SPECIFIERS "cspdiuxX%"
#define FORMAT_FLAGS "-0 +#"

static int	ft_printf_parse_flags(t_buff *out, size_t *cursor, t_fmtsp *spec)
{
	size_t	i;

	i = 0;
	while (ft_strchr(FORMAT_FLAGS, out->data[*cursor + 1 + i]))
		++i;
	if (i == 0)
		return (0);
	spec->flags = ft_calloc(i + 1, sizeof(char));
	if (!spec->flags)
		return (1);
	ft_memcpy(spec->flags, out->data + (*cursor + 1), i);
	spec->len += i;
	return (0);
}

static int	ft_printf_parse_width(t_buff *out, size_t *cursor, t_fmtsp *spec)
{
	size_t	start;
	size_t	i;
	char	*tmp;

	i = 0;
	start = 1 + spec->len;
	while (ft_isdigit(out->data[*cursor + start + i]))
		++i;
	if (i == 0)
		return (0);
	tmp = ft_calloc(i + 1, sizeof(char));
	if (!tmp)
		return (1);
	ft_memcpy(tmp, out->data + (*cursor + start), i);
	spec->width = ft_atoi(tmp);
	free(tmp);
	spec->len += i;
	return (0);
}

static int	ft_printf_parse_precision(t_buff *out, size_t *cursor,
	t_fmtsp *spec)
{
	size_t	start;
	size_t	i;
	char	*tmp;

	i = 0;
	spec->len += 1;
	start = 1 + spec->len;
	spec->has_prec = 1;
	while (ft_isdigit(out->data[*cursor + start + i]))
		++i;
	if (i == 0)
		return (0);
	tmp = ft_calloc(i + 1, sizeof(char));
	if (!tmp)
		return (1);
	ft_memcpy(tmp, out->data + (*cursor + start), i);
	spec->prec = ft_atoi(tmp);
	free(tmp);
	spec->len += i;
	return (0);
}

static void	ft_printf_parse_spec(t_buff *out, size_t *cursor, t_fmtsp *spec)
{
	size_t	start;

	start = 1 + spec->len;
	if (!ft_strchr(FORMAT_SPECIFIERS, out->data[*cursor + start]))
		return ;
	spec->spec = out->data[*cursor + start];
	spec->len += 1;
}

int	ft_printf_parse_format(t_buff *out, size_t *cursor, t_fmtsp *spec)
{
	spec->flags = NULL;
	spec->width = 0;
	spec->prec = 0;
	spec->spec = '\0';
	spec->len = 0;
	spec->has_prec = 0;
	if (ft_printf_parse_flags(out, cursor, spec))
		return (1);
	if (ft_printf_parse_width(out, cursor, spec))
		return (1);
	if (out->data[*cursor + 1 + spec->len] == '.'
		&& ft_printf_parse_precision(out, cursor, spec))
		return (1);
	ft_printf_parse_spec(out, cursor, spec);
	return (0);
}
