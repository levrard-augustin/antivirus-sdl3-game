/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game/ui/game_level_page.h"
#include "game/ui/game_ui_manager.h"
#include "game/scene.h"
#include "common/ui_style.h"

static void GameLevelPage_onClick(void* selectable)
{
    GameLevelPage* self = (GameLevelPage*)UISelectable_getUserData(selectable);
    assert(self && "self must not be NULL");

    int action = UISelectable_getUserId(selectable);
    assert(action >= 0 && action < GAME_UI_ACTION_COUNT && "Invalid action id");

    self->m_nextAction = action;

    printf("Button clicked: %s\n", UIObject_getObjectName(selectable));
}

static void GameLevelPage_onItemChanged(void* selectable, int currItemIdx, int prevItemIdx, bool increase)
{
    GameLevelPage* self = (GameLevelPage*)UISelectable_getUserData(selectable);
    assert(self && "self must not be NULL");

    Scene* scene = self->m_scene;
    assert(scene && "scene must not be NULL");

    printf("List item changed: %s\n", UIObject_getObjectName(selectable));
}

GameLevelPage* GameLevelPage_create(Scene* scene, GameUIManager* manager)
{
    UICanvas* canvas = manager->m_canvas;
    AssetManager* assets = Scene_getAssetManager(scene);
    UIRect rect = { 0 };
    TTF_Font* font = NULL;

    GameLevelPage* self = (GameLevelPage*)calloc(1, sizeof(GameLevelPage));
    AssertNew(self);

    self->m_manager = manager;
    self->m_scene = scene;
    self->m_mainPanel = UIObject_create("main-panel");
    self->m_nextAction = GAME_UI_ACTION_NONE;
    self->m_focusManager = UIFocusManager_create();
    UIFocusManager_setCanvas(self->m_focusManager, (UISelectable*)canvas);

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
    UILabel_setTextString(label, "Levels");
    UILabel_setAnchor(label, Vec2_anchor_center);
    UILabel_setColor(label, g_colors.orange2);

    UIGridLayout_addObject(layout, label, 0, 0, 1, 1);

    font = AssetManager_getFont(assets, FONT_NORMAL);

    const char* difficultyItems[] = { "STARTER", "JUNIOR", "EXPERT", "MASTER"};
    const int difficultyItemCount = sizeof(difficultyItems) / sizeof(difficultyItems[0]);

    UIList* difficultyList = UIList_create(
        "difficulty-list", font, difficultyItemCount,
        UI_LIST_CONFIG_CYCLE | UI_LIST_CONFIG_AUTO_NAVIGATION
    );

    self->m_difficultyList = difficultyList;

    UIList_setLabelString(difficultyList, "Difficulty");
    for (int i = 0; i < difficultyItemCount; ++i)
    {
        UIList_setItemString(difficultyList, i, difficultyItems[i]);
    }
    UIList_setSelectedItem(difficultyList, 0);
    UIStyle_setDefaultList(difficultyList, assets);
    UISelectable_setUserData(difficultyList, self);
    UISelectable_setUserId(difficultyList, GAME_UI_ACTION_NONE);
    UIList_setOnItemChangedCallback(difficultyList, GameLevelPage_onItemChanged);

    UIGridLayout_addObject(layout, difficultyList, 1, 0, 1, 1);
    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)difficultyList);

    UIButton* applyButton = UIButton_create("apply-button", font);
    UIButton_setLabelString(applyButton, "Apply levels");
    UIButton_setOnClickCallback(applyButton, GameLevelPage_onClick);
    UISelectable_setUserData(applyButton, self);
    UISelectable_setUserId(applyButton, GAME_UI_ACTION_APPLY_LEVEL);
    UIStyle_setDefaultButton(applyButton);

    UIGridLayout_addObject(layout, applyButton, 3, 0, 1, 1);
    UIFocusManager_addSelectable(self->m_focusManager, applyButton);

    UIButton* backButton = UIButton_create("back-button", font);
    UIButton_setLabelString(backButton, "Back");
    UIButton_setOnClickCallback(backButton, GameLevelPage_onClick);
    UISelectable_setUserData(backButton, self);
    UISelectable_setUserId(backButton, GAME_UI_ACTION_OPEN_TITLE);
    UIStyle_setDefaultButton(backButton);

    UIGridLayout_addObject(layout, backButton, 4, 0, 1, 1);

    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)backButton);

    UIFocusManager_setFocused(self->m_focusManager, (UISelectable*)difficultyList);

    return self;
}

void GameLevelPage_destroy(GameLevelPage* self)
{
    if (!self) return;

    UIObject_destroy(self->m_mainPanel);
    UIFocusManager_destroy(self->m_focusManager);

    free(self);
}

void GameLevelPage_update(GameLevelPage* self, UIInput* input)
{
    UIFocusManager_update(self->m_focusManager, input);

    switch (self->m_nextAction)
    {
    case GAME_UI_ACTION_APPLY_LEVEL:
    {
        int itemIndex = UIList_getSelectedItem(self->m_difficultyList);
        self->m_scene->m_changelevel = true;
        switch (itemIndex)
        {
        case 0: self->m_scene->m_leveltypes = STARTER; break;
        case 1: self->m_scene->m_leveltypes = JUNIOR; break;
        case 2: self->m_scene->m_leveltypes = EXPERT; break;
        case 3: self->m_scene->m_leveltypes = MASTER; break;
        default: self->m_scene->m_leveltypes = STARTER; break;
        }
        self->m_manager->m_nextAction = GAME_UI_ACTION_START;
        break;
    }
    case GAME_UI_ACTION_START:
        self->m_manager->m_nextAction = GAME_UI_ACTION_START;

        break;
    case GAME_UI_ACTION_OPEN_SETTINGS:
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_SETTINGS;
        break;
    case GAME_UI_ACTION_OPEN_LEVEL:
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_LEVEL;
        break;
    case GAME_UI_ACTION_OPEN_TITLE:
         self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_TITLE;
        break;
    case GAME_UI_ACTION_QUIT:
        Scene_quit(self->m_scene);
        break;
    default:
        break;
    }
    self->m_nextAction = GAME_UI_ACTION_NONE;
}
