/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game/ui/game_inGame_page.h"
#include "game/ui/game_ui_manager.h"
#include "game/scene.h"
#include "common/ui_style.h"

static void GameInGamePage_onClick(void* selectable)
{
    GameInGamePage* self = (GameInGamePage*)UISelectable_getUserData(selectable);
    assert(self && "self must not be NULL");

    int action = UISelectable_getUserId(selectable);
    assert(action >= 0 && action < GAME_UI_ACTION_COUNT && "Invalid action id");

    self->m_nextAction = action;

    printf("Button clicked: %s\n", UIObject_getObjectName(selectable));
}

static void GameInGamePage_onItemChanged(void* selectable, int currItemIdx, int prevItemIdx, bool increase)
{
    GameInGamePage* self = (GameInGamePage*)UISelectable_getUserData(selectable);
    assert(self && "self must not be NULL");

    Scene* scene = self->m_scene;
    assert(scene && "scene must not be NULL");

    self->m_scene->m_indiceslv= currItemIdx;
    printf("%d",currItemIdx);
    printf("List item changed: %s\n", UIObject_getObjectName(selectable));
}

GameInGamePage* GameInGamePage_create(Scene* scene, GameUIManager* manager)
{
    UICanvas* canvas = manager->m_canvas;
    AssetManager* assets = Scene_getAssetManager(scene);
    UIRect rect = { 0 };
    TTF_Font* font = NULL;

    GameInGamePage* self = (GameInGamePage*)calloc(1, sizeof(GameInGamePage));
    AssertNew(self);

    self->m_manager = manager;
    self->m_scene = scene;
    self->m_mainPanel = UIObject_create("main-panel");
    self->m_nextAction = GAME_UI_ACTION_NONE;
    self->m_focusManager = UIFocusManager_create();
    UIFocusManager_setCanvas(self->m_focusManager,canvas);

    UIObject_setParent(self->m_mainPanel, canvas);
    rect.anchorMin = Vec2_set(0.25f, 0.0f);
    rect.anchorMax = Vec2_set(0.0f, 1.0f);
    UIObject_setRect(self->m_mainPanel, rect);

    UIGridLayout* layout = UIGridLayout_create("main-layout", 7, 1);
    UIObject_setParent(layout, self->m_mainPanel);
    UIGridLayout_setColumnSizes(layout, 120.0f);
    UIGridLayout_setRowSizes(layout, 30.0f);
    UIGridLayout_setRowSpacings(layout, 10.f);
    UIGridLayout_setRowSpacing(layout, 0, 20.f);

    font = AssetManager_getFont(assets, FONT_BIG_BOLD);
    UILabel* label;
    label = UILabel_create("inGame-label", font);
    font = AssetManager_getFont(assets, FONT_NORMAL);


    switch (self->m_scene->m_leveltypes)
    {
    case STARTER:
        UILabel_setTextString(label, "STARTER");
        break;
    case JUNIOR:
        UILabel_setTextString(label, "JUNIOR");
        break;
    case EXPERT:
        UILabel_setTextString(label, "EXPERT");
        break;
    case MASTER:
        UILabel_setTextString(label, "MASTER");
        break;
    default :
        UILabel_setTextString(label, "STARTER");
        break;
    }

    UILabel_setAnchor(label, Vec2_anchor_center);
    UILabel_setColor(label, g_colors.orange2);
    UIGridLayout_addObject(layout, label, 0, 0, 1, 1);


    UIGridLayout* layoutwerenoi = UIGridLayout_create("werenoi-layout", 5, 1);
    self->m_layoutwerenoi = layoutwerenoi;
    UIObject_setParent(layoutwerenoi, self->m_mainPanel);
    UIGridLayout_setColumnSizes(layoutwerenoi, 120.0f);
    UIGridLayout_setRowSizes(layoutwerenoi, 56.2f);

    UIGridLayout* layoutbutton = UIGridLayout_create("button-layout", 7, 1);
    self->m_layout = layoutbutton;
    UIObject_setParent(layoutbutton, self->m_mainPanel);
    UIGridLayout_setColumnSizes(layoutbutton, 120.0f);
    UIGridLayout_setRowSizes(layoutbutton, 30.0f);
    UIGridLayout_setRowSpacings(layoutbutton, 10.f);
    UIGridLayout_setRowSpacing(layoutbutton, 0, 20.f);

    UIButton* solutionButton = UIButton_create("solution-button", font);
    UIButton_setLabelString(solutionButton, "Solution");
    UIButton_setOnClickCallback(solutionButton, GameInGamePage_onClick);
    UISelectable_setUserData(solutionButton, self);
    UISelectable_setUserId(solutionButton, GAME_UI_ACTION_SOLUTION);
    UIStyle_setDefaultButton(solutionButton);

    UIGridLayout_addObject(layoutbutton, solutionButton, 4, 0, 1, 1);

    UIButton* restartButton = UIButton_create("restart-button", font);
    UIButton_setLabelString(restartButton, "Restart");
    UIButton_setOnClickCallback(restartButton, GameInGamePage_onClick);
    UISelectable_setUserData(restartButton, self);
    UISelectable_setUserId(restartButton, GAME_UI_ACTION_RESTART);
    UIStyle_setDefaultButton(restartButton);

    UIGridLayout_addObject(layoutbutton, restartButton, 5, 0, 1, 1);

    UIButton* menuButton = UIButton_create("menu-button", font);
    UIButton_setLabelString(menuButton, "Menu");
    UIButton_setOnClickCallback(menuButton, GameInGamePage_onClick);
    UISelectable_setUserData(menuButton, self);
    UISelectable_setUserId(menuButton, GAME_UI_ACTION_OPEN_TITLE);
    UIStyle_setDefaultButton(menuButton);

    UIGridLayout_addObject(layoutbutton, menuButton, 6, 0, 1, 1);

    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)solutionButton);
    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)menuButton);
    UIFocusManager_addSelectable(self->m_focusManager, (UISelectable*)restartButton);

    return self;
}

