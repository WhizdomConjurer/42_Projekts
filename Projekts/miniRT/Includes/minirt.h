/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 15:38:14 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 16:27:36 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <errno.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <math.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdbool.h>

# include "../MLX42/include/MLX42/MLX42.h"
# include "../libft_extend/libft.h"
# include "../common.h"

//*************************************************************/
// Basic Inits
//*************************************************************/
# define EPSILON 0.0001
# define SPECULAR_KV 0.5
# define SPECULAR_N 20
# define MIRROR 0.0
# define REFRACT 0.0
# define PATTERN_LEN 0.0
# define PATTERN_NUM 0
# define WIN_WIDTH 1280
# define WIN_HEIGHT 720
# define ANTIALIASING_ON FALSE

//*************************************************************/
// KEYS
//*************************************************************/
# define ESC_KEY 53
# define A_KEY 0
# define S_KEY 1
# define D_KEY 2
# define C_KEY 5
# define I_KEY 34
# define P_KEY 35
# define L_KEY 37
# define LEFT_CLICK 1
# define RIGHT_CLICK 2
# define MAX_KEY 65535

//*************************************************************/
// PARAMETER COUNTS
//*************************************************************/
# define PARAMS_PLANE 4
# define PARAMS_SPHERE 4
# define PARAMS_CYLINDER 6
# define PARAMS_TUBE 6
# define PARAMS_GH 5
# define PARAMS_CIRCLE 5
# define PARAMS_TRIANGLE 5
# define PARAMS_PLG 5
# define PARAMS_TORUS 6 
# define PARAMS_PARABOLOID 6

//*************************************************************/
// ERROR Message Macros
//*************************************************************/

# define ERR_PS "Parsing failed with unexpected Error"
# define ERR_MSG "Usage: ./miniRT scenes/mandatory.c"
# define ERR_FIL_NF "file not found"
# define ERR_NO_RT_FIL "No RT File was given"
# define ERR_MS_LIGHT_PARA "Missing light Parameter"
# define ERR_MS_CAM_PARA "Missing Camara Parameter"
# define ERR_MS_AMB_PARA "Missing Ambient Parameter"
# define ERR_INV_NP_PAR "Invalid number of params"
# define ERR_NOT_A_FLOAT "Value is not a float"
# define ERR_INV_NB_CORD "Invalid number of coordinates values"
# define ERR_INV_NB_ORIENT "Invalid number of orientation values"
# define ERR_INV_NB_COLORS "Invalid number of color values"
# define ERR_INVALID_SF_PARAMS "Invalid Param for Skyfunktion"
# define ERR_INV_SPEC_PAR "Invalid specular params"
# define ERR_INV_NO_PAR "Invalid Normal offset params"
# define ERR_INV_CFC_PAR "Invalid colorfunktion params"
# define ERR_INVALID_PATTERN_PARAMS "Invalid pattern params"
# define ERR_INV_BUMP_PAR "Invalid bump params"
# define ERR_INV_TEXT_PAR "Invalid texture params"
# define ERR_INV_MSC_PAR "Miscellaneous parsing failed"
# define ERR_TOO_MANY_AMBIENTS "Too many ambient params"
# define ERR_TOO_MANY_CAMERAS "Too many camera params"
# define ERR_NOT_A_ULONG "Value is not a unsigned long"
# define ERR_INVALID_TEXTURE "Texture Number is not Valid"
# define ERR_INVALID_TEXTURE "Texture Number is not Valid"
# define ERR_INVALID_DIAMETER "Diameter Number is not Valid"
# define ERR_INVALID_OBJECT "Obejkt parsing fails"
# define ERR_INV_AB_PAR "Invalid Count of Ambient ONLY USE 1"
# define ERR_INV_CAM_PAR "Invalid Count of Camera ONLY USE 1"
# define ERR_INV_SK_PAR "Invalid Count of Skyfunktion ONLY USE 1"

enum
{
	ON_KEYDOWN = 2,
	ON_KEYUP = 3,
	ON_MOUSEDOWN = 4,
	ON_MOUSEUP = 5,
	ON_MOUSEMOVE = 6,
	ON_EXPOSE = 12,
	ON_DESTROY = 17
};

