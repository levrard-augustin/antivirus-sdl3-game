#include "hash.h"
#include "game_core.h"
#include "game/scene.h"
#include "game/game_graphics.h"


void GameCore_rebuildFromPieces(GameCore* core, List_piece* pieces)
{
    memset(core, 0, sizeof(GameCore));
    core->size = GAME_GRID_SIZE;

    for (int i = 0; i < pieces->count; i++)
    {
        Piece p = pieces->list_piece[i];
        for (int k = 0; k < p.size; k++)
        {
            int x = p.tab_pos[k].x;
            int y = p.tab_pos[k].y;

            core->tab_plateau[y][x] = p;
        }
    }
}

void GameHashmap_destroy(GameHashmap* map)
{
    if (!map)
        return;

    free(map->m_entries);
    free(map->m_idMap);

    map->m_entries = NULL;
    map->m_idMap = NULL;
    map->m_capacity = 0;
    map->m_size = 0;
}

GameHashmap* game_hashmap_create(size_t capacity)
{
    GameHashmap* map = malloc(sizeof(GameHashmap));
    AssertNew(map);

    map->m_capacity = capacity;
    map->m_size = 0;

    map->m_entries = malloc(sizeof(GameHashmapEntry) * capacity);
    map->m_idMap = malloc(sizeof(size_t) * capacity);

    for (size_t i = 0; i < capacity; i++)
        map->m_idMap[i] = (size_t)-1;

    return map;
}

void hash_add(GameHashmap* map, const GameCore* plateau, int parentIndex, int* newindex)
{
    if (map->m_size >= map->m_capacity / 2)
    {
        game_hashmap_resize(map, map->m_capacity * 2);
    }
    uint64_t hash = hashage2(plateau);

    size_t index = hash % map->m_capacity;

    while (map->m_idMap[index] != -1)
    {
        size_t entryIndex = map->m_idMap[index];

        if (is_equal(&map->m_entries[entryIndex].currState, plateau))
        {
            return;
        }

        index = (index + 1) % map->m_capacity;
    }

    size_t newIndex = map->m_size;

    map->m_entries[newIndex].currState = *plateau;
    map->m_entries[newIndex].prevStateid = parentIndex;

    map->m_idMap[index] = newIndex;
    map->m_size++;

    if (newindex != NULL)
    {
        *newindex = newIndex;
    }

    printf("\n>>> NOUVEL ETAT AJOUTE (Total: %zu) <<<\n", map->m_size);
    print_game_core(plateau);
}

uint64_t hashage2(GameCore* state)
{
    uint64_t hash = 0;
    for (int i = 0; i < state->size; i++)
    {
        for (int j = 0; j < state->size; j++)
        {
            Piece p = state->tab_plateau[i][j];
            if (p.type != SORTIE && p.type != BLOC && p.tab_pos[0].x == i && p.tab_pos[0].y == j)
            {
                hash ^= (uint64_t)(p.tab_pos[0].x);
                hash = hash * 0xbf58476d1ce4e5b9ULL + 0x9e3779b97f4a7c15ULL;
            }
        }
    }
    return hash;
}

bool is_equal(GameCore* gamecore1, GameCore* gamecore2)
{
    if (gamecore1->size != gamecore2->size)
    {
        return false;
    }

    for (int i = 0; i < gamecore1->size; i++)
    {
        for (int j = 0; j < gamecore1->size; j++)
        {
            Piece a = gamecore1->tab_plateau[i][j];
            Piece b = gamecore2->tab_plateau[i][j];

            if (a.size != b.size)
                return false;

            if (a.size > 0 && a.type != b.type)
                return false;
        }
    }

    return true;
}

