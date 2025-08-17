/*
 * Copyright (C) Ovyl
 */

/**
 * @file main.c
 * @author Evan Stoddard
 * @brief
 */

#include <errno.h>

#include <stdio.h>

#include <stdint.h>

#include "interface/protocol_interface.h"
#include "server/unix_server.h"

/*****************************************************************************
 * Definitions
 *****************************************************************************/

#define SOCKET_PATH "/tmp/gpio_emu_sock"

/*****************************************************************************
 * Variables
 *****************************************************************************/

static unix_server_t server = {0};

/*****************************************************************************
 * Private functions
 *****************************************************************************/

/*****************************************************************************
 * Functions
 *****************************************************************************/

int main(int argc, char **argv) {

  int ret = unix_server_init(&server, SOCKET_PATH);

  if (ret < 0) {
    printf("Failed to initialize server: %d", ret);
  }

  protocol_interface_init(&server);

  ret = unix_server_start(&server);

  if (ret < 0) {
    printf("Server failure: %d", ret);
  }

  return 0;
}