//typedef struct s_event
//{
//	int		x;
//	int		y;
//	int		lastx;
//	int		lasty;
//	int		key[MAX_KEY];
//	int		mouse;
//	t_obj	*selection;
//	t_bool	torender;
//}	t_event;
//*************************************************************/
// Parsing
//*************************************************************/
int			ft_error_print(char *msg);
int			rt_file_open(t_rt_minirt *miniRT, char *path);
int			rt_error_parsing(char *msg, t_rt_minirt *minirt, char *line);
int			rt_light_parse(t_rt_minirt *miniRT, char *line);
t_rt_light	*rt_light_create(t_rt_minirt *miniRT);
void		rt_light_push(t_rt_light *new_light, t_rt_light **lights);
void		free_lights(t_rt_light **lights);
int			rt_ambient_parse(t_rt_minirt *miniRT, char *line);
int			rt_cam_parse(t_rt_minirt *miniRT, char *line, int i);
int			rt_specular_parse(char *str, t_rt_obj *obj);
int			rt_main_parse(char *line, t_rt_minirt *miniRT);
int			rt_colorfunktion_parse(char *str, t_rt_obj *obj);
int			rt_skyfunktion_parse(t_rt_minirt *miniRT, char *line);
int			rt_parse_nor_offset(char *str, t_rt_obj *obj);
int			rt_parse_msc(char *str, t_rt_obj *obj);
int			rt_handle_extras(t_rt_minirt *minirt, t_rt_obj *obj,
				char **params, int nb_params);
void		rt_expand_cylinders(t_rt_minirt *miniRT);
void		rt_free_textures(t_rt_minirt *rt);
void		on_resize(int32_t width, int32_t height, void *base_vd);

// Objects
//*************************************************************/
t_rt_obj	*rt_build_obj(t_rt_obj_enum id, t_rt_minirt *miniRT);

// Texture Init
//*************************************************************/
int			rt_sphere_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_parse_plane(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_tube_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_tube_parse_v2(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_gh_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_circle_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_triangle_parse(t_rt_minirt *minirt,
				char **params, t_rt_obj *obj);
int			rt_plg_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_parse_bump(char *param, t_rt_obj *obj, t_rt_minirt *rt);
int			rt_parse_texture(char *param, t_rt_obj *obj, t_rt_minirt *miniRT);
int			rt_torus_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj);
int			rt_paraleloid_parse(t_rt_minirt *miniRT,
				char **params, t_rt_obj *obj);
int			init_tex_arrays(t_rt_minirt *rt, size_t cap);
int			expand_tex_arrays(t_rt_minirt *rt);
int			ensure_tex_storage(t_rt_minirt *rt);
int			ensure_nor_storage(t_rt_minirt *rt);
int			init_nor_arrays(t_rt_minirt *rt, size_t cap);
int			expand_nor_arrays(t_rt_minirt *rt);

// Parsing Utils
//*************************************************************/
void		rfa(char **arr);
int			array_length(char **arr);
size_t		ft_strlen_s(const char *str);
int			rt_vectore_parse(char *str, t_float_v3 *vect);
int			rt_float_parse(char *str, float *num);
int			rt_ulong_parse(char *str, float *num);
int			rt_float(char *str);
int			rt_ulong(char *str);
float		rt_atof(char *str);
int			rt_float_parse(char *str, float *num);
int			rt_int_parse(char *str, int *num);
void		*ft_realloc(void *ptr, size_t old_size, size_t new_size);
void		rt_free(t_rt_minirt *miniRT);
int			same_path(const char *a, const char *b);

// Parsing Colors
//*************************************************************/
int			parse_color_v2(char *str, t_float_v3 *color);
int			rt_color_parse(char *str, t_float_v3 *color, t_float_v3 *color2);
float		rt_atoic(char *str);

//*************************************************************/
// User Interface Window
//*************************************************************/
bool		rt_init(t_rt_minirt *miniRT);
void		rt_clear(t_rt_minirt *miniRT);

//*************************************************************/
// Utils_OBJ
//*************************************************************/
t_rt_obj	*rt_build_obj(t_rt_obj_enum id, t_rt_minirt *miniRT);
void		print_vect(t_float_v3 v, const char *name);

//*************************************************************/
// Rendering
//*************************************************************/
void		rt_render(t_rt_minirt *miniRT);
t_float_v3	rt_trace(t_rt_minirt *base, t_rt_ray ray);
void		rt_func_scroll(double xdelta, double ydelta, void *param);
void		rt_key_func(mlx_key_data_t mkd, void *param);
int			is_invalid_pngfile(char *path);
void		on_scroll(double xdelta, double ydelta, void *base_vd);
float		rt_intersect_paraboloid(t_rt_paraboloid *pa, t_rt_ray ray);

#endif