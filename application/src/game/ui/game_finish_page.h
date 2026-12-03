/*
    Copyright (c) Augustin LEVRARD, Imanol LABARRERE.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#pragma once

#include "settings.h"
#include "game/ui/game_ui_manager.h"

typedef struct Scene Scene;

typedef struct GameFinishPage
{
    Scene* m_scene;
    GameUIManager* m_manager;
    UIFocusManager* m_focusManager;

    UIList* m_difficultyList;

    GameUIAction m_nextAction;
    UIObject* m_mainPanel;
} GameFinishPage;

GameFinishPage* GameFinishPage_create(Scene* scene, GameUIManager* manager);
void GameFinishPage_destroy(GameFinishPage* self);
void GameFinishPage_update(GameFinishPage* self, UIInput* input);
