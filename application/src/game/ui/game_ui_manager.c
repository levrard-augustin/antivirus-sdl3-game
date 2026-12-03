/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game/ui/game_ui_manager.h"
#include "game/ui/game_title_page.h"
#include "game/ui/game_level_page.h"
#include "game/ui/game_finish_page.h"
#include "game/ui/game_inGame_page.h"
#include "game/ui/game_settings_page.h"
#include "game/scene.h"
#include "game/game_config.h"

static void GameUIManager_closePages(GameUIManager* self);

GameUIManager* GameUIManager_create(Scene* scene)
{
    GameUIManager* self = (GameUIManager*)calloc(1, sizeof(GameUIManager));
    AssertNew(self);

    self->m_scene = scene;

    UICanvas* canvas = UICanvas_create("canvas");
    self->m_canvas = canvas;
    self->m_titlePage = GameTitlePage_create(scene, self);
    self->m_settingsPage = NULL;
    self->m_levelPage = NULL;

    return self;
}

void GameUIManager_destroy(GameUIManager* self)
{
    if (!self) return;

    GameUIManager_closePages(self);
    UIObject_destroy(self->m_canvas);

    free(self);
}

static void GameUIManager_closePages(GameUIManager* self)
{
    GameTitlePage_destroy(self->m_titlePage);
    GameSettingsPage_destroy(self->m_settingsPage);
    GameLevelPage_destroy(self->m_levelPage);
    GameFinishPage_destroy(self->m_finishPage);
    GameInGamePage_destroy(self->m_inGamePage);

    self->m_titlePage = NULL;
    self->m_settingsPage = NULL;
    self->m_levelPage = NULL;
    self->m_finishPage = NULL;
    self->m_inGamePage = NULL;
}

void GameUIManager_update(GameUIManager* self, UIInput* input)
{
    Scene* scene = self->m_scene;
    UIObject_update(self->m_canvas);
    if (self->m_titlePage)
    {
        GameTitlePage_update(self->m_titlePage, input);
    }
    if (self->m_settingsPage)
    {
        GameSettingsPage_update(self->m_settingsPage, input);
    }
    if (self->m_levelPage)
    {
        GameLevelPage_update(self->m_levelPage, input);
    }
    if (self->m_finishPage)
    {
        GameFinishPage_update(self->m_finishPage, input);
    }
    if (self->m_inGamePage)
    {
        GameInGamePage_update(self->m_inGamePage, input);
    }

    if (self->m_nextAction != GAME_UI_ACTION_NONE)
    {
        switch (self->m_nextAction)
        {
        case GAME_UI_ACTION_OPEN_SETTINGS:
            GameUIManager_closePages(self);
            self->m_settingsPage = GameSettingsPage_create(scene, self);
            break;

        case GAME_UI_ACTION_OPEN_FINISH:
            GameUIManager_closePages(self);
            self->m_finishPage = GameFinishPage_create(scene, self);
            break;

        case GAME_UI_ACTION_OPEN_TITLE:
            GameUIManager_closePages(self);
            self->m_titlePage = GameTitlePage_create(scene, self);
            break;

        case GAME_UI_ACTION_OPEN_LEVEL:
            GameUIManager_closePages(self);
            self->m_levelPage = GameLevelPage_create(scene, self);
            break;

        case GAME_UI_ACTION_START:
            GameUIManager_closePages(self);
            self->m_inGamePage = GameInGamePage_create(scene, self);
            g_gameConfig.inLevel = true;
            GameGraphics_setEnabled(scene->m_gameGraphics, true);
            break;
        }
        self->m_nextAction = GAME_UI_ACTION_NONE;
    }

    UIObject_update(self->m_canvas);
}

void GameUIManager_render(GameUIManager* self)
{
    UIObject_render(self->m_canvas);
}
