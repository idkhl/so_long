/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idakhlao <idakhlao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 14:16:23 by idakhlao          #+#    #+#             */
/*   Updated: 2024/04/11 09:26:51 by idakhlao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

int	check_flood(t_map *tmp)
{
	int	i;
	int	j;

	i = 0;
	while (tmp->map[i])
	{
		j = 0;
		while (tmp->map[i][j])
		{
			if (tmp->map[i][j] == 'E')
				if (tmp->map[i - 1][j] != '.' && tmp->map[i + 1][j] != '.'
				&& tmp->map[i][j + 1] != '.' && tmp->map[i][j - 1] != '.')
					return (-1);
			j++;
		}
		i++;
	}
	if (count_collectibles(tmp->map) != 0)
		return (-1);
	return (0);
}

int	flood_fill(t_map *tmp, int i, int j)
{
	tmp->map[i][j] = '.';
	if (tmp->map[i - 1][j] == '0' || tmp->map[i - 1][j] == 'C')
		flood_fill(tmp, i - 1, j);
	if (tmp->map[i + 1][j] == '0' || tmp->map[i + 1][j] == 'C')
		flood_fill(tmp, i + 1, j);
	if (tmp->map[i][j + 1] == '0' || tmp->map[i][j + 1] == 'C')
		flood_fill(tmp, i, j + 1);
	if (tmp->map[i][j - 1] == '0' || tmp->map[i][j - 1] == 'C')
		flood_fill(tmp, i, j - 1);
	if (check_flood(tmp) == -1)
		return (-1);
	return (0);
}

t_map	*tmp_map(t_map *map)
{
	int		i;
	int		j;
	t_map	*tmp;

	i = -1;
	tmp = (t_map *)malloc(sizeof(t_map));
	if (tmp == NULL)
		return (free(tmp), NULL);
	tmp->width = map->width;
	tmp->height = map->height;
	tmp->map = (char **)malloc(sizeof(char *) * (tmp->height + 1));
	if (tmp->map == NULL)
		return (free(tmp), NULL);
	while (++i < map->height)
	{
		j = -1;
		tmp->map[i] = (char *)malloc(sizeof(char) * (map->width + 1));
		if (!tmp->map[i])
			return (free(tmp), NULL);
		while (map->map[i][++j])
			tmp->map[i][j] = map->map[i][j];
		tmp->map[i][j] = '\0';
	}
	tmp->map[i] = NULL;
	return (tmp);
}

void	starting_pos(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j])
		{
			if (map->map[i][j] == 'P')
			{
				map->pos_i = i;
				map->pos_j = j;
			}
			j++;
		}
		i++;
	}
}

int	valid_path(t_map *map)
{
	t_map	*tmp;

	starting_pos(map);
	tmp = tmp_map(map);
	if (flood_fill(tmp, map->pos_i, map->pos_j) == -1)
	{
		free_map(tmp);
		return (ft_printf("Error\nNo valid path found\n"), -1);
	}
	free_map(tmp);
	return (0);
}

// int	valid_path(t_map *map)
// {
// 	int		i;
// 	int		j;
// 	t_map	*tmp;

// 	tmp = tmp_map(map);
// 	i = 0;
// 	while (tmp->map[i])
// 	{
// 		j = 0;
// 		while (tmp->map[i][j])
// 		{
// 			if (tmp->map[i][j] == 'P')
// 			{
// 				if (flood_fill(tmp, i, j) == -1)
// 				{
// 					free_map(tmp);
// 					return (ft_printf("Error\nNo valid path found\n"), -1);
// 				}
// 				map->pos_i = i;
// 				map->pos_j = j;
// 			}
// 			j++;
// 		}
// 		i++;
// 	}
// 	free_map(tmp);
// 	return (0);
// }