void game_hashmap_resize(GameHashmap* map, size_t new_capacity)
{
    GameHashmapEntry* new_entries = realloc(map->m_entries, sizeof(GameHashmapEntry) * new_capacity);
    map->m_entries = new_entries;

    size_t* new_idMap = realloc(map->m_idMap, sizeof(size_t) * new_capacity);

    for (size_t i = map->m_capacity; i < new_capacity; i++)
        new_idMap[i] = (size_t)-1;

    map->m_idMap = new_idMap;
    map->m_capacity = new_capacity;
}

void print_game_core(GameCore* state)
{
    printf("  ");
    for (int k = 0; k < state->size; k++) printf("--");
    printf("\n");

    for (int i = 0; i < state->size; i++)
    {
        printf("  |");
        for (int j = 0; j < state->size; j++)
        {
            Piece p = state->tab_plateau[i][j];

            if (p.type == BLOC || p.type == SORTIE)
            {
                printf("# ");
            }
            else if (!p.type)
            {
                printf(". ");
            }
            else
            {
                printf("%d ", p.type);
            }
        }
        printf("|\n");
    }

    printf("  ");
    for (int k = 0; k < state->size; k++) printf("--");
    printf("\n");
}

void hash_print(GameHashmap* map)
{
    if (map == NULL) return;

    printf("\n=== CONTENU DE LA HASHMAP ===\n");
    printf("Capacite : %zu | Elements stockes : %zu\n", map->m_capacity, map->m_size);
    printf("-----------------------------\n");

    for (size_t i = 0; i < map->m_size; i++)
    {
        GameHashmapEntry* entry = &map->m_entries[i];

        printf("\n[Entree Index: %zu]\n", i);

        uint64_t h = hashage2(&entry->currState);
        printf("Hash calcule : %llu (Index map : %llu)\n", h, h % map->m_capacity);

        print_game_core(&entry->currState);

        if (entry->prevStateid != -1)
        {
            printf("  (A un parent defini)\n");
        }
        else
        {
            printf("  (Etat Racine / Initial)\n");
        }
    }
    printf("=============================\n\n");
}

List_piece clone_pieces(const List_piece* src)
{
    return *src;
}

void bfs_init(BFSQueue* q)
{
    q->front = 0;
    q->back = 0;
}

bool bfs_empty(BFSQueue* q)
{
    return q->front == q->back;
}

void bfs_push(BFSQueue* q, int index)
{
    q->nodes[q->back++] = index;
}

int bfs_pop(BFSQueue* q)
{
    return q->nodes[q->front++];
}

void extract_pieces_from_core(List_piece* out, const GameCore* core)
{
    out->count = 0;

    bool visited[GAME_GRID_SIZE][GAME_GRID_SIZE];
    memset(visited, 0, sizeof(visited));

    for (int y = 0; y < GAME_GRID_SIZE; y++)
    {
        for (int x = 0; x < GAME_GRID_SIZE; x++)
        {
            if (visited[y][x])
                continue;

            Piece p = core->tab_plateau[y][x];

            if (p.type == VIDE)
                continue;

            if (out->count < 200)
            {
                out->list_piece[out->count] = p;
                out->count++;
            }

            for (int k = 0; k < p.size; k++)
            {
                int px = p.tab_pos[k].x;
                int py = p.tab_pos[k].y;

                if (px >= 0 && px < GAME_GRID_SIZE && py >= 0 && py < GAME_GRID_SIZE)
                {
                    visited[py][px] = true;
                }
            }
        }
    }
}

