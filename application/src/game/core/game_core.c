/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game_core.h"
#include "hash.h"
#include "game/scene.h"
#include "game/game_graphics.h"


Piece piece_create(PieceType type, Pos position, PieceRotation rota)
{
    Piece piece = { 0 };
    switch (type)
    {
    case VDIAG: // Piece en V diagonale
        piece.tab_pos[0] = (Pos){ position.x, position.y };
        piece.tab_pos[1] = (Pos){ position.x - 1, position.y + 1 };     //      X
        piece.tab_pos[2] = (Pos){ position.x + 1, position.y + 1 };     //  X       X
        piece.size = 3;
        piece.type = type;
        break;

    case PION: // Pion principal (virus)
        piece.tab_pos[0] = (Pos){ position.x, position.y };             //  X
        piece.tab_pos[1] = (Pos){ position.x - 1, position.y + 1 };     //      X
        piece.size = 2;
        piece.type = type;
        break;

    case VVERT: // Piece en V verticale
        piece.tab_pos[0] = (Pos){ position.x, position.y };             //  X   X
        piece.tab_pos[1] = (Pos){ position.x, position.y + 2 };         //
        piece.tab_pos[2] = (Pos){ position.x - 2, position.y };         //      X
        piece.size = 3;
        piece.type = type;
        break;

    case PAPG: // Piece en L/papillon gauche
        piece.tab_pos[0] = (Pos){ position.x, position.y };             //  X
        piece.tab_pos[1] = (Pos){ position.x - 1, position.y - 1 };     //      X
        piece.tab_pos[2] = (Pos){ position.x, position.y + 2 };         //      X
        piece.size = 3;
        piece.type = type;
        break;

    case PAPD: // Piece en L/papillon droite
        piece.tab_pos[0] = (Pos){ position.x, position.y };             //      X
        piece.tab_pos[1] = (Pos){ position.x + 1, position.y - 1 };     //  X
        piece.tab_pos[2] = (Pos){ position.x, position.y + 2 };         //  X
        piece.size = 3;
        piece.type = type;
        break;

    case VERT: // Piece droite de taille 3
        piece.tab_pos[0] = (Pos){ position.x, position.y };             //  X   X   X
        piece.tab_pos[1] = (Pos){ position.x + 2, position.y };
        piece.tab_pos[2] = (Pos){ position.x - 2, position.y };
        piece.size = 3;
        piece.type = type;
        break;

    case VERT2: // Piece droite de taille 2
        piece.tab_pos[0] = (Pos){ position.x, position.y };             //  X
        piece.tab_pos[1] = (Pos){ position.x, position.y + 2 };         //  X
        piece.size = 2;
        piece.type = type;
        break;

    case DIAG2: // Piece diagonale de taille 2
        piece.tab_pos[0] = (Pos){ position.x, position.y };             //      X
        piece.tab_pos[1] = (Pos){ position.x - 1, position.y + 1 };     //  X
        piece.size = 2;
        piece.type = type;
        break;

    case SORTIE:
        piece.tab_pos[0] = (Pos){ position.x, position.y };
        piece.size = 1;
        piece.type = type;
        break;

    case BLOC:
        piece.tab_pos[0] = (Pos){ position.x, position.y };
        piece.size = 1;
        piece.type = type;
        break;
    }
    piece.rota = rota;
    piece = rotatePiece(piece, rota);
    return piece;
}

