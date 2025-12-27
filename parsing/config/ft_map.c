/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_map.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: med <med@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 17:51:01 by eazmir            #+#    #+#             */
/*   Updated: 2025/12/27 03:58:50 by med              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "config.h"

int	ft_check_border_row(char *row)
{
	int	j;
	int	len;

	j = 0;
	len = ft_strlen(row);
	if (len > 0 && row[len - 1] == '\n')
		len--;
	while (j < len)
	{
		if (row[j] != '1' && row[j] != ' ' && row[j] != '\t')
			return (0);
		j++;
	}
	return (1);
}

int	ft_check_middle_row(char *row)
{
	int	j;
	int	len;

	len = ft_strlen(row);
	if (len > 0 && row[len - 1] == '\n')
		len--;
	j = 0;
	while (j < len && (row[j] == ' ' || row[j] == '\t'))
		j++;
	if (j < len && row[j] != '1')
		return (0);
	j = len - 1;
	while (j >= 0 && (row[j] == ' ' || row[j] == '\t'))
		j--;
	if (row[j] != '1')
		return (0);
	return (1);
}

int	ft_check_close_walls(char **maps, int height, int width)
{
	int	i;

	(void)width;
	i = 0;
	while (i < height)
	{
		if (i == 0 || i == height - 1)
		{
			if (!ft_check_border_row(maps[i]))
				return (0);
		}
		else
		{
			if (!ft_check_middle_row(maps[i]))
				return (0);
		}
		i++;
	}
	return (1);
}

int	ft_check_characters(char **map, int height, int width)
{
	int	i;
	int	j;
	int	l;

	(void)width;
	i = 0;
	while (i < height)
	{
		j = 0;
		l = ft_strlen(map[i]);
		while (j < l)
		{
			if (l == 1)
				return (0);
			if (!ft_strchr("10NSEW \t", map[i][j]))
			{
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	check_trailing_map_content(char **map, int height)
{
	int	i;
	int	j;
	int	found_end;

	i = 0;
	while (i < height)
	{
		j = 0;
		found_end = 0;
		while (map[i][j])
		{
			if (found_end && (map[i][j] == '1' || map[i][j] == '0'))
				return (0);
			if (map[i][j] != '1' && map[i][j] != '0' && map[i][j] != 'N'
				&& map[i][j] != 'S' && map[i][j] != 'E' && map[i][j] != 'W'
				&& map[i][j] != ' ' && map[i][j] != '\t' && map[i][j] != '\n')
				return (1);
			if ((map[i][j] == ' ' || map[i][j] == '\t') && j > 0
				&& (map[i][j - 1] == '1' || map[i][j - 1] == '0'))
				found_end = 1;
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_check_space_on_map(char **map, int height, int width)
{
	int		i;
	int		j;
	char	**cop_map;

	i = 0;
	cop_map = get_copy(map, height);
	while (i < height)
	{
		width = ft_strlen(cop_map[i]);
		j = 0;
		while (j < width && cop_map[i][j])
		{
			if (cop_map[i][j] == 'N' || cop_map[i][j] == '0'
				|| cop_map[i][j] == 'S' || cop_map[i][j] == 'E'
				|| cop_map[i][j] == 'W')
			{
				if (is_invalid_space(cop_map, i, j, height))
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
