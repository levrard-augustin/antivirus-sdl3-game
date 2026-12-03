/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game/ui/game_inGame_page.h"
#include "game/game_graphics.h"
#include "common/assets.h"
#include "common/common.h"
#include "game/input.h"
#include "game/core/game_core.h"
#include "game/core/hash.h"
#include "game/scene.h"
#include "game/game_config.h"

GameGraphics* GameGraphics_create(Scene* scene)
{
    GameGraphics* self = (GameGraphics*)calloc(1, sizeof(GameGraphics));
    AssertNew(self);

    self->m_scene = scene;
    self->m_padding = Vec2_set(0.0f, 0.0f);
    self->m_spacing = Vec2_set(0.1f, 0.1f);
    self->m_gridAABB.lower = Vec2_add(Vec2_set(-4.f, -4.f), Vec2_set(8.0f, 4.5f));
    self->m_gridAABB.upper = Vec2_add(Vec2_set(+4.f, +4.f), Vec2_set(8.0f, 4.5f));
    self->m_enabled = true;
    self->m_mouseWasDown = false;
    self->m_selectedPieceIndex = -1;
    self->m_selectedPieceCellIndex = -1;
    self->m_debugMap = game_hashmap_create(1000);
    self->m_firstplacement = true;

    AssetManager* assets = Scene_getAssetManager(scene);
    SpriteSheet* spriteSheet = AssetManager_getSpriteSheet(assets, SPRITE_GAME);
    AssertNew(spriteSheet);
    SpriteSheet* spriteSheetwerenoi = AssetManager_getSpriteSheet(assets, SPRITE_WERENOI);
    AssertNew(spriteSheetwerenoi);
    self->m_spriteRabbit = SpriteSheet_getGroupByName(spriteSheet, "rabbit");
    AssertNew(self->m_spriteRabbit);
    self->m_spriteRock = SpriteSheet_getGroupByName(spriteSheet, "rabbit-hole");
    AssertNew(self->m_spriteRock);
    self->m_scene->m_spriteWerenoi = SpriteSheet_getGroupByName(spriteSheetwerenoi, "werenoi");
    AssertNew(self->m_scene->m_spriteWerenoi);

    return self;
}

void GameGraphics_destroy(GameGraphics* self)
{
    if (!self) return;
    if (self->m_debugMap)
    {
        free(self->m_debugMap->m_entries);
        free(self->m_debugMap->m_idMap);
        free(self->m_debugMap);
    }
    free(self);
}

static void GameGraphics_updateCells(GameGraphics* self)
{
    float totalPaddingX = self->m_padding.x * 2.f;
    float totalPaddingY = self->m_padding.y * 2.f;
    float totalSpacingX = self->m_spacing.x * (GAME_GRID_SIZE - 1);
    float totalSpacingY = self->m_spacing.y * (GAME_GRID_SIZE - 1);
    Vec2 gridSize = AABB_getSize(&(self->m_gridAABB));
    float cellW = (gridSize.x - totalPaddingX - totalSpacingX) / GAME_GRID_SIZE;
    float cellH = (gridSize.y - totalPaddingY - totalSpacingY) / GAME_GRID_SIZE;
    for (int i = 0; i < GAME_GRID_SIZE; i++)
    {
        for (int j = 0; j < GAME_GRID_SIZE; j++)
        {
            float cellX = self->m_gridAABB.lower.x + self->m_padding.x + j * (cellW + self->m_spacing.x);
            float cellY = self->m_gridAABB.lower.y + self->m_padding.y + i * (cellH + self->m_spacing.y);
            self->m_cells[GAME_GRID_SIZE - 1 - i][j].lower = Vec2_set(cellX, cellY);
            self->m_cells[GAME_GRID_SIZE - 1 - i][j].upper = Vec2_set(cellX + cellW, cellY + cellH);
        }
    }
}