/* Solveur BFS : retourne la longueur du chemin optimal ou -1 si aucune solution n'est trouvee. */
int solver(GameHashmap* visited, List_piece* initial_pieces, int* solutionPath, int maxPathLength)
{
    BFSQueue queue;
    bfs_init(&queue);

    SolverNode start;
    start.pieces = clone_pieces(initial_pieces);

    GameCore startCore;
    GameCore_rebuildFromPieces(&startCore, &start.pieces);

    int startIndex = 0;
    hash_add(visited, &startCore, -1, startIndex);

    bfs_push(&queue, startIndex);

    int winningIndex = -1;

    while (!bfs_empty(&queue))
    {
        int currentIndex = bfs_pop(&queue);

        GameCore* currentCore = &visited->m_entries[currentIndex].currState;

        List_piece currentPieces;
        extract_pieces_from_core(&currentPieces, currentCore);

        if (visited->m_size >= 2000)
        {
            int solutionPath[200];
            printf("Aucune solution trouvee (limite d'etats atteinte)\n");
            return -1;
        }

        if (is_winning(&currentPieces))
        {
            winningIndex = currentIndex;
            printf("Solution trouvee\n");
            break;
        }

        for (int p = 0; p < currentPieces.count; p++)
        {
            Piece* piece = &currentPieces.list_piece[p];

            if (piece->type == SORTIE || piece->type == BLOC)
                continue;

            static const int dx[4] = { 1, -1, 1, -1 };
            static const int dy[4] = { 1, 1, -1, -1 };

            for (int d = 0; d < 4; d++)
            {
                List_piece nextPieces = clone_pieces(&currentPieces);

                if (!canMovePiece(&nextPieces.list_piece[p],
                    dx[d], dy[d],
                    &nextPieces))
                    continue;

                GameCore nextCore;
                GameCore_rebuildFromPieces(&nextCore, &nextPieces);

                int nextIndex = -1;
                hash_add(visited, &nextCore, currentIndex, &nextIndex);

                if (nextIndex != -1)
                    bfs_push(&queue, nextIndex);
            }
        }
    }

    if (winningIndex == -1)
    {
        printf("Aucune solution trouvee\n");
        return -1;
    }

    int length = 0;
    int idx = winningIndex;

    while (idx != -1 && length < maxPathLength)
    {
        solutionPath[length++] = idx;
        idx = visited->m_entries[idx].prevStateid;
    }

    for (int i = 0; i < length / 2; i++)
    {
        int tmp = solutionPath[i];
        solutionPath[i] = solutionPath[length - 1 - i];
        solutionPath[length - 1 - i] = tmp;
    }

    return length;
}

void generate_random_pieces(List_piece* out)
{
    out->count = 0;

    const Piece PION_MODEL = {
        .type = PION,
        .rota = HAUT,
        .size = 2,
        .tab_pos = {
            {4, 4},
            {3, 3}
        }
    };

    const Piece BLOC_MODELE = {
        .type = BLOC,
        .rota = HAUT,
        .size = 1,
        .tab_pos = {
            {0, 0}
        }
    };
    out->list_piece[out->count++] = BLOC_MODELE;
    out->list_piece[out->count++] = PION_MODEL;

    int nb_pieces = rand() % 4;

    PieceType possibles[] = {
        VDIAG, VVERT, PAPG, PAPD, VERT, VERT2, DIAG2
    };
    int nb_types = sizeof(possibles) / sizeof(PieceType);

    for (int i = 0; i < nb_pieces; i++)
    {
        PieceType type = possibles[rand() % nb_types];

        out->list_piece[out->count++] =
            piece_create(type, (Pos) { 0, 0 }, HAUT);
    }

    int nb_blocs = rand() % 3;

    for (int i = 0; i < nb_blocs; i++)
    {
        out->list_piece[out->count++] =
            piece_create(BLOC, (Pos) { 0, 0 }, HAUT);
    }
}