void generate_grill(List_piece* liste, Level type)
{
    GameCore core;
    srand(time(NULL));
    int piece = 0;

    Piece pion;
    Piece papg;
    Piece papd;
    Piece vdiag;
    Piece sortie;
    Piece vvert;
    Piece vert;
    Piece vert2;
    Piece diag2;
    Piece bloc1;
    Piece bloc2;

    switch (type)
    {
    case STARTER:
        pion = piece_create(PION, (Pos) { 4, 2 }, GAUCHE);
        vdiag = piece_create(VDIAG, (Pos) { 3, 5 }, BAS);
        sortie = piece_create(SORTIE, (Pos) { 0, 0 }, HAUT);
        vvert = piece_create(VVERT, (Pos) { 3, 3 }, DROITE);
        bloc1 = piece_create(BLOC, (Pos) { 1, 5 }, HAUT);
        bloc2 = piece_create(BLOC, (Pos) { 4, 6 }, HAUT);
        add_piece(liste, pion);
        add_piece(liste, vdiag);
        add_piece(liste, sortie);
        add_piece(liste, vvert);
        add_piece(liste, bloc1);
        add_piece(liste, bloc2);
        break;

    case JUNIOR:
        pion = piece_create(PION, (Pos) { 4, 2 }, GAUCHE);
        papg = piece_create(PAPG, (Pos) { 6, 2 }, HAUT);
        papd = piece_create(PAPD, (Pos) { 3, 5 }, BAS);
        sortie = piece_create(SORTIE, (Pos) { 0, 0 }, HAUT);
        vvert = piece_create(VVERT, (Pos) { 0, 0 }, GAUCHE);
        bloc1 = piece_create(BLOC, (Pos) { 0, 4 }, HAUT);
        add_piece(liste, sortie);
        add_piece(liste, bloc1);
        add_piece(liste, vvert);
        add_piece(liste, papg);
        add_piece(liste, papd);
        add_piece(liste, pion);
        break;

    case EXPERT:
        generate_solved_board(liste);
        shuffle_board(liste, 300000);
        GameCore_rebuildFromPieces(&core, liste);
        print_game_core(&core);
        break;

    case MASTER:
        Piece pion = piece_create(PION, (Pos) { 4, 2 }, GAUCHE);
        Piece sortie = piece_create(SORTIE, (Pos) { 0, 0 }, HAUT);
        add_piece(liste, sortie);
        add_piece(liste, pion);
        break;
    }
}

void add_piece(List_piece* liste, Piece piece)
{
    if (liste->count < GAME_MAX_PIECE)
    {
        liste->list_piece[liste->count] = piece;
        liste->count++;
    }
}

Piece rotatePiece(Piece piece, PieceRotation type)
{
    Pos pivot = piece.tab_pos[0];

    for (int i = 1; i < piece.size; i++)
    {
        int rel_x = piece.tab_pos[i].x - pivot.x;
        int rel_y = piece.tab_pos[i].y - pivot.y;

        int new_rel_x, new_rel_y;

        switch (type)
        {
        case HAUT:
            return piece;
            break;

        case DROITE: // Rotation 270 degres
            new_rel_x = -rel_y;
            new_rel_y = rel_x;
            break;

        case GAUCHE: // Rotation 90 degres
            new_rel_x = rel_y;
            new_rel_y = -rel_x;
            break;

        case BAS: // Rotation 180 degres
            new_rel_x = -rel_x;
            new_rel_y = -rel_y;
            break;

        default:
            return piece;
            break;
        }
        piece.tab_pos[i].x = pivot.x + new_rel_x;
        piece.tab_pos[i].y = pivot.y + new_rel_y;
    }

    return piece;
}

bool canMovePiece(Piece* piece, int dx, int dy, List_piece* liste_piece)
{
    for (int i = 0; i < piece->size; i++)
    {
        int nx = piece->tab_pos[i].x + dx;
        int ny = piece->tab_pos[i].y + dy;

        if (nx < 0 || nx >= GAME_GRID_SIZE || ny < 0 || ny >= GAME_GRID_SIZE)
            return false;

        for (int p = 0; p < liste_piece->count; p++)
        {
            Piece* autre = &liste_piece->list_piece[p];
            if (autre == piece) continue;

            for (int j = 0; j < autre->size; j++)
            {
                if (nx == autre->tab_pos[j].x && ny == autre->tab_pos[j].y && autre->type != SORTIE)
                    return false;
            }
        }
    }

    for (int i = 0; i < piece->size; i++)
    {
        piece->tab_pos[i].x += dx;
        piece->tab_pos[i].y += dy;
    }

    return true;
}

bool is_winning(List_piece* pieces)
{
    Piece* pion = NULL;
    Piece* sortie = NULL;
    for (int j = 0; j < pieces->count; j++)
    {
        if (pieces->list_piece[j].type == PION)
            pion = &pieces->list_piece[j];
    }
    if (pion == NULL)
    {
        return false;
    }
    for (int i = 0; i < pion->size; i++)
    {
        if (pion->tab_pos[i].x == 0 &&
            pion->tab_pos[i].y == 0)
        {
            return true;
        }
    }
    return false;
}
