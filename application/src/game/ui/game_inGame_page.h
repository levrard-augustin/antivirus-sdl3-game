/*
    Copyright (c) Augustin LEVRARD, Imanol LABARRERE.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#pragma once

#include "settings.h"
#include "game/ui/game_ui_manager.h"

typedef struct Scene Scene;

typedef struct GameInGamePage
{
    Scene* m_scene;
    GameUIManager* m_manager;
    UIFocusManager* m_focusManager;
    UIGridLayout* m_layout;
    UIGridLayout* m_layoutwerenoi;
    UIList* m_pageListid;
    UIList* m_counterList;
    UIList* m_image;
    bool m_slvUi;
    GameUIAction m_nextAction;
    UIObject* m_mainPanel;
} GameInGamePage;

GameInGamePage* GameInGamePage_create(Scene* scene, GameUIManager* manager);
void GameInGamePage_destroy(GameInGamePage* self);
void GameInGamePage_update(GameInGamePage* self, UIInput* input);
void GameInGamePage_updateCounterList(GameInGamePage* self);
