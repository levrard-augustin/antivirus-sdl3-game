/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#pragma once

#include "settings.h"
#include "game/game_config.h"
#include "game/core/game_core.h"
#include "game/core/hash.h"

typedef struct Scene Scene;

#define GAME_GRID_SIZE 7

/// @brief Structure représentant la scène du menu principal du jeu.
typedef struct GameGraphics
{
    Scene* m_scene;
    AABB m_gridAABB;
    Vec2 m_padding;
    Vec2 m_spacing;

    AABB m_cells[GAME_GRID_SIZE][GAME_GRID_SIZE];

    int m_selectedRowIndex;
    int m_selectedColIndex;
    int m_selectedPieceIndex;
    int m_selectedPieceCellIndex;
    int m_listSol[200];

    SpriteGroup* m_spriteRabbit;
    SpriteGroup* m_spriteRock;
    List_piece* m_pieces;
    GameCore* m_solution;

    bool m_mouseWasDown;
    bool m_enabled;
    bool m_firstplacement;
    bool m_reSolving;

    List_piece saveGrid;
    List_piece* m_piecesToDraw;
    struct GameHashmap* m_debugMap;
} GameGraphics;

GameGraphics* GameGraphics_create(Scene* scene);
void GameGraphics_destroy(GameGraphics* self);
void GameGraphics_update(GameGraphics* self);
void GameGraphics_render(GameGraphics* self);

INLINE void GameGraphics_setEnabled(GameGraphics* self, bool enabled)
{
    assert(self && "self must not be NULL");
    self->m_enabled = enabled;
}


Piece rotatePiece(Piece piece, PieceRotation type);
Piece piece_create(PieceType type, Pos position, PieceRotation rota);
void add_piece(List_piece* liste, Piece piece);
bool canMovePiece(Piece* piece, int dx, int dy, List_piece* liste_piece);