void GameInGamePage_destroy(GameInGamePage* self)
{
    if (!self) return;

    UIObject_destroy(self->m_mainPanel);
    UIFocusManager_destroy(self->m_focusManager);

    free(self);
}

void GameInGamePage_update(GameInGamePage* self, UIInput* input)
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
    case GAME_UI_ACTION_SOLUTION:

        self->m_scene->m_solution = !self->m_scene->m_solution;
        if (self->m_scene->m_solution)
        {
            self->m_scene->m_onetime = true;
            self->m_scene->m_indiceslv = 0;
        }
        else
        {
            self->m_scene->m_onetime = false;
        }
        GameInGamePage_updateCounterList(self);
        break;
    case GAME_UI_ACTION_OPEN_SETTINGS:
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_SETTINGS;
        break;
    case GAME_UI_ACTION_OPEN_TITLE:
        g_gameConfig.inLevel = false;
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

void GameInGamePage_updateCounterList(GameInGamePage* self)
{
    if (self->m_counterList != NULL)
    {
        UIObject_destroy(self->m_counterList);
        self->m_counterList = NULL;
    }
    if (self->m_image != NULL)
    {
        UIObject_destroy(self->m_image);
        self->m_image = NULL;
    }

    if (!self->m_scene->m_solution)
    {
        return;
    }

    Scene* scene = self->m_scene;
    AssetManager* assets = Scene_getAssetManager(scene);
    TTF_Font* font = NULL;
    font = AssetManager_getFont(assets, FONT_NORMAL);

    if (self->m_image != NULL)
    UIObject_destroy(self->m_image);

    UIImage* image = UIImage_create("werenoi-imge", self->m_scene->m_spriteWerenoi, 0);
    self->m_image = image;
    void UIImageVM_onRender(image);
    UIGridLayout_addObject(self->m_layoutwerenoi, image, 1, 0, 1, 1);

    if (self->m_counterList != NULL)
    {
        UIObject_destroy(self->m_counterList);
    }

    int stepsCount = self->m_scene->m_nbIdList;
    UIList* counterList = UIList_create(
        "counter-list", font, stepsCount,
        UI_LIST_CONFIG_AUTO_NAVIGATION
    );
    self->m_counterList = counterList;

    UIList_setLabelString(counterList, "Coups : ");
    for (int i = 0; i < stepsCount; ++i)
    {
        char buffer[64] = { 0 };
        sprintf(buffer, "%d", stepsCount - i - 1);
        UIList_setItemString(counterList, i, buffer);
    }
    UIStyle_setDefaultList(counterList, assets);
    UISelectable_setUserData(counterList, self);
    UISelectable_setUserId(counterList, 0);
    UIGridLayout_addObject(self->m_layout, counterList, 3, 0, 1, 1);
    UIFocusManager_addSelectable(self->m_focusManager, counterList);
    UIList_setOnItemChangedCallback(counterList, GameInGamePage_onItemChanged);
}
