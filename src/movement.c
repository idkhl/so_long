/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idakhlao <idakhlao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/09 17:57:17 by idakhlao          #+#    #+#             */
/*   Updated: 2024/04/09 18:02:55 by idakhlao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

void	move_player(t_data *data, int new_i, int new_j)
{
	if (data->map->map[new_i][new_j] == '0'
	|| data->map->map[new_i][new_j] == 'C'
	|| data->map->map[new_i][new_j] == 'P')
	{
		mlx_put_image_to_window(data->mlx, data->win, data->player, \
		new_j * 64, new_i * 64);
		mlx_put_image_to_window(data->mlx, data->win, data->floor, \
		data->map->pos_j * 64, data->map->pos_i * 64);
		data->map->pos_i = new_i;
		data->map->pos_j = new_j;
		if (data->map->map[new_i][new_j] == 'C')
		{
			data->collect++;
			data->map->map[new_i][new_j] = '0';
		}
		data->move_count++;
		ft_printf("MOVES: [%d]\n", data->move_count);
	}
	if (data->map->map[new_i][new_j] == 'E')
	{
		if (data->map->c_count == data->collect)
			on_destroy(data);
		else
			ft_printf("You missed some hearts\n");
	}
}

int	move(int keysym, t_data *data)
{
	if (keysym == XK_Up)
		move_player(data, data->map->pos_i - 1, data->map->pos_j);
	if (keysym == XK_Down)
		move_player(data, data->map->pos_i + 1, data->map->pos_j);
	if (keysym == XK_Left)
		move_player(data, data->map->pos_i, data->map->pos_j - 1);
	if (keysym == XK_Right)
		move_player(data, data->map->pos_i, data->map->pos_j + 1);
	return (0);
}

int	handle_keypress(int keysym, t_data *data)
{
	if (keysym == XK_Escape)
		on_destroy(data);
	move(keysym, data);
	return (0);
}
