/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#pragma once

#include "settings.h"

#define GAME_GRID_SIZE 7
#define GAME_MAX_PIECE 8
#define GAME_MAX_RABBIT_COUNT 1
#define GAME_MAX_2_VERT_COUNT 1
#define GAME_MAX_2_DIAG_COUNT 1
#define GAME_MAX_3_COUNT 1
#define MAX_BFS_STATES 50000

typedef struct Pos
{
    char x;
    char y;
} Pos;

typedef enum
{
    VIDE = 0,
    PION,
    VDIAG,
    VVERT,
    PAPG,
    PAPD,
    VERT,
    VERT2,
    DIAG2,
    SORTIE,
    BLOC
} PieceType;

typedef enum
{
    HAUT,
    GAUCHE,
    DROITE,
    BAS
} PieceRotation;

typedef struct Piece
{
    Pos tab_pos[3];
    PieceType type;
    PieceRotation rota;
    int size;
} Piece;

typedef struct GameCore
{
    Piece tab_plateau[GAME_GRID_SIZE][GAME_GRID_SIZE];
    int valeurh;
    int size;
} GameCore;

typedef struct List_piece
{
    Piece list_piece[GAME_MAX_PIECE];
    int count;
} List_piece;

typedef enum
{
    STARTER,
    JUNIOR,
    EXPERT,
    MASTER
} Level;

typedef struct SolverNode
{
    List_piece pieces;
    GameCore core;
} SolverNode;

typedef struct BFSQueue
{
    int nodes[MAX_BFS_STATES];
    int front;
    int back;
} BFSQueue;

Piece piece_create(PieceType type, Pos position, PieceRotation rota);
void add_piece(List_piece* liste, Piece piece);
bool is_winning(List_piece* pieces);
Piece rotatePiece(Piece piece, PieceRotation type);
bool canMovePiece(Piece* piece, int dx, int dy, List_piece* liste_piece);
void generate_grill(List_piece* liste, Level type);
