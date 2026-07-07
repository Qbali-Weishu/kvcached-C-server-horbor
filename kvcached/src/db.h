#ifndef KVC_DB_H
#define KVC_DB_H

#include <stdint.h>

#include "dict.h"
#include "lru.h"
#include "memacct.h"

typedef struct kv_db_stats {
    uint64_t hits;
    uint64_t misses;
    uint64_t sets;
    uint64_t dels;
    uint64_t evictions;
    uint64_t expired_lazy;
    uint64_t expired_cycle;
} kv_db_stats;

/* Storage facade: hash table for lookup, LRU list for recency ordering,
 * byte accounting for the eviction policy. */
typedef struct kv_db {
    kv_dict dict;
    kv_lru lru;
    mem_acct mem;
    uint32_t sweep_cursor;
    kv_db_stats stats;
} kv_db;

int db_init(kv_db *db, size_t mem_limit);
void db_destroy(kv_db *db);

/* Looks a key up.  Entries found past their deadline are dropped on the
 * spot (lazy expiration) and reported as a miss. */
kv_entry *db_lookup(kv_db *db, const char *key, uint32_t klen, int64_t now);

/* Evicts from the LRU tail until the tracked usage is back under the
 * configured limit.  Returns the number of evicted entries. */
int db_evict_if_needed(kv_db *db);

#endif
