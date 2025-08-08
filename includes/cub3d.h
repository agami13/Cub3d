/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouaoud <ybouaoud@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 19:38:58 by amouhand          #+#    #+#             */
/*   Updated: 2025/05/01 15:57:44 by ybouaoud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../libft/libft.h"
# include "../minilibx-linux/mlx.h"
# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <stdbool.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define WIN_WIDTH 1200
# define WIN_HEIGHT 800
# define COLLISION_RADIUS 0.2
# define RAYS WIN_WIDTH
# define FOV 60
# define PLAYER_SPEED 2
# define PI 3.14159265358979323846
# define ROTATION_SPEED 0.02
# define RD 0.01745329251				// PI / 180
# define FOV_RAD 1.0471975506			// FOV * RD
# define RAD_RAYS_ANGLE 0.00087266462	// FOV_RAD / RAYS
# define TILE_SIZE_3D 64

# define GREY 0x00808080
# define RED 0x00FF0000
# define BLUE 0x000000FF
# define GREEN 0x0000FF00
# define WHITE 0xFFFFFFFF
# define BLACK 0x00000000
# define YELLOW 0x00FFFF00
# define CYAN 0x0000FFFF
# define MAGENTA 0x00FF00FF
# define BROWN 0x008B4513

# define SUCCESS 0
# define ERROR 1
# define TRUE 1
# define FALSE 0

typedef enum e_player_turn
{
	NO_TURN = 0,
	TURN_LEFT,
	TURN_RIGHT
}					t_player_turn;
typedef enum e_player_move
{
	NO_MOVE = 0,
	MOVE_UP,
	MOVE_DOWN,
	MOVE_LEFT,
	MOVE_RIGHT
}					t_player_move;

typedef enum e_key
{
	ESC = 65307,
	W = 119,
	A = 97,
	S = 115,
	D = 100,
	LEFT = 65361,
	RIGHT = 65363,
	UP = 65362,
	DOWN = 65364,
	SPACE = 32,
	F_Key = 102
}					t_key;

typedef enum e_direction
{
	NORTH = 1,
	SOUTH,
	WEST,
	EAST
}					t_direction;

typedef enum e_color_type
{
	CEILING = 0,
	FLOOR = 1
}					t_color_type;

typedef struct s_color
{
	int				r;
	int				g;
	int				b;
}					t_color;

typedef struct s_texture
{
	int				width;
	int				height;
	void			*img;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	char			*addr;
}					t_texture;
typedef struct s_moreinfo
{
	char			**file_lines;
	char			*no_texture;
	char			*so_texture;
	char			*we_texture;
	char			*ea_texture;
	t_color			floor_color;
	t_color			ceiling_color;
	t_texture		*ea_texture_data;
	t_texture		*we_texture_data;
	t_texture		*no_texture_data;
	t_texture		*so_texture_data;
}					t_moreinfo;

typedef struct s_point
{
	double			x;
	double			y;
}					t_point;

typedef struct s_player
{
	t_point			pos;
	t_player_turn	turndir;
	t_player_move	walkdir;
	double			angle;
}					t_player;

typedef struct s_ray
{
	double			rayangle;
	double			wallhitx;
	double			wallhity;
	int				hitvert;
	double			dist;
}					t_ray;

typedef struct s_map
{
	char			**grid;
	int				lines;
	int				width;
	int				height;
}					t_map;

typedef struct s_img
{
	void			*img;
	char			*pixel_ptr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	char			*addr;
}					t_img;

typedef struct s_game
{
	void			*mlx;
	void			*win;
	unsigned int	*color_buffer;
	t_player		player;
	t_map			map;
	t_ray			ray;
	t_moreinfo		info;
	t_img			img_data;
}					t_game;

int					init_game(t_game *game);
int					read_map(char *file);
int					copy_data(char **lines, int *j);
char				**further_split(char *s, char *set);
int					count_char_array(char **args);
void				free_char_array(char **args);
t_game				*get_game(void);
int					color_config(char **rgb, int type);
void				file_config(char *file, int direction);
int					parse_map(void);
int					validate_map(char **map);
int					clean_exit(t_game *game, int ret);
int					key_hook(int keycode, t_game *game);
int					count_words(char *s, char *charset);
int					is_charset(char c, char *charset);
int					is_rgb(char *rgb);
int					is_empty_line(char *line);
int					handle_config_line(char *line, int *arr);
int					check_config_counts(int *arr);
int					validate_configs(char **split, int *arr,
						char *id, char *line);
int					validate_internal_row(char **map, int i, int rows);
int					check_player_spawn(char **map);
int					validate_map(char **map);
int					check_border_chars(char *row);
int					check_adjacent_spaces(char **map, int i, int j, int rows);
int					check_exposed_areas(char **map, int curr_row,
						int other_row, int curr_len);
int					validate_first_last_rows(char *row);
int					is_valid_char(char c);
int					comma_check(char *line);

// testing
void				ft_pixel_put(t_img *img, int x, int y, int color);
void				set_player(char **map);
void				map_reorganize(char **map);
double				calculate_distance(t_point a, t_point b);

// raycasting
void				cast_rays(void);
void				creat_3d_projection(t_game *game, int ray);
int					pos_is_wall(double dx, double dy);
int					render_game(void *param);
int					key_release(int keycode, t_game *game);
void				update_player_pos(t_player *player);
double				update_angle(double angle);
void				movement_handler(t_game *game);
int					move_pos_is_wall(int x, int y);
int					view_check(double angle, double *inter, double *step,
						int is_horz);
int					direction_check(double angle, char c);
void				draw_wall(double WallTop, double WallBottom, int ray);
void				draw_ceiling(double WallTop, int ray);
void				draw_floor(double WallBottom, int ray);
int					move_is_valid(double newx, double newy,
						double stepx, double stepy);
void				update_rotation(t_player *player);
void				update_position(t_player *player, double *stepX,
						double *stepY);
double				calc_distance(double x1, double x2, double y1, double y2);

// texture
int					get_x(t_game *game);
int					texture_get_pixel(t_texture *texture, int x, int y);
int					load_texture(t_game *game, t_texture *texture, char *path);
t_texture			*texture_decide(t_game *game);
int					set_textures(t_game *game);

// cleaning
void				free_texture_paths(t_moreinfo *info);
void				destroy_texture_images(void *mlx, t_moreinfo *info);
void				free_texture_structs(t_moreinfo *info);
void				teardown_mlx(t_game *game);
void				parsing_clean_exit(t_game *game, int ret);

#endif