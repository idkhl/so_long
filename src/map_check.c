/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   map_check.c										:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: idakhlao <idakhlao@student.42.fr>		  +#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/03/26 10:56:28 by idakhlao		  #+#	#+#			 */
/*   Updated: 2024/03/27 11:10:53 by idakhlao		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "../includes/so_long.h"

int	is_walled(t_map *map)
{
	int	i;

	i = 0;
	while (map->map[0][i] == '1' && map->map[map->height - 1][i] == '1')
		i++;
	if (i != map->width)
		return (-1);
	i = 0;
	while (map->map[i] && map->map[i][0] == '1'
	&& map->map[i][map->width - 1] == '1')
		i++;
	if (i != map->height)
		return (-1);
	return (0);
}

int	only_char(t_map *map, char c)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	k = 0;
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j])
		{
			if (map->map[i][j] == c)
				k++;
			j++;
		}
		i++;
	}
	if (k != 1)
		return (-1);
	return (0);
}

int	char_is_valid(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j])
		{
			if (map->map[i][j] == '0' || map->map[i][j] == '1'
			|| map->map[i][j] == 'C' || map->map[i][j] == 'E'
			|| map->map[i][j] == 'P')
				j++;
			else
				return (-1);
		}
		i++;
	}
	if (only_char(map, 'E') == -1 || only_char(map, 'P') == -1)
		return (-1);
	return (0);
}

int	check_one(t_map *map)
{
	int	i;
	int	j;
	int	collect;

	i = 0;
	collect = 0;
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j])
		{
			if (map->map[i][j] == 'C')
				collect++;
			j++;
		}
		i++;
	}
	if (collect < 1 || char_is_valid(map) == -1)
		return (-1);
	return (0);
}

int	map_check(t_map *map)
{
	if (check_one(map) == -1)
		return (ft_printf("Error\nMap is not valid\n"), -1);
	if (is_walled(map) == -1)
		return (ft_printf("Error\nMap is not surrounded by walls\n"), -1);
	return (0);
}
