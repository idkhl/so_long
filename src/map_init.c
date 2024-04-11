/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idakhlao <idakhlao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 11:47:09 by idakhlao          #+#    #+#             */
/*   Updated: 2024/04/11 09:45:31 by idakhlao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static int	count_line(char **map)
{
	int	i;

	i = 0;
	if (map && *map)
	{
		while (map[i])
			i++;
	}
	return (i);
}

static int	count_column(char **map)
{
	int	i;

	i = 0;
	if (map && *map)
	{
		while (map[0][i])
			i++;
	}
	return (i);
}

char	**get_map(int fd)
{
	char	*map_line;
	char	*line;
	char	**map;
	int		err;

	map_line = 0;
	err = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (!ft_strncmp(line, "\n", ft_strlen(line)))
			err = 1;
		map_line = ft_strjoin(map_line, line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	if (err == 1)
	{
		free(map_line);
		return (0);
	}
	map = ft_split(map_line, '\n');
	free(map_line);
	return (map);
}

int	count_collectibles(char **map)
{
	int	i;
	int	j;
	int	c;

	i = 0;
	c = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'C')
				c++;
			j++;
		}
		i++;
	}
	return (c);
}

t_map	*init_map(int fd)
{
	t_map	*map;

	map = (t_map *)malloc(sizeof(t_map));
	if (!map)
	{
		free_map(map);
		return (ft_printf("Error\n"), NULL);
	}
	map->map = get_map(fd);
	if (!map->map)
	{
		ft_printf("Error reading map from file\n");
		free(map);
		return (NULL);
	}
	map->height = count_line(map->map);
	map->width = count_column(map->map);
	map->c_count = count_collectibles(map->map);
	return (map);
}
