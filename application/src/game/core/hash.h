#pragma once

#include "settings.h"
#include "game_core.h"


typedef struct GameHashmapEntry
{
    int prevStateid;
    GameCore currState;
} GameHashmapEntry;


typedef struct GameHashmap
{
    GameHashmapEntry* m_entries;
    size_t* m_idMap;
    size_t m_capacity;
    size_t m_size;
} GameHashmap;


void print_game_core(GameCore* state);
void hash_print(GameHashmap* map);
bool is_equal(GameCore* gamecore1, GameCore* gamecore2);
void GameCore_rebuildFromPieces(GameCore* core, List_piece* pieces);
void GameHashmap_destroy(GameHashmap* map);
void hash_add(GameHashmap* map, const GameCore* plateau, int parentIndex, int* newindex);
uint64_t hashage2(GameCore* state);
void game_hashmap_resize(GameHashmap* map, size_t new_capacity);
GameHashmap* game_hashmap_create(size_t capacity);


void bfs_init(BFSQueue* q);
bool bfs_empty(BFSQueue* q);
void bfs_push(BFSQueue* q, int index);
int bfs_pop(BFSQueue* q);
void extract_pieces_from_core(List_piece* out, const GameCore* core);
int solver(GameHashmap* visited, List_piece* initial_pieces, int* solutionPath, int maxPathLength);

void generate_solved_board(List_piece* out);

void shuffle_board(List_piece* pieces, int nb_moves);
