/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text_parse.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/07/11 13:25:09 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef TEXT_PARSE_H
# define TEXT_PARSE_H

#include "cub3d.h"

typedef struct s_map {
    char    **grid;       /* O labirinto em si (array de strings) */
    t_vec_i size;         /* size.x (colunas) e size.y (linhas) */
    int     floor_color;  /* Cor do chão convertida para Hex */
    int     ceil_color;   /* Cor do teto convertida para Hex */
    char    *no_path;     /* Caminho da textura Norte */
    char    *so_path;     /* Caminho da textura Sul */
    char    *we_path;     /* Caminho da textura Oeste */
    char    *ea_path;     /* Caminho da textura Leste */
} t_map;

#endif