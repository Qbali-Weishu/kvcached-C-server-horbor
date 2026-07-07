#ifndef KVC_SERVER_H
#define KVC_SERVER_H

#include <stdint.h>

#include "config.h"
#include "conn.h"
#include "db.h"

typedef struct kvc_server {
    kvc_config cfg;
    kv_db db;

    int epfd;
    int lfd;

    kvc_conn **conns;    /* indexed by fd */
    int max_fds;
    int nconns;

    int64_t start_ms;
    int64_t last_cycle_ms;
    int64_t last_stats_ms;
} kvc_server;

int  server_init(kvc_server *srv, const kvc_config *cfg);
int  server_run(kvc_server *srv);
void server_shutdown(kvc_server *srv);

/* Set from the signal handler to leave the event loop. */
void server_request_stop(void);

#endif
