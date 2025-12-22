#define WIN32_LEAN_AND_MEAN
#include "Windows.h"
#include <stdlib.h>
#include <string.h>

#include "../include/lib_func.h"

static unsigned int hash_func(unsigned int key, int num)
{
    return key % num;
}

/* ★変更①：オープンアドレス法でハッシュ位置を求める */
static unsigned int get_hash(const hash* h, unsigned int key)
{
    if (h == NULL) return ~0;
    if (key == ~0) return ~0;

    unsigned int start = hash_func(key, h->max_size);

    for (unsigned int i = 0; i < h->max_size; i++)
    {
        unsigned int idx = (start + i) % h->max_size;

        if (h->nodes[idx].key == key)
        {
            return idx;   // 見つかった
        }
        if (h->nodes[idx].key == ~0)
        {
            break;        // 空きに到達 → 存在しない
        }
    }
    return ~0;
}

// ハッシュの初期化
bool initialize(hash* h, unsigned int max_size)
{
    if (h == NULL) return false;
    if (max_size == 0 || max_size == ~0) return false;

    if (h->nodes != NULL) finalize(h);

    h->nodes = (hash_node*)malloc(max_size * sizeof(hash_node));
    if (h->nodes == NULL) return false;

    for (unsigned int i = 0; i < max_size; i++)
    {
        h->nodes[i].key = ~0;
        h->nodes[i].value[0] = '\0';
    }

    h->max_size = max_size;
    return true;
}

// 使用メモリの全解放
void finalize(hash* h)
{
    if (h == NULL) return;

    free(h->nodes);
    h->nodes = NULL;
    h->max_size = 0;
}

/* ★変更②：オープンアドレス法で追加処理 */
bool add(hash* h, unsigned int key, const char* value)
{
    if (h == NULL) return false;
    if (h->nodes == NULL) return false;
    if (key == ~0 || value == NULL) return false;

    unsigned int start = hash_func(key, h->max_size);

    for (unsigned int i = 0; i < h->max_size; i++)
    {
        unsigned int idx = (start + i) % h->max_size;

        if (h->nodes[idx].key == ~0 || h->nodes[idx].key == key)
        {
            h->nodes[idx].key = key;
            strncpy(h->nodes[idx].value, value, sizeof(h->nodes[idx].value) - 1);
            h->nodes[idx].value[sizeof(h->nodes[idx].value) - 1] = '\0';
            return true;
        }
    }
    return false; // 空きなし
}

/* ★変更③：get_hash を使って検索 */
const char* get(const hash* h, unsigned int key)
{
    if (h == NULL) return NULL;
    if (key == ~0) return NULL;

    unsigned int idx = get_hash(h, key);
    if (idx == ~0) return NULL;

    return h->nodes[idx].value;
}

// デバッグ用
int debug_get_hash(const hash* h, unsigned int key)
{
    return get_hash(h, key);
}