/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game/ui/game_finish_page.h"
#include "game/ui/game_ui_manager.h"
#include "game/scene.h"
#include "common/ui_style.h"

static void GameFinishPage_onClick(void* selectable)
{
    GameFinishPage* self = (GameFinishPage*)UISelectable_getUserData(selectable);
    assert(self && "self must not be NULL");

    int action = UISelectable_getUserId(selectable);
    assert(action >= 0 && action < GAME_UI_ACTION_COUNT && "Invalid action id");

    self->m_nextAction = action;

    printf("Button clicked: %s\n", UIObject_getObjectName(selectable));
}


GameFinishPage* GameFinishPage_create(Scene* scene, GameUIManager* manager)
{
    UICanvas* canvas = manager->m_canvas;
    AssetManager* assets = Scene_getAssetManager(scene);
    UIRect rect = { 0 };
    TTF_Font* font = NULL;

    GameFinishPage* self = (GameFinishPage*)calloc(1, sizeof(GameFinishPage));
    AssertNew(self);

    self->m_manager = manager;
    self->m_scene = scene;
    self->m_mainPanel = UIObject_create("main-panel");
    self->m_nextAction = GAME_UI_ACTION_NONE;
    self->m_focusManager = UIFocusManager_create();
    UIFocusManager_setCanvas(self->m_focusManager,canvas);

    UIObject_setParent(self->m_mainPanel, canvas);
    rect.anchorMin = Vec2_set(0.5f, 0.0f);
    rect.anchorMax = Vec2_set(0.5f, 1.0f);
    rect.offsetMin = Vec2_set(-75.f, 0.0f);
    rect.offsetMax = Vec2_set(+75.f, 0.0f);
    UIObject_setRect(self->m_mainPanel, rect);

    UIGridLayout* layout = UIGridLayout_create("main-layout", 5, 1);
    UIObject_setParent(layout, self->m_mainPanel);
    UIGridLayout_setRowSizes(layout, 25.0f);
    UIGridLayout_setRowSpacings(layout, 5.f);
    UIGridLayout_setRowSpacing(layout, 0, 20.f);

    font = AssetManager_getFont(assets, FONT_BIG_BOLD);
    UILabel* label = UILabel_create("title-label", font);
    UILabel_setTextString(label, "GAGNÉ");
    UILabel_setAnchor(label, Vec2_anchor_center);
    UILabel_setColor(label, g_colors.orange2);

    UIGridLayout_addObject(layout, label, 0, 0, 1, 1);

    font = AssetManager_getFont(assets, FONT_NORMAL);

    UIButton* levelButton = UIButton_create("level-button", font);
    UIButton_setLabelString(levelButton, "Levels");
    UIButton_setOnClickCallback(levelButton, GameFinishPage_onClick);
    UISelectable_setUserData(levelButton, self);
    UISelectable_setUserId(levelButton, GAME_UI_ACTION_OPEN_LEVEL);
    UIStyle_setDefaultButton(levelButton);

    UIGridLayout_addObject(layout, levelButton, 2, 0, 1, 1);

    UIButton* restartButton = UIButton_create("restart-button", font);
    UIButton_setLabelString(restartButton, "Restart");
    UIButton_setOnClickCallback(restartButton, GameFinishPage_onClick);
    UISelectable_setUserData(restartButton, self);
    UISelectable_setUserId(restartButton, GAME_UI_ACTION_RESTART);
    UIStyle_setDefaultButton(restartButton);

    UIGridLayout_addObject(layout, restartButton, 3, 0, 1, 1);

    UIButton* menuButton = UIButton_create("menu-button", font);
    UIButton_setLabelString(menuButton, "Menu");
    UIButton_setOnClickCallback(menuButton, GameFinishPage_onClick);
    UISelectable_setUserData(menuButton, self);
    UISelectable_setUserId(menuButton, GAME_UI_ACTION_OPEN_TITLE);
    UIStyle_setDefaultButton(menuButton);

    UIGridLayout_addObject(layout, menuButton, 4, 0, 1, 1);

    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)menuButton);
    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)levelButton);
    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)restartButton);
    UIFocusManager_setFocused(self->m_focusManager, menuButton);

    return self;
}

void GameFinishPage_destroy(GameFinishPage* self)
{
    if (!self) return;

    UIObject_destroy(self->m_mainPanel);
    UIFocusManager_destroy(self->m_focusManager);

    free(self);
}

void GameFinishPage_update(GameFinishPage* self, UIInput* input)
{
    UIFocusManager_update(self->m_focusManager, input);

    switch (self->m_nextAction)
    {
    case GAME_UI_ACTION_START:
        self->m_manager->m_nextAction = GAME_UI_ACTION_START;
        break;
    case GAME_UI_ACTION_RESTART:
        self->m_scene->m_restart = true;
        self->m_manager->m_nextAction = GAME_UI_ACTION_RESTART;
        self->m_manager->m_nextAction = GAME_UI_ACTION_START;
        break;
    case GAME_UI_ACTION_OPEN_SETTINGS:
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_SETTINGS;
        break;
    case GAME_UI_ACTION_OPEN_TITLE:
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_TITLE;
        break;
    case GAME_UI_ACTION_OPEN_FINISH:
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_FINISH;
        break;
    case GAME_UI_ACTION_OPEN_LEVEL:
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_LEVEL;
        break;
    case GAME_UI_ACTION_QUIT:
        Scene_quit(self->m_scene);
        break;
    default:
        break;
    }
    self->m_nextAction = GAME_UI_ACTION_NONE;
}
