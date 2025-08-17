/*
 * Copyright (C) Ovyl
 */

/**
 * @file unix_server.h
 * @author Evan Stoddard
 * @brief
 */

#ifndef unix_server_h
#define unix_server_h

#include <stddef.h>

#include <poll.h>
#include <sys/un.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
 * Definitions
 *****************************************************************************/

/*****************************************************************************
 * Structs, Unions, Enums, & Typedefs
 *****************************************************************************/

typedef struct unix_server_callbacks_t {
  void (*client_connected)(int fd);
  void (*data_available)(int fd);
  void (*client_disconnected)(void);
} unix_server_callbacks_t;

typedef struct unix_server_t {
  int server_fd;

  struct pollfd client_poll_fd;
  struct sockaddr_un in_addr;

  unix_server_callbacks_t callbacks;
} unix_server_t;

/*****************************************************************************
 * Function Prototypes
 *****************************************************************************/

/**
 * @brief [TODO:description]
 *
 * @param instance [TODO:parameter]
 * @param server_path [TODO:parameter]
 * @return [TODO:return]
 */
int unix_server_init(unix_server_t *instance, const char *server_path);

/**
 * @brief [TODO:description]
 *
 * @param instance [TODO:parameter]
 * @return [TODO:return]
 */
int unix_server_start(unix_server_t *instance);

void unix_server_close_client(unix_server_t *instance, int fd);

#ifdef __cplusplus
}
#endif
#endif /* unix_server_h */