void GameGraphics_update(GameGraphics* self)
{
    assert(self && "self must not be NULL");
    Scene* scene = self->m_scene;
    Input* input = Scene_getInput(scene);
    Camera* camera = Scene_getCamera(scene);
    GameCore core;
    GameGraphics_updateCells(self);
    Vec2 mouseWorldPos = { 0 };
    Camera_viewToWorld(camera, input->mouse.position.x, input->mouse.position.y, &mouseWorldPos);

    if (self->m_scene->m_restart)
    {
        *self->m_pieces=self->saveGrid;
        self->m_scene->m_indiceslv = 0;
        self->m_scene->m_restart = false;
    }

    if (self->m_scene->m_changelevel || self->m_firstplacement)
    {
        List_piece* pieces = Scene_getPieces(scene);

        if (self->m_scene->m_changelevel)
        {
            GameHashmap_destroy(self->m_debugMap);
            self->m_debugMap = game_hashmap_create(1000);
            if (self->m_pieces)
            memset(self->m_pieces, 0, sizeof(List_piece));
        }

        generate_grill(pieces, self->m_scene->m_leveltypes);
        self->m_pieces = pieces;
        self->saveGrid = *self->m_pieces;

        GameCore_rebuildFromPieces(&core, self->m_pieces);
        self->m_scene->m_nbIdList =solver(self->m_debugMap, self->m_pieces, self->m_listSol, 200);
        self->m_scene->m_indiceslv = 0;
        if (self->m_scene->m_nbIdList > 0)
        {
            for (int i = 0; i < self->m_scene->m_nbIdList; i++)
            {
                int indexhash = self->m_listSol[i];
                GameCore* step = &self->m_debugMap->m_entries[indexhash].currState;
                print_game_core(step);
            }
        }
        self->m_scene->m_changelevel = false;
        self->m_firstplacement = false;
    }

    if (self->m_enabled == false)
    {
        return;
    }

    if (self->m_scene->m_solution)
    {
        int indexDemande = self->m_scene->m_indiceslv;
        if (indexDemande >= 0 && indexDemande < self->m_scene->m_nbIdList)
        {
            int indexDansHashmap = self->m_listSol[indexDemande];
            self->m_solution = &self->m_debugMap->m_entries[indexDansHashmap].currState;
        }
        else
        {
            if (self->m_scene->m_nbIdList > 0)
            {
                int firstIndex = self->m_listSol[0];
                self->m_solution = &self->m_debugMap->m_entries[firstIndex].currState;
            }
        }
    }

    if (input->mouse.leftPressed && !self->m_mouseWasDown && !self->m_scene->m_solution)
    {
        for (int i = 0; i < GAME_GRID_SIZE; i++)
        {
            for (int j = 0; j < GAME_GRID_SIZE; j++)
            {
                AABB* cellAABB = &(self->m_cells[i][j]);
                if (AABB_containsPoint(cellAABB, mouseWorldPos))
                {
                    self->m_selectedRowIndex = i;
                    self->m_selectedColIndex = j;
                    bool onClick = false;
                    for (int k = 0; k < self->m_pieces->count; k++)
                    {
                        Piece* piece = &self->m_pieces->list_piece[k];
                        for (int l = 0; l < piece->size; l++)
                        {
                            int px = piece->tab_pos[l].x;
                            int py = piece->tab_pos[l].y;
                            if (px == j && py == i && piece->type!=SORTIE && piece->type != BLOC)
                            {
                               onClick = true;
                               if (self->m_selectedPieceIndex == k)
                                   self->m_selectedPieceIndex = -1;
                               else
                               {
                                   self->m_selectedPieceCellIndex = l;
                                   self->m_selectedPieceIndex = k;
                               }
                               break;
                            }
                        }
                        if (!onClick && self->m_selectedPieceIndex != -1)
                        {
                            Piece* piece = &self->m_pieces->list_piece[self->m_selectedPieceIndex];

                            int anchor = self->m_selectedPieceCellIndex;

                            int dx = j - piece->tab_pos[anchor].x;
                            int dy = i - piece->tab_pos[anchor].y;
                            if ((dx == 1 && dy == 1) || (dx == 1 && dy == -1) || (dx == -1 && dy == 1) || (dx == -1 && dy == -1))
                            canMovePiece(piece, dx, dy, self->m_pieces->list_piece);

                            GameCore plateauActuel;
                            GameCore_rebuildFromPieces(&plateauActuel, self->m_pieces);

                            bool estDansLaSolution = false;
                            for (int i = 0; i < self->m_scene->m_nbIdList; i++)
                            {
                                int idHash = self->m_listSol[i];
                                GameCore* etape = &self->m_debugMap->m_entries[idHash].currState;
                                if (is_equal(&plateauActuel, etape))
                                {
                                    estDansLaSolution = true;
                                    self->m_scene->m_indiceslv = i;
                                    if (self->m_scene->m_solution && self->m_scene->m_inGamePage != NULL)
                                    {
                                        GameInGamePage_updateCounterList((GameInGamePage*)self->m_scene->m_inGamePage);
                                    }
                                    break;
                                }
                            }
                            if (!estDansLaSolution)
                            {
                                GameHashmap_destroy(self->m_debugMap);
                                self->m_debugMap = game_hashmap_create(1000);
                                self->m_scene->m_nbIdList = solver(self->m_debugMap, self->m_pieces, self->m_listSol, 200);
                                self->m_scene->m_indiceslv = 0;
                                if (self->m_scene->m_solution && self->m_scene->m_inGamePage != NULL)
                                {
                                    GameInGamePage_updateCounterList((GameInGamePage*)self->m_scene->m_inGamePage);
                                }
                            }

                            if (is_winning(self->m_pieces->list_piece))
                            {
                                g_gameConfig.inLevel = false;
                                self->m_scene->m_uiManager->m_nextAction = GAME_UI_ACTION_OPEN_FINISH;
                            }

                            GameCore core;
                            GameCore_rebuildFromPieces(&core, self->m_pieces);
                            if (piece->type == PION)
                            {
                                self->m_selectedPieceIndex = -1;
                                self->m_selectedPieceIndex = -1;
                            }

                        }
                    }
                }
            }
        }
    }
    if (!input->mouse.leftPressed)
        self->m_mouseWasDown = false;
}

