/*
 * Copyright (C) Ovyl
 */

/**
 * @file protocol_interface.h
 * @author Evan Stoddard
 * @brief
 */

#ifndef protocol_interface_h
#define protocol_interface_h

#include "server/unix_server.h"

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
 * Definitions
 *****************************************************************************/

/*****************************************************************************
 * Structs, Unions, Enums, & Typedefs
 *****************************************************************************/

/*****************************************************************************
 * Function Prototypes
 *****************************************************************************/

void protocol_interface_init(unix_server_t *server);

#ifdef __cplusplus
}
#endif
#endif /* protocol_interface_h */