void shuffle_board(List_piece* pieces, int nb_moves)
{
    static const int dx[4] = { 1, -1,  1, -1 };
    static const int dy[4] = { 1,  1, -1, -1 };

    int last_piece_idx = -1;
    int last_move_x = 0;
    int last_move_y = 0;

    int sortieX = -100;
    int sortieY = -100;

    for (int i = 0; i < pieces->count; i++)
    {
        if (pieces->list_piece[i].type == SORTIE)
        {
            sortieX = pieces->list_piece[i].tab_pos[0].x;
            sortieY = pieces->list_piece[i].tab_pos[0].y;
            break;
        }
    }

    int step = 0;
    int failsafe = 0;

    while (step < nb_moves && failsafe < nb_moves * 20)
    {
        failsafe++;
        int tries = 0;
        int p = -1;

        while (tries++ < 20)
        {
            int idx = rand() % pieces->count;
            Piece* candidate = &pieces->list_piece[idx];

            if (candidate->type != SORTIE && candidate->type != BLOC)
            {
                p = idx;
                break;
            }
        }

        if (p == -1)
            continue;

        Piece* piece = &pieces->list_piece[p];

        int dirs[4] = { 0, 1, 2, 3 };

        for (int i = 0; i < 4; i++)
        {
            int j = rand() % 4;
            int tmp = dirs[i];
            dirs[i] = dirs[j];
            dirs[j] = tmp;
        }

        for (int i = 0; i < 4; i++)
        {
            int d = dirs[i];
            int moveX = dx[d];
            int moveY = dy[d];

            if (piece->type == PION)
            {
                int futurX = piece->tab_pos[i].x + moveX;
                int futurY = piece->tab_pos[i].y + moveY;

                if (futurX == sortieX && futurY == sortieY)
                {
                    continue;
                }
            }

            if (p == last_piece_idx)
            {
                if (moveX == -last_move_x && moveY == -last_move_y)
                {
                    continue;
                }
            }

            if (canMovePiece(piece, moveX, moveY, pieces))
            {
                last_piece_idx = p;
                last_move_x = moveX;
                last_move_y = moveY;
                step++;
                break;
            }
        }
    }
}

void generate_solved_board(List_piece* out, int nb_moves)
{
    out->count = 0;

    add_piece(out, piece_create(SORTIE, (Pos) { 0, 0 }, HAUT));
    add_piece(out, piece_create(PION, (Pos) { 1, 1 }, GAUCHE));

    PieceType pool[] = { VVERT, PAPD, PAPG, VDIAG, VERT, VERT2, DIAG2 };
    bool used[7];
    memset(used, 0, sizeof(used));

    int nb_extra = 3 + rand() % 4;

    for (int i = 0; i < nb_extra; i++)
    {
        int idx;
        do { idx = rand() % 7; } while (used[idx]);
        used[idx] = true;

        Piece newPiece;
        bool place_ok = false;
        int tentatives = 0;
        int rot = rand() % 4;

        while (!place_ok && tentatives < 100)
        {
            int x = rand() % GAME_GRID_SIZE;
            int y = rand() % GAME_GRID_SIZE;

            if ((x + y) % 2 == 0)
            {
                newPiece = piece_create(pool[idx], (Pos) { x, y }, rot);
                if (canMovePiece(&newPiece, 0, 0, out))
                {
                    place_ok = true;
                }
            }
            tentatives++;
        }
        if (place_ok)
        {
            add_piece(out, newPiece);
        }
    }

    int nb_blocs = rand() % 3;
    for (int i = 0; i < nb_blocs; i++)
    {
        Piece newBloc;
        bool place_ok = false;
        int tentatives = 0;

        while (!place_ok && tentatives < 100)
        {
            int x = rand() % GAME_GRID_SIZE;
            int y = rand() % GAME_GRID_SIZE;

            if ((x + y) % 2 == 0)
            {
                newBloc = piece_create(BLOC, (Pos) { x, y }, rand() % 4);
                if (canMovePiece(&newBloc, 0, 0, out))
                {
                    place_ok = true;
                }
            }
            tentatives++;
        }

        if (place_ok)
        {
            add_piece(out, newBloc);
        }
    }

    int variation = 2;
    int min_moves = nb_moves - variation;
    if (min_moves < 1) min_moves = 1;
    int real_moves = min_moves + rand() % (variation * 2 + 1);

    shuffle_board(out, real_moves * 4);
}