void GameGraphics_render(GameGraphics* self)
{
    assert(self && "self must not be NULL");

    Scene* scene = self->m_scene;
    Camera* camera = Scene_getCamera(scene);
    float scale = Camera_getWorldToViewScale(camera);
    SDL_FRect rect = { 0 };

    List_piece tempSolutionPieces = { 0 };
    List_piece* m_piecesToDraw = NULL;
    if (self->m_scene->m_solution && self->m_solution != NULL)
    {
        extract_pieces_from_core(&tempSolutionPieces, (GameCore*)self->m_solution);
        self->m_piecesToDraw = &tempSolutionPieces;
        SDL_SetRenderDrawColor(g_renderer, 20, 20, 50, 255);
    }
    else
    {
        self->m_piecesToDraw = self->m_pieces;
        SDL_SetRenderDrawColor(g_renderer, 0, 0, 0, 255);
    }

    for (int i = 0; i < GAME_GRID_SIZE; i++)
    {
        for (int j = 0; j < GAME_GRID_SIZE; j++)
        {


            AABB* cellAABB = &(self->m_cells[i][j]);
            rect.x = Camera_worldToViewX(camera, cellAABB->lower.x);
            rect.y = Camera_worldToViewY(camera, cellAABB->upper.y);
            rect.w = (cellAABB->upper.x - cellAABB->lower.x) * scale;
            rect.h = (cellAABB->upper.y - cellAABB->lower.y) * scale;

            bool isSelected = (i == self->m_selectedRowIndex && j == self->m_selectedColIndex);
            SDL_Color color;

            if ((i + j) % 2 == 0)
                color = g_colors.green9;
            else
                color = g_colors.pink9;

            for (int k = 0; k < self->m_piecesToDraw->count; k++)
            {
                Piece piece = self->m_piecesToDraw->list_piece[k];
                if (piece.type == SORTIE && i == piece.tab_pos[0].x && j == piece.tab_pos[0].y)
                {
                    color = g_colors.red9;
                    break;
                }
                else if (piece.type == BLOC && i == piece.tab_pos[0].y && j == piece.tab_pos[0].x)
                {
                    color = g_colors.black;
                    break;
                }
            }
            if (isSelected && self->m_selectedPieceIndex != -1 ) color = g_colors.orange9;
            SDL_SetRenderDrawColor(g_renderer, color.r, color.g, color.b, 255);
            SDL_RenderFillRect(g_renderer, &rect);

            for (int p = 0; p < self->m_piecesToDraw->count; p++)
            {
                Piece* piece = &self->m_piecesToDraw->list_piece[p];
                for (int k = 0; k < piece->size; k++)
                {
                    if (piece->tab_pos[k].x == j && piece->tab_pos[k].y == i)
                    {
                        switch (piece->type)
                        {
                            case SORTIE:
                                SpriteGroup_setColorModFloat(self->m_spriteRock,0, 0, 0);
                                break;
                            case PION:
                                SpriteGroup_setColorModFloat(self->m_spriteRock,125, 0, 0);
                                break;
                            case VERT:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 0, 125, 0);
                                break;
                            case VERT2:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 20, 80, 15);
                                break;
                            case DIAG2:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 0, 0, 125);
                                break;
                            case VDIAG:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 255, 125, 0);
                                break;
                            case VVERT:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 140, 0, 140);
                                break;
                            case PAPG:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 115, 80, 50);
                                break;
                            case PAPD:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 255, 255, 0);
                                break;
                            case BLOC:
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 255, 255, 255);
                                break;
                            default :
                                SpriteGroup_setColorModFloat(self->m_spriteRock, 0, 255,0 );
                                break;
                        }
                        SpriteGroup* sprite =self->m_spriteRock;
                        SpriteGroup_render(sprite, 0, &rect, Vec2_anchor_north_west, 1.0f);

                    }
                }
            }
        }
    }
}
