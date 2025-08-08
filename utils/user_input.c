/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 20:25:21 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/21 23:48:54 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	movement_handler(t_game *game)
{
	t_player	*player;

	player = &game->player;
	if (player->turndir != NO_TURN)
		update_rotation(player);
	if (player->walkdir != NO_MOVE)
		update_player_pos(player);
}

int	key_hook(int keycode, t_game *game)
{
	t_player	*player;

	player = &game->player;
	if (keycode == ESC)
		clean_exit(game, 0);
	if (keycode == W)
		player->walkdir = MOVE_UP;
	if (keycode == A)
		player->walkdir = MOVE_LEFT;
	if (keycode == S)
		player->walkdir = MOVE_DOWN;
	if (keycode == D)
		player->walkdir = MOVE_RIGHT;
	if (keycode == LEFT)
		player->turndir = TURN_LEFT;
	if (keycode == RIGHT)
		player->turndir = TURN_RIGHT;
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	t_player	*player;

	player = &game->player;
	if (keycode == ESC)
		clean_exit(game, 0);
	if (keycode == W || keycode == S)
		game->player.walkdir = NO_MOVE;
	if (keycode == A || keycode == D)
		game->player.walkdir = NO_MOVE;
	if (keycode == LEFT || keycode == RIGHT)
		game->player.turndir = NO_TURN;
	return (0);
}
